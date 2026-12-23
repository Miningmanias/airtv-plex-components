import { expect, test } from 'bun:test';
import { channelSelection, parseChannels, encoderParameters } from '../src/airtv/tuner';
import { deriveSessionKey } from '../src/airtv/session-key';

test('AirTV channel JSON uses padding and an unrelated legacy length', () => {
  const json = JSON.stringify({ channellist: [{ name: 'Bounce ', number: '62.1', frequency: 581, signalstrength: 3, b: 0 }] });
  const payload = Buffer.concat([Buffer.from([0x57, 0x0c, 0, 0]), Buffer.from(json), Buffer.alloc(7)]);
  expect(parseChannels(payload)).toEqual([{ name: 'Bounce', number: '62.1', frequency: 581, signalstrength: 3 }]);
  expect(() => parseChannels(Buffer.from('bad'))).toThrow();
});
test('channel selection preserves major and minor and rejects malformed numbers', () => {
  expect(channelSelection('11.1').toString('hex')).toBe('010000000b000100');
  expect(() => channelSelection('11.1junk')).toThrow();
  expect(() => channelSelection('65536.1')).toThrow();
});

test('original AirTV fixed-size truncated lineup preserves only complete channel objects', () => {
  const channel = { name: 'Name with "quotes" and } brace', number: '2.1', frequency: 503, signalstrength: 4 };
  const text = JSON.stringify({ result: { status: 'success' }, channellist: Array(100).fill(channel) });
  const payload = Buffer.alloc(7176);
  payload.writeUInt32LE(7168);
  Buffer.from(text).copy(payload, 4, 0, 7172);
  const channels = parseChannels(payload);
  expect(channels.length).toBeGreaterThan(0);
  expect(channels.length).toBeLessThan(100);
  expect(channels.every(c => c.name === channel.name && c.number === channel.number)).toBe(true);
  const malformed = Buffer.from(payload);
  malformed[malformed.indexOf('"frequency":') + 12] = 0x21;
  expect(() => parseChannels(malformed)).toThrow();
  expect(() => parseChannels(payload.subarray(0, -1))).toThrow();
});
test('session derivation validates seed widths and handles zero seeds', () => {
  expect(deriveSessionKey(0, Buffer.alloc(16), Buffer.alloc(16))).toEqual([0, 0, 0, 0]);
  expect(() => deriveSessionKey(1, Buffer.alloc(15), Buffer.alloc(16))).toThrow();
});

