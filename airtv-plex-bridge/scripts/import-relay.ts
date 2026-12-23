import { readdir } from 'node:fs/promises';
import { decodeControl, extractLogin } from '../src/airtv/capture';
import { saveCredentials } from '../src/private-files';

const directory = process.argv[2];
if (!directory) throw new Error('Pass the relay evidence directory.');
let recovered = false;
for (const name of await readdir(directory)) {
  if (!/^connection-\d+-to-airtv\.bin$/.test(name)) continue;
  const bytes = Buffer.from(await Bun.file(`${directory}/${name}`).arrayBuffer());
  const frames = decodeControl(bytes);
  for (const frame of frames) {
    if (frame.header.opcode !== 0x67) continue;
    const credentials = extractLogin(frame.wire);
    if (!credentials?.password) continue;
    await saveCredentials(credentials);
    recovered = true;
  }
}
console.log(recovered ? 'Device credentials saved privately. Validate them against the AirTV before use.'
  : 'No complete device login found in the recorded connections.');
if (!recovered) process.exitCode = 2;
