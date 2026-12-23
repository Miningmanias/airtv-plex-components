# AirTV for Plex â€” DS425+ / Portainer

This package is preconfigured for your AirTV at **192.168.10.58** and Plex NAS at **192.168.10.241**. It runs a local HDHomeRun-compatible bridge. It uses your recovered AirTV device credential; no Sling account sign-in is needed by the container. Your AirTV's completed Sling setup/channel scan remains in place.

## Correcting the initial tmpfs deployment error

If deployment reported `invalid mount path: noexec`, replace the Stack's `tmpfs` line with the following and redeploy. The image and private environment variables stay the same; no image re-import is needed.

```yaml
    tmpfs:
      - "/tmp:rw,noexec,nosuid,size=32m"
```

The corrected Stack and this package have been updated. Docker Compose now resolves this as one mount at `/tmp`.

## Install in Portainer

1. Unzip this package on your PC.
2. Open Portainer and select your **Synology Docker environment**.
3. Go to **Images â†’ Import â†’ Select file**. Upload **airtv-plex-bridge-ds425-amd64.tar.gz**. Its image tag is **airtv-plex-bridge:2026.10.25-ds425-amd64**. Import into the same environment where Plex runs.
4. Go to **Stacks â†’ Add stack**. Name it ** **. Choose **Upload** and select **portainer-stack.yaml**.
5. Under **Environment variables**, click **Load variables from .env file** and select **PRIVATE-config.env**. This file already contains the tuner's device credential and your addresses. Keep it private. No NAS folder mounts or manual password copying are needed.
6. Deploy the stack. Leave **Re-pull image** / **Always pull image** disabled if your Portainer version offers that option. The stack uses the imported local image and `pull_policy: never`.
7. Open the container's logs. Expect **AirTV bridge serving 74 channels**. Its health check should become **healthy** within about a minute.

If an image-name field is required during import, use the exact tag above. Do not publish the image or configuration to a registry. The image itself contains no device credentials; the separate private env file supplies them at runtime.

## Add the tuner in Plex

1. Open Plex server **Settings â†’ Live TV & DVR â†’ Set Up Plex Tuner**.
2. If discovery does not find **AirTV Plex Bridge**, choose the manual network-address option and enter **192.168.10.241:8098**.
3. Continue setup, enter your actual broadcast-guide ZIP code, select the antenna lineup, and review channel mappings.
4. Play **2.1 (CBS)** or **5.1 (NBC)**, then stop playback. Plex DVR recordings can be configured normally after the tuner and guide are added.

The bridge permits requests only from the NAS/loopback by default, so opening its lineup from an unrelated PC returns **403**. Use the container health check and Plex for validation.

## If Plex runs in a bridged Docker network

Plex may reach the bridge from its container IP instead of the NAS address. In Portainer, inspect the Plex container's network/IP. Add that exact IP to **PLEX_ALLOWED_IPS** in this stack's environment variables, keeping the NAS and loopback entries, then redeploy. Example: `192.168.10.241,127.0.0.1,172.18.0.5`. Do not copy the example container IP without checking yours. Alternatively, an existing Plex container already using host networking needs no change.

## Settings

| Variable | Supplied value / meaning |
| --- | --- |
| AIRTV_HOST | 192.168.10.58 |
| NAS_IP | 192.168.10.241 |
| BRIDGE_PORT | 8098; change if already in use, then use that port in Plex |
| PLEX_ALLOWED_IPS | NAS and loopback; add Plex's exact container IP only if needed |
| AIRTV_DEVICE_USERNAME / AIRTV_DEVICE_PASSWORD | Recovered local device login; already in PRIVATE-config.env |

Use stable/reserved LAN addresses. The container needs host networking, TCP 8098 for Plex, and UDP 65001 for tuner discovery. No internet-facing port forwarding is required. If the NAS firewall is enabled, allow the Plex server/container to reach these local ports. A port conflict or an incorrect NAS_IP appears in the container logs. Do not replace an existing container named airtv-plex-bridge without inspecting it first.

The container restarts automatically with Docker unless you explicitly stop it. It runs as the unprivileged `bun` user, with a read-only root filesystem, no Linux capabilities, bounded logs, and an HTTP health check. Removing this stack removes only the bridge; it does not remove Plex libraries or change the AirTV firmware.

## Verified and remaining limits

Built as **linux/amd64** using Bun **1.3.14**, with its official baseline x64 runtime for the DS425+'s Intel J4125. The base image is pinned by digest. No GPU or hardware passthrough is required: the AirTV performs video encoding.

All **14 tests passed inside the final image**. With the same filesystem/capability restrictions as this stack, the container authenticated to your real AirTV, retrieved 74 complete channel entries, and streamed CBS 2.1 and NBC 5.1 simultaneously. FFprobe identified H.264 video and AAC audio in both MPEG-TS streams. Both tuners returned to idle after stopping playback. Container restart and graceful exit were also verified.

The package defaults to encoder profile **12** at **5000 kbps**. During the final simultaneous test, CBS was 1280Ã—540 and NBC was 1280Ã—720. FFmpeg decoded seven seconds from each capture without errors. Resolution can vary with this older device's encoder/session behavior. An earlier single-viewer CBS sample was 1920Ã—1080, but requesting the 1080p profile concurrently caused corruption in one stream; the supplied settings avoid that tested failure. Dual 1080p has not been established. Keep the supplied encoder settings for the verified two-viewer configuration.

Your AirTV firmware cuts its long channel-list JSON response off at 7 KiB. The bridge recovers **74 complete entries**, warns about truncation, and omits the incomplete tail. Channels beyond that tail are not presently available through this bridge. A source copy is included for future work.

This package has been tested on this PC in a real Linux container with your tuner. Installation and playback through Plex on the Synology are still for you to complete. No custom firmware was flashed. An offline AirTV reboot test has not been performed, so complete independence from the manufacturer's cloud over time is not established.

References: [Portainer image import](https://docs.portainer.io/user/docker/images/import), [Portainer Stack upload and env-file loading](https://docs.portainer.io/user/docker/stacks/add), [Synology CPU architectures](https://kb.synology.com/en-us/DSM/tutorial/What_kind_of_CPU_does_my_NAS_have), [Bun baseline Dockerfile](https://github.com/oven-sh/bun/blob/bun-v1.3.14/dockerhub/debian-slim/Dockerfile).
