import net from 'node:net';
import { randomBytes } from 'node:crypto';
import { AirTvSession } from './session';
import { NativeMediaDecoder } from './media';

export interface Channel { name: string; number: string; frequency: number; signalstrength: number }
export interface DeviceConnection { host: string; port?: number; credentials: { username: string; password: string } }

export function parseChannels(payload: Buffer): Channel[] {
  // AirTV prefixes its JSON with a legacy length field that is not the JSON byte length.
  const text = payload.subarray(4).toString('utf8').replace(/\0+$/, '');
  let value: unknown;
  try { value = JSON.parse(text); }
  catch (error) {
    // Original ID:091 firmware returns a fixed 7 KiB JSON buffer, even when its
    // lineup is longer. Keep only fully received objects; never invent its tail.
    if (payload.length !== 7176 || payload.readUInt32LE(0) !== 7168) throw error;
    const marker = /"channellist"\s*:\s*\[/.exec(text);
    if (!marker) throw error;
    const start = marker.index + marker[0].length;
    const prefix = JSON.parse(text.slice(0, start) + ']}');
    if (prefix.result?.status !== 'success') throw error;
    const complete: unknown[] = [];
    let cursor = start;
    while (cursor < text.length) {
      while (/\s/.test(text[cursor] ?? '') && cursor < text.length) cursor++;
      if (text[cursor] !== '{') throw error;
      const objectStart = cursor;
      let depth = 0, quoted = false, escaped = false;
      for (; cursor < text.length; cursor++) {
        const char = text[cursor]!;
        if (quoted) {
          if (escaped) escaped = false;
          else if (char === '\\') escaped = true;
          else if (char === '"') quoted = false;
        } else if (char === '"') quoted = true;
        else if (char === '{') depth++;
        else if (char === '}' && --depth === 0) { cursor++; break; }
      }
      if (depth !== 0 || quoted) break;
      complete.push(JSON.parse(text.slice(objectStart, cursor)));
      while (cursor < text.length && /\s/.test(text[cursor]!)) cursor++;
      if (cursor === text.length) break;
      if (text[cursor++] !== ',') throw error;
    }
    if (!complete.length) throw error;
    console.warn(`AirTV truncated its channel list: using ${complete.length} complete entries; the missing tail is unavailable.`);
    value = { channellist: complete };
  }
  if (!value || typeof value !== 'object' || !('channellist' in value) || !Array.isArray(value.channellist)) throw new Error('AirTV response has no channel list');
  return value.channellist.map((channel: unknown) => {
    if (!channel || typeof channel !== 'object' || !('name' in channel) || typeof channel.name !== 'string' || !('number' in channel) || typeof channel.number !== 'string' || !/^\d+\.\d+$/.test(channel.number) || !('frequency' in channel) || typeof channel.frequency !== 'number' || !('signalstrength' in channel) || typeof channel.signalstrength !== 'number') throw new Error('Invalid AirTV channel entry');
    return { name: channel.name.trim(), number: channel.number, frequency: channel.frequency, signalstrength: channel.signalstrength };
  });
}

export async function getChannels(device: DeviceConnection) {
  const session = await AirTvSession.connect(device.host, device.credentials, device.port);
  try {
    const request = Buffer.alloc(256); request.writeUInt32LE(0x400);
    return parseChannels((await session.command(0x8a, request)).payload);
  } finally { await session.close(); }
}

export function channelSelection(number: string, action: 1 | 3 = 1) {
  if (!/^\d+\.\d+$/.test(number)) throw new Error('Expected a major.minor channel number');
  const [major, minor] = number.split('.').map(Number);
  if (major! > 65535 || minor! > 65535) throw new Error('Channel number out of range');
  const payload = Buffer.alloc(8); payload.writeUInt32LE(action); payload.writeUInt16LE(major!, 4); payload.writeUInt16LE(minor!, 6);
  return payload;
}

// Encoder request layout from the native client. Media decoding is handled separately.
export function encoderParameters(resolution = Number(process.env.AIRTV_ENCODER_RESOLUTION ?? 16), bitrateKbps = Number(process.env.AIRTV_ENCODER_BITRATE_KBPS ?? 8000)) {
  if (![5, 12, 16].includes(resolution) || !Number.isInteger(bitrateKbps) || bitrateKbps < 500 || bitrateKbps > 16000) throw new Error('Invalid AirTV encoder settings');
  const payload = Buffer.alloc(160);
  // The app's partial-update flags leave the encoder at its prior resolution.
  // Full-update flags are required for the requested resolution to take effect.
  [0xff, 0xff, resolution, 1, (30 << 16) | bitrateKbps, 0x10001, 3, 1, 96, 0x9f, 11].forEach((value, i) => payload.writeUInt32LE(value, i * 4));
  // This seed belongs to stream encryption negotiation; no account credentials are embedded.
  randomBytes(16).copy(payload, 44);
  payload.writeUInt32LE(0x1002020, 60);
  return payload;
}

export async function openTuner(device: DeviceConnection, channel: string, signal?: AbortSignal, report: (stage: string) => void = () => {}) {
  report('connecting');
  const session = await AirTvSession.connect(device.host, device.credentials, device.port);
  report('authenticated');
  let stream: net.Socket | undefined;
  let media: NativeMediaDecoder | undefined;
  let heartbeat: ReturnType<typeof setInterval> | undefined;
  let acquisitionAttempted = false;
  let closing: Promise<void> | undefined;
  const close = () => {
    closing ??= Promise.resolve().then(async () => {
      if (heartbeat) clearInterval(heartbeat);
      signal?.removeEventListener('abort', abort);
      session.signal.removeEventListener('abort', abort);
      try {
        // Native start=1 pairs with stop=3 on this same control session.
        // Socket close/logout alone can leave the AirTV tuner allocated.
        if (acquisitionAttempted) await session.command(0x7e, channelSelection(channel, 3), 3000);
      } finally {
        stream?.destroy();
        media?.destroy();
        await session.close();
      }
    });
    return closing;
  };
  const abort = () => { void close().catch(() => {}); };
  try {
    signal?.throwIfAborted();
    acquisitionAttempted = true;
    // Stop only our own session; never evict another viewer.
    await session.command(0x7e, channelSelection(channel));
    report('channel-selected');
    signal?.throwIfAborted();
    const capabilities = Buffer.alloc(96);
    Buffer.from('cf0f000014000800401f200001003c000000bd00000000000400100060000600', 'hex').copy(capabilities);
    await session.command(0xa6, capabilities);
    await session.command(0xb5, encoderParameters());
    report('encoder-configured');
    signal?.throwIfAborted();
    stream = net.createConnection({ host: device.host, port: device.port ?? 5401 });
    stream.pause();
    stream.on('error', abort);
    stream.on('close', abort);
    heartbeat = setInterval(() => session.keepalive(), 3000);
    signal?.addEventListener('abort', abort, { once: true });
    session.signal.addEventListener('abort', abort, { once: true });
    await new Promise<void>((resolve, reject) => {
      const timer = setTimeout(() => reject(new Error('AirTV stream connection timed out')), 5000);
      stream!.once('error', error => { clearTimeout(timer); reject(error); });
      stream!.once('connect', () => {
        clearTimeout(timer);
        stream!.write(`GET /stream.asf HTTP/1.1\r\nAccept: */*\r\nPragma: Sling-Connection-Type=Stream, Session-Id=${session.sessionId}\r\n\r\n`);
        resolve();
      });
    });
    signal?.throwIfAborted();
    media = new NativeMediaDecoder(device.credentials.password, session.sessionId);
    media.on('error', error => { console.error('AirTV media:', error.message); abort(); });
    media.once('close', abort);
    stream.pipe(media);
    report('media-connected');
    return { stream: media, close, mediaStats: media.stats };
  } catch (error) { await close().catch(() => {}); throw error; }
}
