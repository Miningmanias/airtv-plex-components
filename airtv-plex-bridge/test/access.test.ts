import { expect, test } from 'bun:test';
import { isAllowedPeer } from '../src/access';

test('NAS access list accepts IPv4-mapped peers and rejects all other clients', () => {
  const allowed = ['192.168.10.241'];
  expect(isAllowedPeer('192.168.10.241', allowed)).toBe(true);
  expect(isAllowedPeer('::ffff:192.168.10.241', allowed)).toBe(true);
  expect(isAllowedPeer('192.168.10.133', allowed)).toBe(false);
  expect(isAllowedPeer('192.168.10.242', allowed)).toBe(false);
  expect(isAllowedPeer(undefined, allowed)).toBe(false);
  expect(isAllowedPeer('127.0.0.1', [])).toBe(false);
});
