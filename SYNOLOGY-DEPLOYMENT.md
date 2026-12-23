# Prepared Synology deployment

Not installed. Awaiting a DSM session for NAS 192.168.10.241.

The original AirTV at 192.168.10.58 accepts the device credential saved privately in airtv-plex-bridge/.local/credentials.json. Direct playback of CBS 2.1 was verified as 1920x1080 H.264 plus AAC. The device returns 74 complete channel entries and a truncated final entry; the parser warns and omits the missing tail.

The Container Manager project uses airtv-plex-bridge/compose.synology.yaml and Dockerfile. Its source must include the local parser and NAS access-list patches. It binds HTTP 8098 on the NAS and accepts only NAS/loopback peers. Discovery UDP 65001 also checks its peer. No internet port forwarding is required. The credential file is a read-only mount; captures and decoded session evidence must not be uploaded with the application.

Before installation, inspect NAS architecture, Container Manager availability, existing container names, and ports 8098/65001. Preserve existing containers and Plex configuration. If available, deploy an isolated project under an explicitly chosen NAS application directory. Validate health, retrieve lineup, test media through the bridge, then register 192.168.10.241:8098 in Plex. Select the user's actual broadcast-guide ZIP code and review mappings before completing DVR setup.

The temporary Windows bridge uses scripts/serve-local.ts, listens at 192.168.10.133:8098, and enforces a NAS-only allowlist. Its local health path is accessible from the PC; lineup/media are not. Existing Windows public-profile Bun block rules prevent the NAS reaching it. Automatic review rejected background launch and elevated firewall-helper commands even after explicit user approval. A supervised foreground launch of the restricted server succeeded; no bridge firewall rules were created. Stop it gracefully by creating airtv-plex-bridge/.local/bridge-run/stop.flag. It is not installed as an auto-start service.

Do not claim offline reboot or complete cloud independence: no AirTV internet block/restart test or custom firmware has been performed.
