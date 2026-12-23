import { expect, test } from 'bun:test';
import { parseOptions, normalizeChannel } from '../src/options';

test('CLI validates channels and encoder/listener settings', () => {
  expect(normalizeChannel('05')).toBe('5.1');
  expect(parseOptions(['5.1', '--port', '8788', '--profile', '12', '--bitrate', '5000'], 'private.json')).toMatchObject({ channel: '5.1', port: 8788, profile: 12, bitrate: 5000 });
  for (const bad of ['0', '1.0', '65536.1', '../5.1', '5.1.2']) expect(() => normalizeChannel(bad)).toThrow();
  for (const args of [['--port', '0'], ['--port', 'NaN'], ['--host'], ['--profile', '999'], ['--bitrate', '499'], ['--bad', 'value']]) expect(() => parseOptions(args, 'private.json')).toThrow();
  expect(parseOptions(['--help'], 'private.json').command).toBe('help');
  expect(parseOptions(['list'], 'private.json').command).toBe('list');
});
