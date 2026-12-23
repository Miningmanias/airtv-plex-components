import { NativeFrameDecoder } from '../src/airtv/native';
import { tea, INITIAL_KEY } from '../src/airtv/tea';
import { deriveSessionKey } from '../src/airtv/session-key';

const root = process.argv[2];
const from = Buffer.from(await Bun.file(`${root}/connection-0001-from-airtv.bin`).arrayBuffer());
let to = Buffer.from(await Bun.file(`${root}/connection-0001-to-airtv.bin`).arrayBuffer());
to = to.subarray(to.indexOf('\r\n\r\n') + 4);
const sent = new NativeFrameDecoder().push(to);
const received = new NativeFrameDecoder().push(from);
const exchange = sent.find(f => f.header.opcode === 0xc6)!;
const reply = received.find(f => f.header.opcode === 0xc6)!;
const seed = tea(exchange.wire.subarray(32), INITIAL_KEY, true).subarray(4, 20);
const challenge = tea(reply.wire.subarray(32), INITIAL_KEY, true).subarray(0, 16);
const key = deriveSessionKey(reply.header.sessionId, seed, challenge);
const decoded = [];
for (const [direction, frames] of [['sent', sent], ['received', received]] as const) {
  for (const f of frames) {
    if ([0x67, 0xc6, 0x65, 0x66].includes(f.header.opcode)) continue;
    const payload = f.header.cipherMode === 0x1000 ? f.wire.subarray(32) : tea(f.wire.subarray(32), key, true);
    decoded.push({ direction, header: f.header, hex: payload.toString('hex'), text: payload.toString('utf8') });
    console.log({ direction, opcode: f.header.opcode.toString(16), bytes: payload.length,
      keys: [...payload.toString('utf8').matchAll(/"([a-zA-Z_]+)"\s*:/g)].map(m => m[1]).filter((v, i, a) => a.indexOf(v) === i),
      methods: [...payload.toString('utf8').matchAll(/(?:GET|POST) (\/[a-zA-Z0-9_/.\-]*)/g)].map(m => m[0]) });
  }
}
await Bun.write('.local/native-capture-decoded.json', JSON.stringify(decoded, null, 2));
