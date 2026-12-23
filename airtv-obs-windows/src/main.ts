import path from 'node:path';
import { createInterface } from 'node:readline/promises';
import { discover, parseDiscoveryReply } from './airtv/discovery';
import { getChannels, type Channel } from './airtv/tuner';
import { parseOptions, loadDevice, normalizeChannel } from './options';
import { createOutput } from './output';

declare const AIRTV_OBS_BUILD: boolean;
const compiled = typeof AIRTV_OBS_BUILD !== 'undefined' && AIRTV_OBS_BUILD;
const directory = compiled ? path.dirname(process.execPath) : path.resolve(import.meta.dir, '..');
const HELP = `AirTV OBS 1.0 - local live TV for OBS (Windows x64)

Usage:
  AirTV-OBS.exe                  List channels and choose interactively
  AirTV-OBS.exe 5.1              Select channel 5.1; wait for OBS
  AirTV-OBS.exe list             List scanned channels
  AirTV-OBS.exe discover         Find AirTV devices on the LAN

Options:
  --host 192.168.10.58           Override tuner address
  --config PATH                 Private JSON config (default beside the EXE)
  --port 8787                   Local OBS HTTP port
  --profile 16                  AirTV encoder profile: 16=1080, 12=lower resolution
  --bitrate 8000                Requested encoder bitrate in kbps

Running commands: 5.1 | channel 5.1 | list [name/number] | status | quit
OBS URL: http://127.0.0.1:8787/live.ts (Media Source, Local File unchecked)
No recordings, no cloud login, no Windows webcam driver. One OBS viewer at a time.
`;
const printChannels = (channels: Channel[], filter = '') => {
  const search = filter.toLowerCase();
  for (const channel of channels.filter(c => `${c.number} ${c.name}`.toLowerCase().includes(search))) console.log(`${channel.number.padEnd(8)} ${channel.name}`);
};

async function main() {
  const options = parseOptions(process.argv.slice(2), path.join(directory, 'airtv-obs.json'));
  if (options.command === 'help') { console.log(HELP); return; }
  if (options.command === 'discover') {
    const replies = await discover(options.host ?? '255.255.255.255');
    const seen = new Set<string>();
    for (const reply of replies) {
      try { const d = parseDiscoveryReply(reply.data, reply.address); if (!seen.has(d.address)) { console.log(`${d.address}:${d.port}  ${d.name}`); seen.add(d.address); } } catch {}
    }
    if (!seen.size) console.log('No discovery replies. You can specify --host ADDRESS.');
    return;
  }
  const device = await loadDevice(options);
  process.env.AIRTV_ENCODER_RESOLUTION = String(options.profile);
  process.env.AIRTV_ENCODER_BITRATE_KBPS = String(options.bitrate);
  console.log(`AirTV OBS 1.0 - ${device.host}:${device.port}`);
  const channels = await getChannels(device);
  if (options.command === 'list') { printChannels(channels); return; }
  const input = createInterface({ input: process.stdin, output: process.stdout, terminal: Boolean(process.stdin.isTTY) });
  let channel = options.channel;
  if (!channel) {
    printChannels(channels);
    try {
      while (!channel) {
        const answer = await input.question('Choose channel (for example 5.1), or q to quit: ');
        if (/^(q|quit|exit)$/i.test(answer.trim())) { input.close(); return; }
        try { channel = normalizeChannel(answer); } catch (error) { console.error((error as Error).message); }
      }
    } catch { input.close(); throw new Error('Pass a channel number when running without an interactive console'); }
  }
  const title = (value: string) => channels.find(c => c.number === value)?.name ?? '(not in the truncated scanned list; tuning by number)';
  let output: Awaited<ReturnType<typeof createOutput>>;
  try { output = await createOutput(device, channel, options.port); } catch (error) { input.close(); throw error; }
  console.log(`Selected ${channel}: ${title(channel)}`);
  console.log(`Requested profile ${options.profile}, ${options.bitrate} kbps. Actual video details appear when OBS connects.`);
  console.log(`\nOBS Media Source URL: ${output.url}`);
  console.log('Uncheck Local File in OBS, enter the URL, and set Input Format to mpegts.');
  console.log('Commands: channel number, list [filter], status, quit. Ctrl+C also stops.\n');
  let finish!: () => void;
  const done = new Promise<void>(resolve => { finish = resolve; });
  let closing: Promise<void> | undefined;
  const close = () => closing ??= (async () => { input.close(); await output.close(); console.log('AirTV tuner released. Goodbye.'); finish(); })();
  const interrupt = () => { void close().catch(error => { console.error(error.message); process.exitCode = 1; finish(); }); };
  process.once('SIGINT', interrupt); process.once('SIGTERM', interrupt); input.on('SIGINT', interrupt);
  let commands = Promise.resolve();
  input.on('line', line => {
    commands = commands.then(async () => {
      if (closing) return;
      const command = line.trim(); if (!command) return;
      if (/^(q|quit|exit)$/i.test(command)) { await close(); return; }
      if (/^status$/i.test(command)) { console.log(JSON.stringify(output.status(), null, 2)); return; }
      if (/^list(\s|$)/i.test(command)) { printChannels(channels, command.slice(4).trim()); return; }
      if (/^(help|\?)$/i.test(command)) { console.log('Commands: 5.1 | channel 5.1 | list [filter] | status | quit'); return; }
      const next = normalizeChannel(command.replace(/^channel\s+/i, ''));
      console.log(`${next}: ${title(next)}`); await output.select(next);
    }).catch(error => console.error(error instanceof Error ? error.message : 'Command failed'));
  });
  await done;
  process.removeListener('SIGINT', interrupt); process.removeListener('SIGTERM', interrupt);
}
try { await main(); } catch (error) { console.error(`AirTV OBS: ${error instanceof Error ? error.message : 'Unexpected failure'}`); process.exitCode = 1; }
