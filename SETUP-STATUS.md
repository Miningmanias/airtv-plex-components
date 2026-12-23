# AirTV / Plex delivery status

Updated October 25, 2026. The user chose a Docker package they will install through Portainer on their Synology DS425+.

## Delivered package

- release/AirTV-Portainer-DS425.zip: complete user installation bundle, about 66 MB.
- release/airtv-portainer-ds425/INSTALL.md: Portainer import, Stack deployment, and Plex setup instructions.
- Importable image: airtv-plex-bridge:2026.10.25-ds425-amd64, linux/amd64, Bun 1.3.14 baseline runtime; base pinned by digest.
- portainer-stack.yaml plus PRIVATE-config.env: preconfigured AirTV 192.168.10.58, NAS 192.168.10.241, HTTP 8098. No NAS host-file mounts are required.
- Runtime source, 14 tests, validation report, and SHA-256 checksums are included.

The private env file contains the recovered local device credential. It is separate from the image. Do not publish this ZIP/config file. The image was scanned and contains no device credential, phone capture, or media sample.

## Verification

The real AirTV accepted the recovered credential and returned its channels. All 14 tests passed inside the final image. TypeScript checking passed. Tests used the same non-root user, read-only filesystem, no-capabilities setting, and no-new-privileges restriction as the supplied Stack.

The final container streamed CBS 2.1 and NBC 5.1 simultaneously using encoder profile 12 at 5000 kbps. Their captured resolutions were 1280x540 and 1280x720, both H.264 with AAC in MPEG-TS. FFmpeg decoded seven seconds from each without errors. Both bridge tuners returned to idle, container restart and the health command passed, and graceful shutdown exited 0. The exported Docker archive was loaded successfully to verify importability.

The container uses local device credentials and does not sign in to Sling. Complete cloud independence after an offline AirTV reboot is untested. No firmware was written or flashed.

## Remaining installation steps for the user

Import the image into the Synology environment in Portainer, upload the Stack file and load PRIVATE-config.env, then deploy. Add 192.168.10.241:8098 in Plex Live TV & DVR and select the user's actual ZIP-code antenna guide and channel mappings. If Plex uses a bridged Docker network, add its exact container IP to PLEX_ALLOWED_IPS as described in the guide.

The user installed the supplied image through Portainer and configured Plex Live TV. Playback reaches the iPhone but was reported jerky. No authenticated NAS or Portainer management session is available to the agent.

## Known limits

Original AirTV firmware truncates the channel-list JSON at 7 KiB. The bridge recovers 74 complete entries and explicitly warns that the remaining tail is missing. Dual 1080p caused decode corruption in one test; the supplied lower profile passed dual-stream decoding. An earlier single-viewer 1080p sample passed, but dual 1080p is not established.

## Cleanup

The temporary Windows bridge and hotspot relay are stopped. The task-specific hotspot firewall rules were removed and the original hotspot idle timeout was restored. No Windows auto-start service was installed and existing Bun block rules remain unchanged. Automatic review rejected earlier background/firewall attempts; a supervised restricted bridge ran temporarily, then was stopped after the user chose Docker packaging.

Docker Desktop had a pre-existing stale runtime-socket error. Its task-started processes were stopped; no factory reset or image/data deletion occurred. The image was instead built with a separate task-only Docker daemon under /tmp/airtv-docker-build-01a17408 in Ubuntu WSL. That daemon is stopped and its build cache remains there. No system Docker daemon/service was installed.

The optional REA source and protocol investigation remain in rea-source and firmware-research/FINDINGS.md. No installable custom firmware or firmware dump was obtained.

## Portainer tmpfs correction

The initial Stack used an unquoted YAML flow list for tmpfs; its commas incorrectly created mounts named noexec, nosuid, and size=32m. All active Compose/Stack files and the delivered ZIP now use one quoted tmpfs string in a block list. Docker Compose JSON output was checked for the five NAS/Portainer configurations and each resolves to one absolute /tmp mount. The image is unchanged. The user can edit the existing Portainer Stack and redeploy while retaining private environment variables. The user subsequently deployed the stack and played Live TV through Plex.


## Playback cadence investigation

Plex Dashboard showed hardware video transcoding active for the iPhone (H.264 to H.264 Transcode (hw)); hardware encoding is being used. The user reported jerky picture on CBS 2 over home Wi-Fi after setting AIRTV_ENCODER_BITRATE_KBPS=1000, then stopped Live TV for isolated tests.

