import { expect, test } from 'bun:test';
import { parseSps, StreamTelemetry } from '../src/airtv/telemetry';

// FFmpeg/libx264-generated solid-color frames; no device media or credentials.
const interlaced = Buffer.from('67640028acd94078044fde022000007d20001d4c03e2c5b2c000', 'hex');
const progressive = Buffer.from('6742c01ed900a02ff97011000003000100000300320f162e4800', 'hex');
test('SPS reports cropped 1080 interlaced and baseline 360 progressive', () => {
  expect(parseSps(interlaced)).toEqual({ codec: 'H264', width: 1920, height: 1080, scan: 'interlaced' });
  expect(parseSps(progressive)).toEqual({ codec: 'H264', width: 640, height: 360, scan: 'progressive' });
  expect(parseSps(Buffer.from([0x67, 0xff]))).toBeUndefined();
});

function packet(payload: Buffer, pid: number, start: boolean) {
  const out = Buffer.alloc(188, 0xff);
  out[0] = 0x47; out[1] = (start ? 0x40 : 0) | (pid >>> 8); out[2] = pid & 255; out[3] = 0x30;
  out[4] = 183 - payload.length;
  if (out[4]) out[5] = 0;
  payload.copy(out, 5 + out[4]!); return out;
}
function pes(sps: Buffer) { return Buffer.concat([Buffer.from('000001e00000800000000001', 'hex'), sps, Buffer.from('00000168000001', 'hex')]); }

test('passive telemetry survives fragmented TS/SPS and tracks resolution changes', () => {
  const monitor = new StreamTelemetry(1000);
  const data = pes(interlaced);
  const ts = Buffer.concat([packet(data.subarray(0, 18), 256, true), packet(data.subarray(18), 256, false)]);
  for (const b of ts) monitor.push(Buffer.from([b]), 1500);
  expect(monitor.video?.width).toBe(1920);
  monitor.push(packet(pes(progressive), 256, true), 2000);
  expect(monitor.video?.height).toBe(360);
  const result = monitor.snapshot(3000);
  expect(result.totalBytes).toBe(564);
  expect(result.receivedKbps).toBe(2);
  expect(result.firstByteMs).toBe(500);
  expect(result.idleSeconds).toBe(1);
  expect(monitor.snapshot(4000).receivedKbps).toBe(0);
});

test('nonvideo PES and malformed SPS do not interrupt diagnostics', () => {
  const monitor = new StreamTelemetry(0);
  const audio = pes(interlaced); audio[3] = 0xc0;
  monitor.push(packet(audio, 257, true), 1);
  monitor.push(Buffer.alloc(188), 2);
  monitor.push(packet(pes(Buffer.from([0x67])), 256, true), 3);
  expect(monitor.video).toBeUndefined();
  expect(monitor.bytes).toBe(564);
});
