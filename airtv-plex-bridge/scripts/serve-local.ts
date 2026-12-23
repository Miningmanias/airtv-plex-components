import { existsSync, mkdirSync } from 'node:fs';
import { serve } from '../src/server';
import { readCredentials } from '../src/private-files';
import { deviceId } from '../src/hdhomerun';

mkdirSync('.local/bridge-run', { recursive: true });
if (existsSync('.local/bridge-run/stop.flag')) throw new Error('Remove the bridge stop flag intentionally before restarting.');
const bridge = await serve({ host: '192.168.10.58', credentials: await readCredentials() },
  { port: 8098, baseUrl: 'http://192.168.10.133:8098', deviceId: deviceId(0x12345670),
    bindHost: '192.168.10.133', allowedPeers: ['192.168.10.241'], localHealthAddress: '192.168.10.133' });
await Bun.write('.local/bridge-run/ready.json', JSON.stringify({ pid: process.pid, started: new Date().toISOString(), url: 'http://192.168.10.133:8098' }));
let closing = false;
async function close() {
  if (closing) return;
  closing = true;
  clearInterval(timer);
  await bridge.close();
  await Bun.write('.local/bridge-run/stopped.json', JSON.stringify({ stopped: new Date().toISOString() }));
  process.exit(0);
}
const timer = setInterval(() => { if (existsSync('.local/bridge-run/stop.flag')) void close(); }, 1000);
for (const signal of ['SIGINT', 'SIGTERM'] as const) process.once(signal, () => { void close(); });
