import { expect, test } from 'bun:test';
import { createOutput } from '../src/output';
import { NativeMediaDecoder } from '../src/airtv/media';

const device = { host: '127.0.0.1', credentials: { username: 'test', password: 'synthetic' } };
const packet = Buffer.alloc(188, 0xff); packet[0] = 0x47; packet[1] = 0x1f; packet[2] = 0xff; packet[3] = 0x10;
const pause = (ms: number) => new Promise(resolve => setTimeout(resolve, ms));

test('OBS URL is lazy, preserves the first packet, switches channels and releases on disconnect', async () => {
  const events: string[] = [];
  const connect = async (_device: typeof device, channel: string) => {
    events.push(`open:${channel}`);
    const stream = new NativeMediaDecoder('synthetic');
    const timer = setInterval(() => stream.write(packet), 20);
    let closing: Promise<void> | undefined;
    return { stream, mediaStats: stream.stats, close: () => closing ??= (async () => { clearInterval(timer); await pause(20); stream.destroy(); events.push(`close:${channel}`); })() };
  };
  const output = await createOutput(device, '5', 0, connect);
  try {
    expect(output.status().selectedChannel).toBe('5.1');
    expect((await fetch(output.url, { method: 'HEAD' })).status).toBe(200);
    expect(events).toEqual([]);
    expect((await fetch(output.url.replace('live.ts', 'other'))).status).toBe(404);
    const response = await fetch(output.url);
    expect(response.headers.get('content-type')).toBe('video/mp2t');
    const reader = response.body!.getReader();
    expect(Buffer.from((await reader.read()).value!)).toEqual(packet);
    expect((await fetch(output.url)).status).toBe(503);
    await output.select('2.1');
    await reader.cancel().catch(() => {});
    expect(events).toEqual(['open:5.1', 'close:5.1']);
    const cancel = new AbortController();
    const second = await fetch(output.url, { signal: cancel.signal });
    const secondReader = second.body!.getReader(); await secondReader.read();
    cancel.abort(); await secondReader.cancel().catch(() => {});
    for (let i = 0; i < 40 && output.status().viewerConnected; i++) await pause(10);
    expect(output.status().viewerConnected).toBe(false);
    expect(events).toEqual(['open:5.1', 'close:5.1', 'open:2.1', 'close:2.1']);
  } finally { await output.close(); }
}, 5000);

test('tuning errors return 503 without acquiring a permanent slot or reporting success', async () => {
  const output = await createOutput(device, '5.1', 0, async () => { throw new Error('Synthetic tuner unavailable'); });
  try {
    expect((await fetch(output.url)).status).toBe(503);
    expect(output.status().lastError).toBe('Synthetic tuner unavailable');
    expect(output.status().viewerConnected).toBe(false);
    expect((await fetch(output.url)).status).toBe(503);
  } finally { await output.close(); }
});

test('empty AirTV stream fails explicitly and closes its tuner exactly once', async () => {
  let closes = 0;
  const output = await createOutput(device, '5.1', 0, async () => {
    const stream = new NativeMediaDecoder('synthetic');
    setTimeout(() => stream.end(), 10);
    return { stream, mediaStats: stream.stats, close: async () => { closes++; stream.destroy(); } };
  });
  try {
    const response = await fetch(output.url);
    expect(response.status).toBe(503);
    expect(await response.text()).toContain('before sending video');
    expect(closes).toBe(1);
  } finally { await output.close(); }
});