Longer packet inspection supersedes the earlier short FFmpeg checks as evidence of playback quality. Native captures include custom 188-byte null metadata packets followed by alternating clear blocks and opaque blocks marked cipher=2. Cipher blocks have lengths incompatible with raw TS alignment. Passing these bytes directly to Plex loses portions of the media timeline. This is a strong explanation for jerky playback, but a complete stream decoder has not yet been implemented.

Frame-rate, captured native encoder flags, buffer-copy, and stream-cipher flag experiments have not resolved the gaps. Several unsupported cipher settings were rejected with status 13. These experiments are only in the working research source; the delivered image and ZIP have not been rebuilt or changed. Each live diagnostic explicitly releases only its own tuner session. No firmware was flashed.

The private decoded phone capture contains OAuth/account tokens in its tunneled configuration request. Treat all of .local as secret, including native-capture-decoded.json. No account tokens are part of the delivered image or ZIP.

## r2 stream-decryption fix delivered

The recovered firmware media protocol is implemented in the bridge. Release: release/AirTV-Portainer-r2-DS425.zip, tag airtv-plex-bridge:2026.10.25-r2-ds425-amd64. Original r1 preserved. 19 tests inside image and host typecheck pass. After tuner power-cycle, single CBS sample fully decodes cleanly. Hardened Linux container streams CBS/NBC simultaneously for 45 seconds: all TS packets aligned, max DTS interval 33.367 ms, no >100 ms gaps; first 40 seconds decode cleanly. Each abruptly terminated full dual capture has one final partial H264 frame warning. Health shows no active tuners/errors after requests; restart and clean shutdown pass. Image exported and reloaded successfully; isolated Docker daemon stopped. No NAS stack changed by agent and no firmware flashed. User must deploy r2 and confirm iPhone playback. No physical adapter setup needed for this bridge fix; fully offline reboot/cloud independence untested.

## r3 Portainer logging release

Created release/AirTV-Portainer-r3-DS425.zip with image airtv-plex-bridge:2026.10.25-r3-ds425-amd64 (sha256:cfe532d7ac270936512bad018bba21d4e94638afd7cf7103dc88b99a942c24e5). Structured per-stream logs include logical bridge tuner slot, channel name/number, requested profile/bitrate/fps, actual H264 resolution/scan, measured MPEG-TS kbps, latency/idle time/bytes, clear/encrypted block counts, stage errors and release reason. Ten-second statistics; no account/device passwords or keys logged. Source has no encoder or media-decryption behavior changes. All 23 tests passed inside the final image, including HTTP log integration; typecheck passed. Real CBS/NBC 25-second separate captures: 1920x1080 interlaced, no >100ms DTS gaps, clean 18-second decode, logged dimensions matched FFprobe. Health idle/errors null after tests, restart and exit0 verified. Exported image reloaded successfully; isolated build daemon stopped. Test tuners released. User must import r3 and edit existing Stack image tag, preserving current variables. r2 retained for rollback. No NAS deployment performed by agent.

## Windows OBS CLI delivered

Separate program at airtv-obs-windows, executable/package at release/airtv-obs-windows and release/AirTV-OBS-Windows.zip. User selected an OBS Media Source URL rather than a Windows webcam device. Native Windows x64 executable bundles Bun 1.3.14; config airtv-obs.json beside EXE contains recovered local device credential and current address, no account login. CLI supports listing/discovery, numeric channel selection and interactive channel changes/status/quit. Loopback-only http://127.0.0.1:8787/live.ts, no recording/transcoding/video files, one viewer and one native session. Lazy tuner acquisition when OBS connects; explicit viewer disconnect/channel switch/quit releases own tuner. Existing Plex/Portainer unchanged.

Four focused tests plus typecheck pass: options validation, first TS packet preservation, lazy acquisition, second viewer rejection, channel changes, disconnect cleanup, tuning failure and empty-media failure. Native executable (not Bun script) tested from different working directory using config beside EXE, real lineup, CBS/NBC through HTTP decoded 12 seconds each without errors. Channels switched by CLI stdin, viewer sessions returned idle, quit exit0, no video written. Source actual dimensions CBS1280x720i/NBC1920x1080i in those tests, reflecting AirTV encoder load. Actual OBS UI render not tested; instructions supplied. No helper process remains listening afterward.
