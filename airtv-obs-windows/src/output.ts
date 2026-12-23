import http from 'node:http';
import { openTuner, type DeviceConnection } from './airtv/tuner';
import { StreamTelemetry } from './airtv/telemetry';
import { normalizeChannel } from './options';

type Connect = typeof openTuner;
export async function createOutput(device: DeviceConnection, initialChannel: string, port: number, connect: Connect = openTuner) {
  let selectedChannel = normalizeChannel(initialChannel);
  let lastError: string | null = null;
  let stopping = false;
  let active: { channel: string; abort: AbortController; done: Promise<void>; response: http.ServerResponse; telemetry: StreamTelemetry } | undefined;
  const status = () => ({ selectedChannel, activeChannel: active?.channel ?? null, viewerConnected: Boolean(active), lastError,
    statistics: active ? { actualVideo: active.telemetry.video ?? 'unknown', totalBytes: active.telemetry.bytes } : null });
  const server = http.createServer(async (req, res) => {
    const reply = (code: number, body: unknown) => { res.writeHead(code, { 'Content-Type': 'application/json', 'Cache-Control': 'no-store' }); res.end(JSON.stringify(body)); };
    const path = req.url?.split('?')[0];
    if (req.method !== 'GET' && req.method !== 'HEAD') return reply(405, { error: 'GET or HEAD required' });
    if (path === '/status') return reply(200, status());
    if (path !== '/live.ts') return reply(404, { error: 'Use /live.ts as an OBS Media Source' });
    if (req.method === 'HEAD') { res.writeHead(200, { 'Content-Type': 'video/mp2t' }); res.end(); return; }
    if (stopping) return reply(503, { error: 'Program is stopping' });
    if (active) return reply(503, { error: 'One OBS viewer at a time; stop the other viewer or wait for tuner cleanup' });
    const abort = new AbortController();
    let finish!: () => void;
    const current = { channel: selectedChannel, abort, done: new Promise<void>(resolve => { finish = resolve; }), response: res, telemetry: new StreamTelemetry() };
    active = current;
    const disconnected = () => abort.abort();
    res.once('close', disconnected); req.once('aborted', disconnected); req.socket.once('close', disconnected);
    let tuner: Awaited<ReturnType<Connect>> | undefined;
    let timer: ReturnType<typeof setInterval> | undefined;
    try {
      console.log(`Tuning ${current.channel}...`);
      tuner = await connect(device, current.channel, abort.signal);
      // Put the first chunk back after pausing, so OBS receives the complete TS prefix.
      await new Promise<void>((resolve, reject) => {
        const source = tuner!.stream;
        const cleanup = () => { clearTimeout(timeout); source.removeListener('data', ready); source.removeListener('end', ended); source.removeListener('close', ended); source.removeListener('error', failed); abort.signal.removeEventListener('abort', cancelled); };
        const ready = (chunk: Buffer) => { source.pause(); source.unshift(chunk); cleanup(); resolve(); };
        const failed = (error: Error) => { cleanup(); reject(error); };
        const ended = () => failed(new Error('AirTV ended the connection before sending video. A tuner may already be busy.'));
        const cancelled = () => failed(new Error('Viewer disconnected'));
        const timeout = setTimeout(() => failed(new Error('No AirTV video within 15 seconds')), 15000);
        source.once('data', ready); source.once('end', ended); source.once('close', ended); source.once('error', failed);
        abort.signal.addEventListener('abort', cancelled, { once: true });
        if (abort.signal.aborted) cancelled(); else if (source.destroyed || source.readableEnded) ended();
      });
      abort.signal.throwIfAborted();
      lastError = null;
      const source = tuner.stream;
      let lastFormat = '';
      source.on('data', (chunk: Buffer) => {
        current.telemetry.push(chunk);
        const video = current.telemetry.video;
        const format = video ? `${video.width}x${video.height} ${video.scan}` : '';
        if (format && format !== lastFormat) { lastFormat = format; console.log(`Channel ${current.channel}: H264 ${format}`); }
      });
      source.once('error', error => { lastError = error.message; console.error(`Channel ${current.channel}: ${lastError}`); abort.abort(); res.destroy(); });
      source.once('end', () => { if (!abort.signal.aborted) { lastError = 'AirTV ended the video stream'; console.error(lastError); } abort.abort(); res.destroy(); });
      source.once('close', () => { abort.abort(); res.destroy(); });
      res.writeHead(200, { 'Content-Type': 'video/mp2t', 'Cache-Control': 'no-store', Connection: 'close' });
      source.pipe(res);
      console.log(`Streaming ${current.channel} to OBS.`);
      timer = setInterval(() => { const stats = current.telemetry.snapshot(); console.log(`Channel ${current.channel}: ${stats.receivedKbps} kbps received, idle ${stats.idleSeconds ?? 0}s`); }, 10000);
      await new Promise<void>(resolve => { if (abort.signal.aborted) resolve(); else abort.signal.addEventListener('abort', () => resolve(), { once: true }); });
    } catch (error) {
      if (!abort.signal.aborted) { lastError = error instanceof Error ? error.message : 'AirTV connection failed'; console.error(`Channel ${current.channel}: ${lastError}`); }
      if (!res.destroyed && !res.headersSent) reply(503, { error: lastError ?? 'Viewer disconnected' }); else res.destroy();
    } finally {
      clearInterval(timer); abort.abort();
      try { await tuner?.close(); } catch (error) { console.error(`Tuner cleanup: ${error instanceof Error ? error.message : 'failed'}`); }
      res.removeListener('close', disconnected); req.removeListener('aborted', disconnected); req.socket.removeListener('close', disconnected);
      if (active === current) active = undefined;
      finish(); console.log(`Released channel ${current.channel}. Waiting for OBS.`);
    }
  });
  await new Promise<void>((resolve, reject) => { server.once('error', reject); server.listen(port, '127.0.0.1', resolve); });
  const address = server.address(); if (!address || typeof address === 'string') throw new Error('Cannot determine local stream port');
  return {
    url: `http://127.0.0.1:${address.port}/live.ts`, status,
    select: async (channel: string) => {
      selectedChannel = normalizeChannel(channel);
      const previous = active;
      if (previous) { previous.abort.abort(); previous.response.destroy(); await previous.done; }
      lastError = null;
      console.log(`Selected ${selectedChannel}. OBS will reconnect to the same URL.`);
    },
    close: async () => {
      stopping = true; const previous = active;
      if (previous) { previous.abort.abort(); previous.response.destroy(); await previous.done; }
      await new Promise<void>((resolve, reject) => server.close(error => error ? reject(error) : resolve()));
    },
  };
}
