import { readFile } from 'node:fs/promises';
import type { DeviceConnection } from './airtv/tuner';

export interface Options {
  command: 'stream' | 'list' | 'discover' | 'help'; channel?: string;
  config: string; host?: string; port: number; profile: number; bitrate: number;
}
export function parseOptions(args: string[], defaultConfig: string): Options {
  const options: Options = { command: 'stream', config: defaultConfig, port: 8787, profile: 16, bitrate: 8000 };
  for (let i = 0; i < args.length; i++) {
    const arg = args[i]!;
    if (arg === '--help' || arg === '-h' || arg === 'help') { options.command = 'help'; continue; }
    if (['list', 'discover'].includes(arg)) { options.command = arg as 'list' | 'discover'; continue; }
    if (arg.startsWith('--')) {
      const value = args[++i]; if (!value || value.startsWith('--')) throw new Error(`Missing value for ${arg}`);
      switch (arg) {
        case '--host': options.host = value; break;
        case '--config': options.config = value; break;
        case '--port': options.port = Number(value); break;
        case '--profile': options.profile = Number(value); break;
        case '--bitrate': options.bitrate = Number(value); break;
        default: throw new Error(`Unknown option: ${arg}`);
      }
    } else if (!options.channel && /^\d+(\.\d+)?$/.test(arg)) options.channel = normalizeChannel(arg);
    else throw new Error(`Unknown argument: ${arg}`);
  }
  if (!Number.isInteger(options.port) || options.port < 1024 || options.port > 65535) throw new Error('Local port must be 1024-65535');
  if (![5, 12, 16].includes(options.profile)) throw new Error('Profile must be 5, 12 or 16');
  if (!Number.isInteger(options.bitrate) || options.bitrate < 500 || options.bitrate > 16000) throw new Error('Bitrate must be 500-16000 kbps');
  return options;
}
export function normalizeChannel(input: string) {
  const value = input.trim();
  if (!/^\d{1,5}(\.\d{1,5})?$/.test(value)) throw new Error('Use a channel number such as 5.1');
  const [major, minor = '1'] = value.split('.');
  if (Number(major) < 1 || Number(major) > 65535 || Number(minor) < 1 || Number(minor) > 65535) throw new Error('Channel number out of range');
  return `${Number(major)}.${Number(minor)}`;
}
export async function loadDevice(options: Pick<Options, 'config' | 'host'>): Promise<DeviceConnection> {
  let value: unknown;
  try { value = JSON.parse(await readFile(options.config, 'utf8')); }
  catch { throw new Error(`Cannot read the AirTV config: ${options.config}. Keep airtv-obs.json beside the executable, or use --config PATH.`); }
  if (!value || typeof value !== 'object') throw new Error('AirTV config must be a JSON object');
  const config = value as Record<string, unknown>;
  const host = options.host ?? config.host;
  const username = config.username ?? 'admin', password = config.password;
  if (typeof host !== 'string' || !host || /[\s/]/.test(host) || typeof username !== 'string' || typeof password !== 'string' || !password || username.length > 16 || password.length > 16) throw new Error('Config needs host, username and a local device password of at most 16 characters');
  const port = config.devicePort ?? 5401;
  if (typeof port !== 'number' || !Number.isInteger(port) || port < 1 || port > 65535) throw new Error('Invalid devicePort in config');
  return { host, port, credentials: { username, password } };
}
