import { Transform, type TransformCallback } from 'node:stream';
import { createHash, createDecipheriv, pbkdf2Sync } from 'node:crypto';

const PACKET = 188;
const MAX_BLOCK = 16 * 1024 * 1024;

/** Recovered from Rooster 3.5.164 sling_drm_handshake_key_obfuscate.
 * EVP_BytesToKey(AES-128-CBC, SHA1, salt, password, 1111) supplies the IV;
 * PBKDF2-HMAC-SHA1(password, salt, 1313, 16) supplies the wrapping key.
 * The eight-byte salt begins with the session ID in little endian.
 */
export function unwrapMediaKey(wrapped: Buffer, password: string, sessionId: number): Buffer {
  if (wrapped.length !== 32 || !Number.isInteger(sessionId) || sessionId < 1 || sessionId > 65535) throw new Error('Invalid AirTV media key metadata');
  const salt = Buffer.alloc(8); salt.writeUInt16LE(sessionId);
  const pass = Buffer.from(password, 'utf8');
  const parts: Buffer[] = []; let previous = Buffer.alloc(0);
  while (parts.length < 2) {
    let digest = createHash('sha1').update(previous).update(pass).update(salt).digest();
    for (let i = 1; i < 1111; i++) digest = createHash('sha1').update(digest).digest();
    previous = digest; parts.push(digest);
  }
  const iv = Buffer.concat(parts).subarray(16, 32);
  const key = pbkdf2Sync(pass, salt, 1313, 16, 'sha1');
  const decipher = createDecipheriv('aes-128-cbc', key, iv);
  let plain: Buffer;
  try { plain = Buffer.concat([decipher.update(wrapped), decipher.final()]); }
  catch { throw new Error('AirTV media key authentication failed'); }
  if (plain.length !== 16) throw new Error('Invalid AirTV media key length');
  return plain;
}

function isMetadata(packet: Buffer) {
  return packet[0] === 0x47 && packet[1] === 0x1f && packet[2] === 0xff && packet[3] === 0x30 && packet[4] === 41 && packet[5] === 7;
}
function assertTs(data: Buffer) {
  if (data.length % PACKET !== 0) throw new Error('AirTV media block is not packet aligned');
  for (let i = 0; i < data.length; i += PACKET) if (data[i] !== 0x47) throw new Error('AirTV media packet sync mismatch');
}

/** Strip native metadata and decrypt complete blocks before exposing TS to Plex.
 * Plain TS is also accepted, for native clients/firmware that omit block metadata.
 * Transform backpressure bounds queued output; incomplete final blocks fail explicitly.
 */
export class NativeMediaDecoder extends Transform {
  private pending = Buffer.alloc(0);
  private blockBytes = 0;
  private blockCipher = 0;
  private mediaKey: Buffer | undefined;
  private wrappedHex = '';
  private activeSession = 0;
  readonly stats = { metadataPackets: 0, clearBlocks: 0, encryptedBlocks: 0, outputBytes: 0 };
  constructor(private readonly password: string, private readonly expectedSessionId?: number) { super(); }
  _transform(chunk: Buffer, _encoding: BufferEncoding, callback: TransformCallback) {
    try {
      this.pending = this.pending.length ? Buffer.concat([this.pending, chunk]) : Buffer.from(chunk);
      while (this.pending.length) {
        if (this.blockBytes) {
          if (this.pending.length < this.blockBytes) break;
          const block = this.pending.subarray(0, this.blockBytes);
          this.pending = this.pending.subarray(this.blockBytes);
          let plain: Buffer = block;
          if (this.blockCipher === 2) {
            if (!this.mediaKey) throw new Error('AirTV encrypted block has no usable media key');
            // strm_mgr_m_sss_ts_send uses a big-endian session ID, then zero bytes.
            const iv = Buffer.alloc(16); iv.writeUInt16BE(this.activeSession);
            const decipher = createDecipheriv('aes-128-cbc', this.mediaKey, iv);
            try { plain = Buffer.concat([decipher.update(block), decipher.final()]); }
            catch { throw new Error('AirTV video block decryption failed'); }
            this.stats.encryptedBlocks++;
          } else this.stats.clearBlocks++;
          assertTs(plain); this.stats.outputBytes += plain.length; this.push(plain);
          this.blockBytes = 0;
        } else {
          if (this.pending.length < PACKET) break;
          const packet = this.pending.subarray(0, PACKET);
          this.pending = this.pending.subarray(PACKET);
          if (!isMetadata(packet)) { assertTs(packet); this.stats.outputBytes += PACKET; this.push(packet); continue; }
          this.stats.metadataPackets++;
          const cipher = packet[15]!;
          const length = packet.readUInt32BE(16);
          if (cipher !== 0 && cipher !== 2) throw new Error('Unsupported AirTV stream encryption scheme');
          if (length > MAX_BLOCK || (cipher === 0 && length % PACKET !== 0) || (cipher === 2 && (!length || length % 16 !== 0))) throw new Error('Invalid AirTV stream block length');
          const sid = packet.readUInt16BE(13);
          if (this.expectedSessionId !== undefined && sid !== this.expectedSessionId) throw new Error('AirTV media session mismatch');
          const hex = packet.subarray(61, 125).toString('ascii');
          if (/^[a-fA-F0-9]{64}$/.test(hex) && (hex !== this.wrappedHex || sid !== this.activeSession)) {
            this.mediaKey = unwrapMediaKey(Buffer.from(hex, 'hex'), this.password, sid);
            this.wrappedHex = hex; this.activeSession = sid;
          }
          this.blockBytes = length; this.blockCipher = cipher;
        }
      }
      if (this.pending.length > MAX_BLOCK) throw new Error('AirTV media input exceeds buffer limit');
      callback();
    } catch (error) { callback(error instanceof Error ? error : new Error(String(error))); }
  }
  _flush(callback: TransformCallback) {
    callback(this.pending.length || this.blockBytes ? new Error('AirTV stream ended inside a media block') : undefined);
  }
}
