/** Check the socket peer; forwarded HTTP headers never grant access. */
export function isAllowedPeer(address: string | undefined, allowed: readonly string[] | undefined) {
  if (!allowed) return true;
  if (!address) return false;
  return allowed.includes(address.replace(/^::ffff:/, ''));
}
