import { expect, test } from 'bun:test';
import net from 'node:net';
import { serve } from '../src/server';
import { encodeCommand, NativeFrameDecoder } from '../src/airtv/native';
import { INITIAL_KEY, tea, type TeaKey } from '../src/airtv/tea';
import { deriveSessionKey } from '../src/airtv/session-key';

test('HTTP stream logs actual format, periodic bitrate, release and empty-source errors', async () => {
  const logs: Record<string, any>[] = [];
  const originalLog = console.log;
  console.log = (...args: unknown[]) => {
    if (typeof args[0] === 'string' && args[0].startsWith('{')) { try { logs.push(JSON.parse(args[0])); } catch {} }
  };
  const sockets = new Set<net.Socket>();
  let empty = false;
  const fixture = Buffer.from('000001e000008000000000016742c01ed900a02ff97011000003000100000300320f162e480000000168000001', 'hex');
  const packet = Buffer.alloc(188, 0xff); packet[0] = 0x47; packet[1] = 0x41; packet[2] = 0; packet[3] = 0x30;
  packet[4] = 183 - fixture.length; packet[5] = 0; fixture.copy(packet, 5 + packet[4]!);
  const fake = net.createServer(socket => {
    sockets.add(socket); let timer: ReturnType<typeof setInterval> | undefined;
    socket.on('error', () => {});
    socket.on('close', () => { sockets.delete(socket); clearInterval(timer); });
    let prelude = Buffer.alloc(0), connected = false;
    let key: TeaKey = INITIAL_KEY;
    const decoder = new NativeFrameDecoder();
    socket.on('data', (chunk: Buffer) => {
      if (!connected) {
        prelude = Buffer.concat([prelude, chunk]); const end = prelude.indexOf('\r\n\r\n'); if (end < 0) return;
        connected = true;
        if (prelude.subarray(0, end).includes('Sling-Connection-Type=Stream')) {
          if (empty) socket.end();
          else { socket.write(packet); timer = setInterval(() => socket.write(packet), 100); }
          return;
        }
        chunk = prelude.subarray(end + 4);
      }
      for (const { header, wire } of decoder.push(chunk)) {
        const payload = tea(wire.subarray(32), key, true); const replyKey = key; let response = Buffer.alloc(0);
        if (header.opcode === 0x67) response = Buffer.alloc(160);
        if (header.opcode === 0xc6) { response = Buffer.alloc(16, 0x57); key = deriveSessionKey(123, payload.subarray(4, 20), response); }
        if (header.opcode === 0x8a) response = Buffer.concat([Buffer.alloc(4), Buffer.from(JSON.stringify({ channellist: [{ name: 'Synthetic', number: '5.1', frequency: 587, signalstrength: 4 }] }))]);
        if (response.length % 8) response = Buffer.concat([response, Buffer.alloc(8 - response.length % 8)]);
        socket.write(encodeCommand(header.opcode, response, { sessionId: 123, sequence: header.sequence, cipherMode: header.cipherMode, key: replyKey }));
      }
    });
  });
  let bridge: Awaited<ReturnType<typeof serve>> | undefined;
  const stop = new AbortController();
  try {
    await new Promise<void>(resolve => fake.listen(0, '127.0.0.1', resolve));
    const address = fake.address(); if (!address || typeof address === 'string') throw new Error('Missing test port');
    bridge = await serve({ host: '127.0.0.1', port: address.port, credentials: { username: 'synthetic', password: 'private-test-pw' } }, { port: 0, baseUrl: 'http://127.0.0.1', deviceId: '12345678', allowedPeers: ['127.0.0.1'], bindHost: '127.0.0.1' });
    const web = bridge.server.address(); if (!web || typeof web === 'string') throw new Error('Missing web port');
    const base = `http://127.0.0.1:${web.port}`;
    const response = await fetch(`${base}/auto/v5.1`, { signal: stop.signal });
    const reader = response.body!.getReader();
    expect((await reader.read()).value?.length).toBe(188);
    await new Promise(resolve => setTimeout(resolve, 10200));
    stop.abort(); await reader.cancel().catch(() => {});
    for (let i = 0; i < 40 && !logs.some(x => x.event === 'stream-released'); i++) await new Promise(resolve => setTimeout(resolve, 25));
    expect(logs.find(x => x.event === 'video-format')?.actualVideo).toEqual({ codec: 'H264', width: 640, height: 360, scan: 'progressive' });
    const stats = logs.find(x => x.event === 'stream-stats');
    expect(stats?.receivedKbps).toBeGreaterThan(0);
    expect(stats?.tuner).toBe('bridge-1');
    expect(logs.some(x => x.event === 'stream-released')).toBe(true);
    expect(logs.find(x => x.event === 'stream-released')?.reason).toBe('client-disconnected');
    empty = true;
    const ended = await fetch(`${base}/auto/v5.1`); await ended.arrayBuffer().catch(() => {});
    for (let i = 0; i < 40 && !logs.some(x => x.event === 'stream-error'); i++) await new Promise(resolve => setTimeout(resolve, 25));
    expect(logs.some(x => x.event === 'stream-error' && /without sending media/.test(x.error))).toBe(true);
    const health = await (await fetch(`${base}/healthz`)).json() as { lastStreamError: string };
    expect(health.lastStreamError).toContain('without sending media');
    expect(JSON.stringify(logs)).not.toContain('private-test-pw');
  } finally {
    stop.abort(); await bridge?.close();
    for (const socket of sockets) socket.destroy();
    await new Promise<void>(resolve => fake.close(() => resolve())); console.log = originalLog;
  }
}, 20000);

