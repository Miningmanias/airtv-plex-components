import http from 'node:http';
import { getChannels, openTuner, type DeviceConnection } from './airtv/tuner';
import { listenDiscovery } from './hdhomerun';
import { isAllowedPeer } from './access';
import { StreamTelemetry } from './airtv/telemetry';

export async function serve(device: DeviceConnection, options: { port: number; baseUrl: string; deviceId: string; tunerCount?: number; bindHost?: string; allowedPeers?: readonly string[]; localHealthAddress?: string }) {
  const channels = await getChannels(device);
  const tunerCount = options.tunerCount ?? 2;
  const active = new Map<string, AbortController>();
  const slots = new Set<number>();
  const cleanup = new Set<Promise<void>>();
  let lastStreamError: string | null = null;
  const baseUrl = options.baseUrl.replace(/\/$/, '');
  const discovery = { FriendlyName: 'AirTV Plex Bridge', Manufacturer: 'Custom', ModelNumber: 'HDHR5-2US', FirmwareName: 'airtv-plex-bridge', FirmwareVersion: '20261025', DeviceID: options.deviceId, DeviceAuth: '', BaseURL: baseUrl, LineupURL: `${baseUrl}/lineup.json`, TunerCount: tunerCount };
  const lineup = channels.map(c => ({ GuideNumber: c.number, GuideName: c.name, URL: `${baseUrl}/auto/v${c.number}` }));
  const json = (res: http.ServerResponse, body: unknown, status = 200) => { res.writeHead(status, { 'Content-Type': 'application/json' }); res.end(JSON.stringify(body)); };
  const server = http.createServer(async (req, res) => {
    const url = new URL(req.url ?? '/', baseUrl);
    const healthOnly = req.socket.remoteAddress === options.localHealthAddress && url.pathname === '/healthz';
    if (!healthOnly && !isAllowedPeer(req.socket.remoteAddress, options.allowedPeers)) return json(res, { error: 'Forbidden' }, 403);
    if (url.pathname === '/discover.json') return json(res, discovery);
    if (url.pathname === '/lineup.json') return json(res, lineup);
    if (url.pathname === '/lineup_status.json') return json(res, { ScanInProgress: 0, ScanPossible: 0, Source: 'Antenna', SourceList: ['Antenna'] });
    if (url.pathname === '/healthz') return json(res, { ready: true, channels: channels.length, activeTuners: active.size, tunerCount, lastStreamError });
    if (url.pathname === '/lineup.m3u') { res.writeHead(200, { 'Content-Type': 'audio/x-mpegurl' }); return res.end('#EXTM3U\n' + lineup.map(c => `#EXTINF:-1 tvg-chno="${c.GuideNumber}",${c.GuideName}\n${c.URL}`).join('\n') + '\n'); }
    if (url.pathname === '/') return json(res, { ...discovery, channels: channels.length, activeTuners: active.size });
    const match = /^\/auto\/v(\d+\.\d+)$/.exec(url.pathname);
    if (!match || !channels.some(c => c.number === match[1])) return json(res, { error: 'Not found' }, 404);
    if (req.method === 'HEAD') { res.writeHead(200, { 'Content-Type': 'video/mp2t' }); return res.end(); }
    if (req.method !== 'GET') return json(res, { error: 'Method not allowed' }, 405);
    if (active.size >= tunerCount) { console.warn(JSON.stringify({ time: new Date().toISOString(), event: 'tuner-busy', channel: match[1], activeTuners: active.size })); return json(res, { error: 'All bridge tuners are in use' }, 503); }
    const id = crypto.randomUUID(); const controller = new AbortController(); active.set(id, controller);
    let slot = 1; while (slots.has(slot)) slot++; slots.add(slot);
    const channel = channels.find(c => c.number === match[1])!;
    const telemetry = new StreamTelemetry();
    const context = { stream: id.slice(0, 8), tuner: `bridge-${slot}`, channel: channel.number, name: channel.name };
    const log = (event: string, fields: Record<string, unknown> = {}) => console.log(JSON.stringify({ time: new Date().toISOString(), event, ...context, ...fields }));
    const resolutionCode = Number(process.env.AIRTV_ENCODER_RESOLUTION ?? 16);
    const settings = { resolutionCode, resolution: resolutionCode === 16 ? '1920x1080' : resolutionCode === 12 ? '1280-wide (adaptive height)' : 'profile-5', targetKbps: Number(process.env.AIRTV_ENCODER_BITRATE_KBPS ?? 8000), requestedFps: 30 };
    log('stream-request', { requested: settings, activeTuners: active.size, tunerCount });
    let stage = 'connecting', reason = 'client-disconnected';
    let statsTimer: ReturnType<typeof setInterval> | undefined;
    let startupTimer: ReturnType<typeof setTimeout> | undefined;
    let mediaStats: { clearBlocks: number; encryptedBlocks: number; outputBytes: number; metadataPackets: number } | undefined;
    let finished!: () => void;
    const done = new Promise<void>(resolve => { finished = resolve; }); cleanup.add(done);
    const abort = () => controller.abort(); res.once('close', abort);
    req.once('aborted', abort);
    req.socket.once('close', abort);
    try {
      const tuner = await openTuner(device, match[1]!, controller.signal, value => { stage = value; log('tuner-stage', { stage }); });
      mediaStats = tuner.mediaStats;
      // Wait for real stream data before reporting a successful HTTP stream.
      startupTimer = setTimeout(() => { reason = 'media-timeout'; lastStreamError = 'AirTV did not deliver media within 15 seconds'; log('stream-error', { stage, error: lastStreamError }); controller.abort(); }, 15000);
      let lastFormat = '';
      tuner.stream.on('data', (chunk: Buffer) => {
        const first = !telemetry.bytes;
        telemetry.push(chunk);
        if (first) { lastStreamError = null; clearTimeout(startupTimer); stage = 'streaming'; log('first-media', { ...telemetry.snapshot() }); }
        const format = JSON.stringify(telemetry.video);
        if (telemetry.video && format !== lastFormat) { lastFormat = format; log('video-format', { actualVideo: telemetry.video, requested: settings }); }
      });
      statsTimer = setInterval(() => log('stream-stats', { ...telemetry.snapshot(), decodedBlocks: mediaStats }), 10000);
      tuner.stream.once('end', () => {
        if (controller.signal.aborted) return;
        reason = 'airtv-ended';
        if (!telemetry.bytes) { lastStreamError = 'AirTV ended the video connection without sending media'; log('stream-error', { stage, error: lastStreamError }); }
        log('source-ended', { totalBytes: telemetry.bytes }); controller.abort();
      });
      tuner.stream.once('close', () => {
        clearTimeout(startupTimer);
        if (!controller.signal.aborted) {
          reason = 'airtv-disconnected';
          if (!telemetry.bytes) { lastStreamError = 'AirTV closed the video connection without sending media'; log('stream-error', { stage, error: lastStreamError }); }
          log('source-closed', { totalBytes: telemetry.bytes });
        }
        controller.abort(); res.destroy();
      });
      tuner.stream.on('error', error => { reason = 'media-error'; lastStreamError = String(error); log('stream-error', { stage, error: lastStreamError }); controller.abort(); res.destroy(); });
      res.writeHead(200, { 'Content-Type': 'video/mp2t', 'Cache-Control': 'no-store', 'Connection': 'close' });
      tuner.stream.pipe(res);
      log('stream-connected', { activeTuners: active.size, tunerCount });
      await new Promise<void>(resolve => {
        if (controller.signal.aborted) resolve();
        else controller.signal.addEventListener('abort', () => resolve(), { once: true });
      });
      await tuner.close();
    } catch (error) {
      if (!res.destroyed && !res.headersSent) json(res, { error: String(error) }, 503);
      else res.destroy();
      reason = 'stream-error';
      if (!controller.signal.aborted) lastStreamError = String(error);
      log('stream-error', { stage, error: String(error) });
    } finally {
      clearTimeout(startupTimer); clearInterval(statsTimer);
      active.delete(id); slots.delete(slot); cleanup.delete(done); finished(); res.removeListener('close', abort); req.removeListener('aborted', abort); req.socket.removeListener('close', abort);
      log('stream-released', { reason, ...telemetry.snapshot(), decodedBlocks: mediaStats, activeTuners: active.size, tunerCount });
    }
  });
  await new Promise<void>((resolve, reject) => { server.once('error', reject); server.listen(options.port, options.bindHost ?? '0.0.0.0', resolve); });
  const discoverySocket = await listenDiscovery(options.deviceId, baseUrl, tunerCount, options.allowedPeers);
  console.log(`AirTV bridge serving ${channels.length} channels at ${baseUrl}`);
  console.log(JSON.stringify({ time: new Date().toISOString(), event: 'logging-info', tunerLabels: 'bridge slots; physical tuner IDs are not exposed by the native protocol', bitrate: 'receivedKbps measures decoded MPEG-TS including audio and container overhead', statisticsIntervalSeconds: 10 }));
  return { server, discovery, close: async () => {
    discoverySocket.close();
    for (const controller of active.values()) controller.abort();
    await Promise.all([
      ...cleanup,
      new Promise<void>((resolve, reject) => server.close(error => error ? reject(error) : resolve())),
    ]);
  } };
}
