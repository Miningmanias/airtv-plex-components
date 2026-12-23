# AirTV Plex components

These TypeScript modules come from the r3 AirTV-to-Plex project. They answer two questions that came up during testing on a Synology NAS:

- What does the virtual tuner advertise to Plex?
- What resolution, scan format and data rate actually arrive in the video stream?

**Scope:** This repository contains the discovery responder, peer filter, stream diagnostics and offline tests. It is not a flashable firmware image or a complete Plex tuner. The AirTV retained its factory firmware. There is no device login, tuning client, media server, Docker image or Portainer stack here. Cloning this repository alone will not add live channels to Plex.

## Run the tests

Use [Bun](https://bun.sh/) (tested with 1.3.14). From the repository root run:

~~~sh
bun test
~~~

No package installation, network access, Plex account, antenna or tuner is required for the tests. The fixtures use synthetic MPEG transport packets and H.264 headers generated from solid colors. The discovery tests build packets in memory without binding a socket.

## Inspect a transport stream

For a local, unencrypted H.264 MPEG-TS file that starts on a 188-byte packet boundary, save this example as `inspect.ts` in the project root:

~~~ts
import { createReadStream } from 'node:fs';
import { StreamTelemetry } from './src/airtv/telemetry';

const file = process.argv[2];
if (!file) throw new Error('Pass a transport stream file path');
const monitor = new StreamTelemetry();
for await (const chunk of createReadStream(file)) monitor.push(chunk);
console.log({ bytes: monitor.bytes, format: monitor.video ?? 'unknown' });
~~~

~~~sh
bun inspect.ts ../sample.ts
~~~

The file extension is arbitrary. A Blu-ray M2TS file with 192-byte packets will not work. Keep media outside the repository. File reads run at disk speed, so use this example for format detection only.

### Measure a live feed

Create one monitor per stream. Call `push(chunk)` whenever bytes arrive and `snapshot()` at regular intervals, for example every ten seconds. Stop the timer when the stream closes. A snapshot advances the interval counter, so share its result if multiple consumers need the same sample.

| Field | Interpretation |
| --- | --- |
| actualVideo | Latest H.264 dimensions after cropping and scan classification, or unknown until a valid sequence parameter set arrives |
| receivedKbps | Total transport bytes since the previous sample × 8 divided by elapsed milliseconds |
| averageKbps | Overall transport rate since the first bytes arrived |
| firstByteMs | Time from monitor creation to the first chunk, or null before data arrives |
| idleSeconds | Time since the latest chunk, or null before data arrives |
| totalBytes | All input bytes including audio, headers and padding |
| elapsedSeconds | Time since monitor creation |

The monitor reads video packet headers and Annex B H.264 sequence parameter sets. It does not decode pictures, deinterlace, record, transcode or measure frame rate. Field-capable coding is reported as interlaced. Individual pictures can vary. Use a decoder for frame-by-frame analysis.

## Discovery and network behavior

| Module | Purpose |
| --- | --- |
| src/hdhomerun.ts | Creates a virtual device ID, constructs an HDHomeRun-style discovery response and optionally listens for IPv4 discovery queries |
| src/access.ts | Matches a socket peer against an exact IPv4 allowlist, including IPv4-mapped IPv6 addresses |
| src/airtv/telemetry.ts | Tracks transport throughput and parses H.264 format changes across fragmented chunks |

To examine a reply without announcing a device, run this from the repository root:

~~~sh
bun -e "import {deviceId,discoveryReply} from './src/hdhomerun'; console.log(discoveryReply(deviceId(0x12345670),'http://192.0.2.10:8098',2).toString('hex'))"
~~~

The address is a documentation example. The number 2 advertises two logical slots. It does not reserve hardware or identify a physical tuner.

Calling `listenDiscovery(id, baseUrl, tuners, allowedPeers)` binds UDP 65001 on all IPv4 interfaces. It returns a socket that the caller must close. Supply an explicit list of trusted peer IPs. An empty list rejects everyone and omitting the list permits everyone. This filter does not protect a separate HTTP server. Keep discovery on a trusted LAN.

The original deployment used TCP 8098 for HTTP. Discovery advertises a base URL and a lineup URL. A separate server must provide the advertised HTTP resources and playable streams. Only enable the listener when those services already exist.

## Notes from the original AirTV tests

The original black AirTV was running stock firmware 03.05.164. These observations describe one setup and are not requirements for running the tests.

| Observed video | Interpretation |
| --- | --- |
| 1920 × 1080 | Interlaced, top field first, roughly 29.97 frames or 59.94 fields per second |
| 1280 × 720 | Some sessions reported interlaced coding |
| 1280 × 540 | Progressive in the sample tested |

A requested resolution is not a guarantee. During one two-stream test, one stream dropped to 720 lines while the other stayed at 1080. The transport rate includes more than the requested video bitrate. Plex may also transcode after it receives the stream. These diagnostics describe the input, so check the Plex playback dashboard separately for hardware transcoding.

## Troubleshooting

- **Unknown format with increasing bytes:** Verify 188-byte alignment, H.264 Annex B video and the presence of a sequence parameter set. The parser does not resynchronize arbitrary byte offsets or parse HEVC.
- **Zero rate and rising idle time:** No bytes arrived during the sample interval. Check the input source before changing video quality.
- **A reply is visible but Plex cannot load channels:** Discovery alone cannot serve a lineup. Check the HTTP service from the Plex host.
- **Jerky motion with steady throughput:** Inspect the scan format and player deinterlacing settings. A lower bitrate cannot convert interlaced video to progressive video.

## Project boundaries

This independent project contains no vendor firmware, device credentials, captured broadcasts or private network configuration. Keep those files out of commits and issue reports. The tests validate the individual modules only. They do not exercise a live tuner or a Plex installation.
