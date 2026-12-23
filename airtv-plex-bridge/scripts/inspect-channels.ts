import { AirTvSession } from '../src/airtv/session';
import { readCredentials } from '../src/private-files';

const host = process.argv[2];
if (!host) throw new Error('Pass the AirTV address.');
const session = await AirTvSession.connect(host, await readCredentials());
try {
  const request = Buffer.alloc(256);
  request.writeUInt32LE(0x400);
  const reply = await session.command(0x8a, request);
  await Bun.write('.local/channel-response.bin', reply.payload);
  console.log({ header: reply.header, bytes: reply.payload.length,
    prefix: reply.payload.subarray(0, 32).toString('hex'),
    text: reply.payload.subarray(4).toString('utf8').slice(0, 5000) });
} finally { await session.close(); }
