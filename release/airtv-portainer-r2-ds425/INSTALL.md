# AirTV bridge r2 - Portainer update

This update fixes missing video frames by decrypting the AirTV's native AES video blocks before sending MPEG-TS to Plex. It uses the local device credential already in your stack; the bridge needs no Sling account sign-in. No firmware is flashed. A completely offline reboot has not been tested.

1. Stop Live TV in Plex.
2. In Portainer, select the Synology environment, open Images > Import, and import airtv-plex-bridge-ds425-amd64.tar.gz from this folder.
3. Open your existing AirTV Stack > Editor. Change its image line to:

   image: airtv-plex-bridge:2026.10.25-r2-ds425-amd64

4. Set AIRTV_ENCODER_BITRATE_KBPS to 5000 in the stack's environment variables. Keep resolution 12 and your existing password, addresses, and peer settings. The included portainer-stack.yaml is a complete replacement if needed. Keep the tmpfs entry quoted: "/tmp:rw,noexec,nosuid,size=32m".
5. Update the stack with image re-pulling disabled. The local image uses pull_policy: never.
6. Confirm the container becomes healthy, then start channel 2 on the iPhone. Existing Plex tuner configuration stays valid at 192.168.10.241:8098.

PRIVATE-config.env contains your local tuner password. Keep the ZIP and this file private. The image contains no credentials, firmware images, recovered firmware keys, or recordings. source/ includes the bridge source and synthetic tests only.

Plex was previously observed using hardware transcoding for the iPhone. This fix restores the video arriving at Plex; it does not change Plex hardware settings.

The original release remains available for rollback. To roll back, change the image tag back to airtv-plex-bridge:2026.10.25-ds425-amd64 and update the stack without pulling.

Validation details are in VALIDATION.json and STREAM-VALIDATION.json. Real iPhone playback with this update still needs confirmation after you deploy it. This image retains the original 74-channel truncated-lineup workaround.

Verification: 19 tests and type checking passed. Live single-stream capture decoded completely without errors. Simultaneous CBS/NBC captures had no video timestamp gaps above 100 ms (maximum 33.367 ms); the first 40 seconds of each decoded without errors. Cutting HTTP recordings at 45 seconds left one partial final-frame warning in each complete-file decode. Restart, clean shutdown, and both tuners returning idle passed.
