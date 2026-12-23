import { openTuner } from '../src/airtv/tuner';
import { readCredentials } from '../src/private-files';

const [host, channel = '2.1', output = '.local/playback-sample.ts'] = process.argv.slice(2);
if (!host) throw new Error('Pass the AirTV address.');
const tuner = await openTuner({ host, credentials: await readCredentials() }, channel);
const chunks: Buffer[] = [];
let bytes = 0;
try {
  await new Promise<void>((resolve, reject) => {
    const deadline = setTimeout(resolve, 12000);
    tuner.stream.on('data', (chunk: Buffer) => {
      chunks.push(chunk); bytes += chunk.length;
      if (bytes >= 24000000) { clearTimeout(deadline); resolve(); tuner.stream.pause(); }
    });
    tuner.stream.once('error', error => { clearTimeout(deadline); reject(error); });
    tuner.stream.once('close', () => { clearTimeout(deadline); resolve(); });
    tuner.stream.resume();
  });
} finally { await tuner.close(); }
if (!bytes) throw new Error('The AirTV delivered no media.');
await Bun.write(output, Buffer.concat(chunks));
console.log({ channel, bytes, output, firstBytes: chunks[0]?.subarray(0, 16).toString('hex') });
