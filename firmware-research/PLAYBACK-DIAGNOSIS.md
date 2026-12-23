# AirTV playback diagnosis - October 25, 2026

## Result

Plex hardware video transcoding was observed active for the local iPhone session. The bridge's native AirTV stream handling remains incomplete. No corrected container has been released, and the installed image/Stack has not been changed during these diagnostics.

## Evidence

- Plex Dashboard reported H.264 to H.264 Transcode (hw), with AAC Direct Stream, for the iPhone on the home LAN.
- The user stopped Live TV before isolated native tuner tests. Each diagnostic sent stop=3 on the same control session it acquired, then logged out and closed its sockets.
- A phone/Sling reference capture and new bridge captures contain 188-byte metadata packets beginning `47 1f ff 30 29`. Their byte 15 alternates between 0 and 2. Bytes 16-19 encode the following block length in big-endian order.
- In the phone capture, a clear 95,880-byte block is followed by a 95,888-byte opaque block. MPEG-TS sync is lost at offset 192,512, exactly after a metadata packet marking type 2. This pattern repeats in current bridge captures.
- The bridge currently forwards the native socket directly as MPEG-TS. Generic TS demuxers skip unreadable blocks, leaving media timestamp gaps. This is a strong explanation for the reported jerky picture. Direct confirmation that decoding these blocks fixes iPhone playback is still required.
- A 20-second 1000 kbps test produced 329 readable video packets across 20.12 seconds of media time, with 14 gaps exceeding 100 ms and a maximum gap of about 0.90 seconds. Other trials show the same problem at higher bitrate and different requested frame rates.
- A later full-resolution-request test captured 9,450,712 bytes over 19.98 seconds. It still contained 41 type-2 blocks out of 100 metadata blocks and 40 video timestamp gaps over 100 ms. The device actually output 1280x540, so the requested resolution did not establish a full-resolution bypass.

## Experiments that did not fix playback

Changing requested frame rate, using captured phone encoder/capability flags, copying socket buffers, lowering bitrate, and varying the native stream-encryption field did not eliminate type-2 blocks. Unsupported field values returned native status 13. Additional update-mask combinations also retained opaque blocks.

Known control-session keys, encoder seeds, credentials, metadata candidates, and common key transformations did not yield valid TS with the tested TEA/AES modes. This is a bounded investigation, not proof that these algorithms are absent. No brute-force credential search was performed.

The stream layout resembles the lightweight TS mechanism described by Dish in [US11698987B2](https://patents.google.com/patent/US11698987B2/en), which describes clear metadata interleaved with encrypted blocks and account-derived or separate streaming keys. The patent is supporting context, not a verified specification of this firmware or its key derivation.

## Remaining dependency

A validated fix requires the original AirTV native media key negotiation/decryption implementation, or a proven clear-stream mode. The next useful analysis artifact is a native Sling/AirTV player library or the device firmware image. Neither has been acquired. An attempted public Android package download returned HTTP 403; the tuner did not accept its local streaming credential as an SSH credential. Router capture access is unavailable. No replacement firmware can be safely built from the current evidence.

Once the implementation is recovered, validate complete block consumption and TS continuity, then sustained audio/video timing, followed by real iPhone playback and simultaneous-tuner behavior. Short FFmpeg decode checks alone are insufficient.

## Private data and artifacts

Raw captures, decoded tunneled configuration, device credentials, and media remain under airtv-plex-bridge/.local. The tunneled configuration contains account/OAuth secrets. Do not publish this directory or include it in an image/source bundle. Diagnostic output reports counts, lengths, and candidate labels without printing key or token values.

The delivered ZIP and Docker image were not rebuilt from experimental research source. The working tuner source contains experimental options and must be reviewed before any future release. No firmware has been flashed.

## Update: recovered and verified decryption

The official Rooster 3.5.164 application image has now been acquired, decrypted offline, and inspected as ARC700 code. The native stream wraps a 16-byte AES media key using a password-derived key (PBKDF2-HMAC-SHA1, 1313 iterations) and EVP_BytesToKey SHA1 IV (1111 iterations). Its salt starts with the session ID in little endian. Video blocks use AES-128-CBC with PKCS7 padding and an IV starting with the session ID in big endian. The bridge now unwraps rotating keys, decrypts type-2 blocks, strips metadata, and validates MPEG-TS packet alignment.

A fresh channel 2.1 capture after the user power-cycled the tuner delivered 9,204,480 bytes and 602 video packets, with no gaps above 100 ms and no FFmpeg decode errors. Earlier recordings also decode without the former 0.9-second frame gaps after applying this implementation. This establishes the stream fix at the bridge output; playback on the iPhone after deployment remains to be confirmed.

The r2 release uses the original encoder negotiation and adds the verified decoder. Experimental frame-rate options were removed. No custom firmware was flashed. Existing manufacturer-cloud dependence across a completely offline reboot remains untested. Previous statements above about the firmware not being acquired or decryption not being implemented are superseded by this update.

## 1080 tests after r2 deployment

User confirmed all channels play well with r2. Tested the unchanged r2 production source with AIRTV_ENCODER_RESOLUTION=16 and AIRTV_ENCODER_BITRATE_KBPS=8000. Single CBS 2.1: actual 1920x1080 top-field-first interlaced H.264 at 30000/1001 frames/s; 611 video packets over 20.35 seconds, no gaps >100 ms, max 33.367 ms, all TS packet sync/alignment valid, 18 seconds decode plus software deinterlace clean. Concurrent 45-second CBS/NBC test: CBS actually 1280x720 interlaced, NBC 1920x1080 interlaced; both retain regular timestamps and clean 40-second decode/deinterlace. Therefore the configuration enables single-viewer 1080, while the AirTV automatically lowers one stream's resolution under simultaneous load. No installed image or Portainer stack changed; existing r2 image accepts both environment variables. See firmware-research/1080-VALIDATION.json and release/1080-settings.md.

Repeat single-viewer check after dual-tuner release restored 1920x1080 automatically: 45-second capture, 40-second decode/deinterlace clean, no timestamp gaps >100 ms. Native diagnostic sessions released their own tuners and no background capture processes remain.

## r3 logging update

Added src/airtv/telemetry.ts: passive bounded TS/PES/H264 SPS inspection reports actual dimensions/scan, including cropping and changes. No ffmpeg dependency or encoding change. server.ts assigns reusable logical bridge slots, logs correlated JSON events with UTC timestamps, channel, requested settings, connection stages, actual video format, received MPEG-TS kbps, startup/idle timing, byte/block counts, release reason and failures. Statistics every 10 seconds; source ending without any video is explicitly reported as an error. Passwords, key material, OAuth/account tokens and packet data are excluded.

New synthetic SPS tests and a fake-native-device HTTP integration test exercise fragmented input, malformed SPS, format changes, bitrate, release reasons and empty-source errors. The telemetry parser independently matches FFprobe on prior 540p/720/1080i recordings. Build/update artifacts under release/airtv-portainer-r3-ds425, with original r2 package preserved. Portainer installation is a new image import and existing Stack image-tag update; all live environment settings remain the user's choice. No NAS changes made by agent.
