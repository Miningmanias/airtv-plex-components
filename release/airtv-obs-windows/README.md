# AirTV OBS for Windows

A portable Windows x64 CLI that connects directly to your AirTV, lets you choose a channel, and supplies a local live video/audio URL for an OBS Media Source. It does not record, transcode, install drivers, modify Plex, open firewall ports or expose a LAN service. No Bun, Node, Docker, VLC or ffmpeg installation is required to run it.

## Start

1. Extract the entire ZIP into a folder.
2. Keep AirTV-OBS.exe and airtv-obs.json together. The config is preconfigured for your tuner at 192.168.10.58 and contains its local device password. Keep the folder/ZIP private.
3. Double-click Start-AirTV-OBS.cmd, or open a terminal in this folder and run:

   .\AirTV-OBS.exe

4. Choose a channel number, such as 5.1. A whole number such as 5 means 5.1.

You can start a channel directly:

   .\AirTV-OBS.exe 5.1

The CLI waits without acquiring a tuner until OBS connects. Leave it running while using OBS. Type quit or press Ctrl+C to close it and release its tuner.

## Add to OBS (once)

1. Add a Media Source to your scene. Name it AirTV.
2. Uncheck Local File.
3. Input: http://127.0.0.1:8787/live.ts
4. Input Format: mpegts
5. Keep Seekable disabled if shown. Set Reconnect Delay to 2 seconds if shown.
6. Enable Close file when inactive if you want the tuner released when the source is hidden/inactive. Alternatively remove/disable the source or close OBS when finished.
7. Click OK. The video appears in the scene and its audio appears in the OBS mixer.

These are live broadcast frames. If the CLI reports interlaced video and you see combing during motion, right-click the source in OBS and select Deinterlacing > Yadif 2x and Top Field First. The CLI reports the incoming scan type; it does not deinterlace or upscale the video itself.

Official OBS reference: https://obsproject.com/kb/media-sources
Media-source setting names: https://github.com/obsproject/obs-studio/blob/master/plugins/obs-ffmpeg/data/locale/en-US.ini
OBS deinterlacing modes: https://github.com/obsproject/obs-studio/blob/master/docs/sphinx/reference-sources.rst

## Change channels without changing the OBS URL

In the CLI window, type a new number and press Enter:

   2.1

or:

   channel 5.1

The program closes its old tuning session, selects the new number, and waits for OBS to reconnect to the same URL. If OBS does not automatically reconnect, use the Media Source restart button (or hide and show the source). Cleanup may take a few seconds before the next connection can start.

Other commands while running:

   list           Show scanned channels
   list NBC       Filter by channel name or number
   status         Selected channel, viewer state, actual format, bytes, last error
   quit           Stop and release the tuner

Other launch commands:

   .\AirTV-OBS.exe list
   .\AirTV-OBS.exe discover
   .\AirTV-OBS.exe --help
   .\AirTV-OBS.exe 5.1 --profile 12 --bitrate 5000
   .\AirTV-OBS.exe 5.1 --host 192.168.10.58 --port 8788

If you change --port, change the port in OBS too. --config PATH selects a separate private JSON configuration. Default config is resolved beside the executable, regardless of the terminal's current folder.

## Behavior and limits

- This connects to the AirTV directly, independently of your Plex/Portainer bridge. It uses one AirTV tuning/encoding session while OBS is connected. Plex can still use the other available session, but simultaneous full 1080 is not guaranteed. This program never deliberately kicks off another viewer.
- One media viewer per CLI instance. Close any VLC/ffmpeg/test viewer before connecting OBS. A second viewer gets HTTP 503 while the first owns the stream or the tuner is cleaning up.
- Default encoder request: profile 16 (1080), 8000 kbps. Actual resolution/scan is printed when video arrives. The AirTV can reduce output under concurrent load. --profile 12 --bitrate 5000 requests the lower-resolution mode tested earlier.
- Reported kbps is received MPEG-TS, including audio/overhead; it is not OBS's eventual output encoding bitrate.
- The older native firmware truncates its channel-list response. We display the 74 complete entries available from it, but you may type any known major.minor channel number to tune a scanned channel missing from that list.
- Initial setup/channel scan in Sling must remain available on the tuner. The CLI uses the recovered LOCAL device credential; it never asks for your Sling account login. Complete offline/cloud independence of the AirTV firmware is not established.
- The URL binds only to 127.0.0.1. Use OBS on the same PC. There is no LAN bind option and no firewall changes are required.
- Status endpoint: http://127.0.0.1:8787/status. No password is returned or logged.
- The program writes no video/audio files and has no recording command. Short memory buffers support normal network backpressure.

## Troubleshooting

If port 8787 is in use, choose --port 8788 and update OBS's Input. If you get no video, check the console/status error and ensure the AirTV is powered on and has a spare tuner; stop an unused live viewer and try again. Do not reset the AirTV. If its address changes, edit only host in airtv-obs.json or use --host.

No files need to be copied into OBS or Portainer. Your NAS setup is unchanged.

## Validation and source

The compiled native Windows executable was launched from a different working directory, read the config beside itself, retrieved the real tuner lineup, served live CBS/NBC to an FFmpeg HTTP client, and decoded 12 seconds of each without errors. Live resolution was reported correctly; disconnects released the tuner; CLI channel selection and clean quit (exit 0) passed. No video was saved during these tests. Actual OBS UI rendering has not been tested. VALIDATION.json records the results.

Four focused tests cover CLI validation, preserving the first TS packet, lazy acquisition, a second viewer being rejected, channel switching, disconnect cleanup, empty-source failure and tuner errors. Type checking passed. The core tuner/decryption code comes from the tested r3 Plex bridge and is included as source. Build from source/ with Bun 1.3.14: bun install --frozen-lockfile, bun run typecheck, bun test, bun run build. Compiled Windows binaries bundle the runtime: https://bun.sh/docs/bundler/executables
