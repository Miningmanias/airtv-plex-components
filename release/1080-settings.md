# Optional 1080 setting for the existing r2 image

In the existing Portainer stack's Environment variables, set:

AIRTV_ENCODER_RESOLUTION=16
AIRTV_ENCODER_BITRATE_KBPS=8000

Keep image airtv-plex-bridge:2026.10.25-r2-ds425-amd64 and all other variables. Update the stack without pulling, then stop and restart Live TV. No new image import is needed. If the editor uses literal values instead of ${...} substitutions, change the two values directly in its environment section.

Channel 2.1 tested as H.264 1920x1080, top-field-first interlaced, 29.97 frames/second. Deinterlacing produced clean progressive output in the local validation. Plex's playback/transcoding settings determine how it delivers that video to the iPhone; these AirTV settings alone do not force Plex to serve 1080p.

Two simultaneous 45-second captures stayed continuous and decoded cleanly over the tested 40-second interval, but the AirTV reduced CBS to 1280x720 while NBC remained 1920x1080. Dual full-resolution 1080 is not established. These settings request 1080; actual output depends on the tuner encoder's current load and source channel.

Rollback: AIRTV_ENCODER_RESOLUTION=12, AIRTV_ENCODER_BITRATE_KBPS=5000, then update the stack and restart playback. The original r2 ZIP and defaults have been preserved.
