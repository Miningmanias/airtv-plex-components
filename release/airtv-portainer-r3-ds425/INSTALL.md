# AirTV bridge r3: Portainer logging

1. Stop Live TV when ready to update; avoid interrupting scheduled recordings.
2. Import airtv-plex-bridge-ds425-amd64.tar.gz into your Synology Portainer environment under Images > Import.
3. In the EXISTING stack editor, change ONLY the image line to:

   image: airtv-plex-bridge:2026.10.25-r3-ds425-amd64

4. Keep your current environment variables, including your 1080/8000 settings if enabled. Update the stack with image pulling disabled.
5. Open the container Logs view, enable auto-refresh and start a channel in Plex.

No new stack or Plex tuner setup is needed. The complete supplied Stack is available for a fresh installation; its conservative defaults remain profile 12/5000. PRIVATE-config.env contains the local tuner credential and must stay private. No credentials, firmware, recordings or recovered keys are inside the image.

Logs are JSON, one event per line, with UTC timestamps (Portainer may also show its own timestamps). Every stream event contains a short stream ID, channel number/name and tuner label. Use the stream ID to follow one viewing session when two tuners are running.

Events:
- stream-request: requested resolution code/readable size, target encoder bitrate in kbps, requested frame rate and tuner occupancy.
- tuner-stage: connecting, authenticated, channel-selected, encoder-configured and media-connected. Errors include the stage at which they occurred.
- first-media: startup delay in milliseconds.
- video-format: actual H264 width, height and progressive/interlaced scan read from the video SPS. Repeats when those properties change.
- stream-stats: every 10 seconds; actual video format, recent receivedKbps, averageKbps, totalBytes, elapsedSeconds, idleSeconds and decoded clear/encrypted block counts.
- stream-released: final statistics, release reason and remaining tuner occupancy.
- stream-error/source-ended/source-closed/tuner-busy: failures, upstream disconnects or exhausted bridge slots. An upstream connection ending with zero bytes is explicitly recorded as an error.

Important meanings:
- tuner bridge-1/bridge-2 identifies the bridge slot. The physical hardware tuner index is not exposed by the native protocol used here. Labels can be reused; stream IDs distinguish sessions.
- requested settings are separate from actualVideo. The AirTV may reduce resolution with two viewers. A resolution logged as unknown means no valid SPS has arrived yet; it is not filled in from the request.
- receivedKbps measures decrypted MPEG-TS arriving at the bridge, including audio and TS overhead. It is NOT a measured video-only encoder bitrate or Plex's outgoing transcoded bitrate. The first sample covers the interval since first media; subsequent samples cover about 10 seconds.
- scan=interlaced describes the incoming AirTV video. Plex handles its own deinterlacing/transcoding separately.
- timestamps are UTC. No device password, media key, OAuth/account token, HTTP authorization header or raw packet is logged.

The existing Docker log rotation remains max-size 5m, max-file 3. No extra mounts or ffmpeg installation are needed. To roll back, restore image tag airtv-plex-bridge:2026.10.25-r2-ds425-amd64 and update without pulling.


Validation: all 23 tests passed inside the final image and type checking passed. Separate real-tuner CBS 2.1 and NBC 5.1 requests delivered 25 seconds each at actual 1920x1080 interlaced. Logged format matched FFprobe; 18-second decode intervals were clean, with no >100 ms video timestamp gaps. Both slots were idle afterward. Restart, health and graceful shutdown passed. Your NAS stack has not been modified by these tests.
