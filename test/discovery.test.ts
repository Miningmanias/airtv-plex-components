import { expect, test } from 'bun:test';
import { crc32, deviceId, discoveryReply } from '../src/hdhomerun';

test('CRC-32 reference vector', () => {
  expect(crc32(Buffer.from('123456789'))).toBe(0xcbf43926);
});

test('discovery advertises tuner count, lineup and a valid checksum', () => {
  const base = 'http://192.0.2.10:8098';
  const id = deviceId(0x12345670);
  const reply = discoveryReply(id, base, 2);
  expect(reply.readUInt16BE(0)).toBe(3);
  expect(reply.readUInt16BE(2)).toBe(reply.length - 8);
  expect(reply.readUInt32LE(reply.length - 4)).toBe(crc32(reply.subarray(0, -4)));
  expect(reply.includes(Buffer.from([0x10, 1, 2]))).toBe(true);
  expect(reply.includes(Buffer.from(id, 'hex'))).toBe(true);
  expect(reply.includes(Buffer.from(base + '/lineup.json'))).toBe(true);
});
