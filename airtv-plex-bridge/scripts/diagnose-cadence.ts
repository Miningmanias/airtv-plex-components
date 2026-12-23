import { openTuner } from '../src/airtv/tuner';
import { readCredentials } from '../src/private-files';

const [host, channel, prefix, seconds = '20'] = process.argv.slice(2);
if (!host || !channel || !prefix) throw new Error('Pass host, channel, and output prefix.');
const duration = Number(seconds);
if (!Number.isFinite(duration) || duration < 5 || duration > 60) throw new Error('Capture duration must be 5-60 seconds');
const started = performance.now();
const tuner = await openTuner({ host, credentials: await readCredentials() }, channel);
const chunks: Buffer[] = [];
let bytes = 0, first = 0, last = 0, longestIdleMs = 0;
let captureTimer: ReturnType<typeof setTimeout> | undefined;
try {
  await new Promise<void>((resolve, reject) => {
    const startup = setTimeout(() => reject(new Error('No media within 15 seconds')), 15000);
    tuner.stream.on('data', (chunk: Buffer) => {
      const now = performance.now();
      if (!first) {
        first = now; clearTimeout(startup);
        captureTimer = setTimeout(resolve, duration * 1000);
      }
      if (last) longestIdleMs = Math.max(longestIdleMs, now - last);
      last = now; chunks.push(Buffer.from(chunk)); bytes += chunk.length;
      if (bytes > 64000000) { clearTimeout(captureTimer); reject(new Error('Capture exceeded byte limit')); }
    });
    tuner.stream.once('error', error => { console.error('Decoded stream error:', error.message); clearTimeout(startup); clearTimeout(captureTimer); reject(error); });
    tuner.stream.once('close', () => { clearTimeout(startup); clearTimeout(captureTimer); reject(new Error(`AirTV closed before capture completed (${bytes} bytes)`)); });
    tuner.stream.resume();
  });
} finally { clearTimeout(captureTimer); await tuner.close().catch(error => console.error('Capture cleanup:', error.message)); }
await Bun.write(`${prefix}.ts`, Buffer.concat(chunks));
const summary = { channel, requestedFps: 30,
  requestedResolution: Number(process.env.AIRTV_ENCODER_RESOLUTION ?? 16), captureSeconds: duration,
  requestedKbps: Number(process.env.AIRTV_ENCODER_BITRATE_KBPS ?? 8000), bytes,
  firstByteDelaySeconds: (first - started) / 1000, arrivalSpanSeconds: (last - first) / 1000,
  longestIdleMs };
await Bun.write(`${prefix}.json`, JSON.stringify(summary, null, 2));
console.log(summary);
