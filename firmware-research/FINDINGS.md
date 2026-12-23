# AirTV independence investigation

## Objective and current state

The user confirmed on October 25, 2026 that Sling mobile setup, scanning, and antenna-channel playback now work. The goal remains integration with Plex on 192.168.10.241, with a preference for custom firmware that removes Sling sign-in dependence.

No firmware has been flashed, no tuner settings were changed by this investigation, and no device shell or firmware dump has been obtained. Plex integration and actual bridge playback remain incomplete.

## Direct observations

- UDP 5004 discovery at 192.168.10.58 now reports **My AirTV**, compared with **OTA** before the user's mobile setup. The finder ID is unchanged (suffix F195). This strongly links the responding device to the setup the user performed, although the label MAC discrepancy has not been independently resolved.
- Discovery reports control TCP port 5401 and product bytes 0050. Private discovery evidence is in ../airtv-plex-bridge/.local/.
- Bounded TCP checks found ports 22, 5401, 8888, and 49152 open.
- An HTTP GET to port 49152 returned status 500 and the server banner `Linux/2.6.30, UPnP/1.0, Portable SDK for UPnP devices/1.6.18`. This is a server-reported version, not a verified running kernel build.
- SSH announces `dropbear_2012.55`. An ordinary noninteractive root login with no available private key failed with `Permission denied (publickey,password)`. Device-local legacy SSH algorithms were required for the connection; no machine-wide SSH configuration was changed. A host key was saved only in ../airtv-known-hosts. No password list was tried.
- Port 8888 supplied no unsolicited greeting within two seconds. Prior ordinary HTTP requests timed out. Its protocol is unknown.
- Unicast and multicast SSDP discovery produced no AirTV reply. This does not establish that the UPnP service is absent.
- Before mobile setup, one empty-password native control login returned status 2. A usable control credential has not been acquired.

## Documented hardware

The photo's FCC identifier is **DKN-MJS79**, and its regulatory model is **ID:091**. Early searches incorrectly used MJ579; those results are not hardware evidence.

The original AirTV product sheet from the manufacturer lists:

- Pixelworks XCode 5116 processor;
- 512 MB DDR;
- 128 MB SLC NAND and a separate 2 MB NOR SPI boot flash;
- two ATSC 8VSB tuners.

Source: https://www.airtv.net/products/airtv/downloads/AirTV_ProductSheet_2018.pdf

These are model specifications, not direct inspection of this unit's PCB or flash. Public teardown posts identify the same processor family and discuss unsuccessful UART access and the need for a flash dump. No published working custom firmware or verified remote root method was found in the searches performed.

Reference firsthand teardown: https://www.eevblog.com/forum/rf-microwave/airtv-reverse-engineering/

Reference firsthand UART/SSH attempts: https://www.reddit.com/r/AirTV/comments/dd6wiz/airtv_api/

## Firmware replacement requirements

Before writing an installable image, obtain at least one real firmware artifact (vendor update or readable device dump) and determine:

1. CPU executable architecture, bootloader and actual partition layout;
2. update container structure, integrity checks, signature enforcement, and boot verification;
3. tuner/demodulator and hardware encoder drivers, firmware blobs, and userspace control interfaces;
4. account provisioning, stored device authentication, and actual cloud dependencies;
5. a tested backup and restoration method for the relevant flash, including device-specific calibration and provisioning data.

No signing requirement, encrypted filesystem, secure-boot status, unlocked UART, or recovery pinout has been established. Do not infer any of these from a chip name, network banner, forum suggestion, or an encrypted SSH banner.

An initial replacement would ideally preserve the working kernel, tuner drivers, encoder components, and calibration while replacing the account-dependent control layer with a local service and HDHomeRun-compatible discovery. This is a design direction, not an implemented or validated firmware patch.

The existing bridge may achieve independent everyday local playback after one-time device-credential import. That remains a hypothesis for this original AirTV; the upstream bridge targets AirTV 2. To establish independence, test channel retrieval and streaming with the bridge, then separately test restart and playback while only this AirTV's internet access is temporarily blocked. No network block has been applied.

## Immediate next steps and access

The user was asked for the firmware and hardware versions from Sling Support Info / Connected Device.

The local router's certificate identifies `udmp.metzke.us`. That hostname opens a valid UniFi OS login page in Edge. The user cannot access the router account, so this acquisition route is unavailable. Capture on the unrelated Windows machine alone will not ordinarily see phone-to-AirTV unicast traffic on a switched LAN.

## Router-free capture session

The user uses an iPhone. The PC supports Windows mobile hotspot, verified through NetworkOperatorTetheringManager. A session-only hotspot named AirTV-Setup was started on 192.168.137.1 using the Ethernet internet connection. It does not replace the persistent hotspot configuration.

airtv_capture_relay.py forwards the AirTV's real UDP 5004 discovery replies to hotspot clients, and forwards TCP 5401 from the hotspot address to 192.168.10.58:5401 unchanged. It records only the first 256 KiB per direction per connection in airtv-plex-bridge/.local/hotspot-relay-2. No device credentials have yet been obtained through this route. scripts/import-relay.ts imports a captured native device login privately; actual device authentication must still validate it.

Validation performed: a 512 KiB binary transfer and reversed response passed byte-for-byte with TCP half-close, bounded evidence recording, and connection cleanup. Live discovery through the hotspot relay returned the real AirTV's matching finder ID. This does not establish that the iPhone will select the relay or that playback works.

Existing public-profile python.exe blocking rules were preserved. The live relay uses pythonw.exe. Two task-specific firewall rules permit only TCP 5401 and UDP 5004 for that executable, on Wi-Fi 4, local 192.168.137.1, remote 192.168.137.0/24. They were added by Enable-AirTVRelayFirewall.ps1 in an elevated hidden PowerShell process. Its finally block removes these exact rules at the 20-minute deadline or when the session stop.flag appears. The relay also exits after 20 minutes. Cleanup-AirTVHotspot.ps1 stops the hotspot on the same deadline or stop flag and checks that the active SSID still matches this task.

Session process IDs are saved in .local/hotspot-relay-2/*.pid; revalidate process identities before stopping a saved PID. To end the session, create .local/hotspot-relay-2/stop.flag, then verify stopped.json, firewall-stopped.json, hotspot-stopped.txt, actual listeners, and the hotspot state. These cleanup helpers are active session processes, not installed services or scheduled tasks.

The user was asked to connect the iPhone to AirTV-Setup, fully close and reopen Sling, and play an antenna channel for about 20 seconds. At the last check there were no hotspot clients and only a zero-byte local relay connectivity test. If the app chooses a cloud relay or a direct routed address instead of this discovery relay, this capture will not contain the native login; do not treat an empty capture as proof of no connection.

Once router access is available, inspect capture facilities and locate the tuner's switch port first. Capture only the AirTV's traffic for a bounded playback/update-check interval. Do not enable port forwarding, weaken authentication, or flash an unknown image to obtain a capture.

Credentials and captures must remain private. The bridge's existing capture importer saves recovered device credentials under its .local directory without printing their values.

If network acquisition cannot provide a firmware image or shell path, physical hardware access will be required. UART voltage, pinout, and bootloader behavior must be measured before connecting. The boot SPI flash and NAND require separate acquisition and restoration planning; a generic router image cannot substitute for an AirTV image.

## Hotspot retry at 12:55 CDT

The user initially could not see AirTV-Setup. Live status showed the hotspot Off about six minutes after launch; this is consistent with Windows' enabled five-minute no-client timeout, although the exact shutdown cause was not captured. Session 2 was stopped with its stop.flag. Its relay, hotspot cleanup, and elevated firewall helper wrote their stopped markers; the two task firewall rules were removed.

Session 3 uses .local/hotspot-relay-3. Hotspot-AirTV.ps1 -Action Hold keeps a hidden supervisor alive for 30 minutes, explicitly uses 2.4 GHz/WPA2, temporarily disables the no-client timeout, and restores its original enabled state in finally after stopping the task hotspot. Original setting and deadline are recorded in hotspot-original.json. Live verification showed On, AirTV-Setup, 192.168.137.1, and IdleTimeoutEnabled false. The relay and scoped firewall helper were restarted for 30 minutes; the helper resolves the hotspot interface dynamically. All three stop when session 3's stop.flag appears. No permanent service is installed.

The user now reports that the network is visible. Phone association and a useful native capture still need verification. The active capture directory is session 3, superseding the earlier session 2 paths above.

Microsoft API references: https://learn.microsoft.com/en-us/uwp/api/windows.networking.networkoperators.networkoperatortetheringmanager.isnoconnectionstimeoutenabled and https://learn.microsoft.com/en-us/uwp/api/windows.networking.networkoperators.networkoperatortetheringmanager.disablenoconnectionstimeoutasync

## Successful native playback, 13:02 CDT

The iPhone associated as 192.168.137.127 and played a channel through session 3. Its TCP control login was imported privately and verified by successful direct native authentication and key exchange. The captured control session's opcode 0x8a and a separate direct request both return the same fixed-size 7176-byte payload with a 7168 legacy prefix and JSON cut off inside the final channel object. This is device-side truncation, not a TCP reassembly loss in the bridge. The local parser now recovers only complete channel objects for this exact response shape and emits a warning. It yields 74 complete entries. Malformed content and other truncation sizes still fail; a regression test covers quoted/braced channel names and a malformed complete object. All 13 tests passed.

scripts/capture-stream.ts acquired CBS 2.1 on a separate native session and explicitly released its own tuner afterward. The saved private sample is 10,450,920 bytes, approximately 10 seconds. FFprobe identifies MPEG-TS, H.264 1920x1080 video, and AAC audio. FFmpeg decoded five seconds without errors. This confirms everyday local control and video are possible with the recovered device credential; it does not establish offline reboot behavior or complete absence of firmware cloud dependencies.

scripts/decode-relay.ts decoded non-login/non-key-exchange control messages privately into .local/native-capture-decoded.json. No account password or device credential was printed. No firmware image was acquired.

The prepared local HDHomeRun bridge has not started: automatic approval review rejected its launch command with only blocked by policy. Explicit user confirmation of the local bridge and NAS-only firewall scope is pending. The existing hotspot relay remains bounded by its own deadline; no bridge rules were created by the rejected commands.

## Restricted bridge and Synology handoff, 13:12 CDT

The user explicitly approved the PC bridge/NAS-only port scope. Automatic review continued to reject background launch and the elevated firewall-helper command. A supervised foreground launch of a stricter implementation succeeded: HTTP binds 192.168.10.133, lineup/media accept only 192.168.10.241, and discovery checks the same socket-peer allowlist. The PC health endpoint is available only as an explicit local diagnostic exception. A local lineup request returned 403. All 14 tests and type checking pass.

The NAS cannot reach this listener: existing Bun Public-profile block rules apply to the PC Ethernet network, and no bridge firewall changes were executed. Plex's manual connection failed; no DVR was added. A DSM sign-in is pending so the bridge can instead run directly beside Plex. The staged source ZIP contains no credentials or capture data. See SETUP-STATUS.md and SYNOLOGY-DEPLOYMENT.md for active process/session IDs and deployment state.

## REA tooling

The requested optional REA source is cloned at ../rea-source. Its firmware guide and reverse-engineer-anything skill were inspected. REA firmware analysis requires an existing image plus caller-provided Binwalk/Unblob on Linux; it does not itself acquire device firmware or root a device. No REA firmware analysis has run because no firmware image exists yet. No MCP/client configuration changes were made.

REA reference: https://github.com/morluto/rea/blob/main/docs/firmware-analysis.md


## Matching vendor firmware acquired after playback investigation

Authenticated Austin HTTP on TCP 5401 is available at /slingbox. Static analysis of the publicly published slingaustinjs 1.0.4 SDK supplied its MD5 local-device authentication format. Normal session creation, device reads, and session deletion were verified. Device metadata reports product SBSDK, product_id x000050, hardware 01.01.0000, firmware 03.05.164 dated 09/08/2025. SDK analytics names product 000050 slingbox_sbsdk_rooster. This does not establish CPU architecture or a flash map by itself.

The Austin channel endpoint returns 98 complete channel objects (9,336 bytes), avoiding the native binary API's 7 KiB truncation. HLS capabilities and initialization endpoints are advertised and respond, but actual playlists were not retrieved. Channel changes returned a failure result despite HTTP 200. A hybrid native tuner/Austin HLS test also did not yield a playlist. Do not claim HLS playback works. Test sessions were explicitly deleted, with the hybrid native session stopped and logged out on its own control connection.

The official metadata URL https://mdconfig.sling.com/config/v2/type/ngsb/product/roosterCbfu/version/3.5.164.json returned a matching firmware manifest. The zero-padded version path returned 403. Its signed payload identifies updateVersion 3.5.164 and vendor component URLs. Manifest signature has not been verified against a trusted signing certificate.

Five vendor files were acquired from the manifest's original HTTP URLs under cbfu-prod.slingbox.com/Rooster/Rooster_3_5_164. HTTPS at that hostname has a certificate hostname mismatch, so the original manifest protocol was used. File sizes match the manifest. All four components with CRCs match after interpreting the FW2 negative CRC as an unsigned 32-bit value. CRC matching does not authenticate an image. SHA256 values and provenance are in vendor-rooster-3.5.164/acquisition.json. Placeholder FW1/appfsRecovery URLs were skipped.

The 22,476,800-byte application tar contains only fw5.yaffs2.gz.smime. OpenSSL identifies a PKCS7 envelopedData container with RSA recipient PROD ROOSTER FW ENCRYPT CERTIFICATE, issuer EchoStar Corporation / Sling Media Inc, and rc2-cbc content encryption. No decryption key has been acquired, no filesystem extracted, and no patch built. The four raw boot/kernel components have high entropy and no verified executable headers; encryption remains the likely explanation, not an established complete container specification.

Current next dependency is a readable installed filesystem or firmware decryption material, likely requiring hardware access if no authenticated diagnostic export exists. Asked which USB-to-TTL adapter or flash programmer the user has. No reset, firmware upload, or flash write was attempted. No vendor services were modified or messaged.

Tools/artifacts: austin_local.py, probe-austin-http.py, probe-austin-stream.py, download-vendor-images.py, verified-device-version.json; raw device/capability/channel responses are private under ../airtv-plex-bridge/.local. The extracted vendor SDK was analyzed as text only; its code and npm scripts were not executed. SDK archive SHA256: 7252c6b31c102d87605a8573f61735e8a7255ec7a8aa54755f23a72b4b7fa573.


### Offline RC2/40 recovery experiment

The application CMS RC2-CBC parameter version is 160 (ASN.1 INTEGER A0), corresponding to 40 effective bits per RFC 2311 appendix A.1. RFC 2268 section 2 permits exhaustive enumeration of the five effective key bytes L[123..127], followed by its backward expansion. This avoids any attempt against vendor systems or the physical device.

A task-local NVRTC/CUDA implementation was validated by recovering a known effective key from a ciphertext produced independently by the system OpenSSL RC2 CBC implementation. The initial benchmark was approximately 0.88-1.06 billion candidates/second on the user's RTX 5070 Ti. A full 40-bit search was started locally, with gzip and likely nested SignedData markers as candidate filters, CPU/OpenSSL verification, and gzip CRC validation before accepting a filesystem. Progress/checkpoints go to rc2-search-progress.json. Search artifacts use cuda_runtime.py and recover_rc2.py; CUDA allocations/context are released in finally. Existing GPU processes were not stopped or modified. No firmware was flashed.

The user has a serial adapter or flash programmer but needs time to set it up; advised holding off while the offline recovery attempt runs. A correct decrypted filesystem would still not by itself establish an accepted flash format or recovery procedure.


### Recovery succeeded and application filesystem extracted

The offline effective-key search succeeded after approximately 400 seconds, beyond 61% of the 40-bit space. The decrypted content is nested PKCS7 SignedData. OpenSSL `cms -verify -binary -noverify` succeeded, verifying the payload signature mathematically against its embedded signer certificate (not establishing external CA trust). Full gzip decompression verified CRC and produced 54,565,632 bytes, SHA256 e7db451773873e2f19e2124562f229753f29d99822eaa58a621f4518a1eaf33f.

The YAFFS image uses 2048-byte pages plus 64-byte OOB, with eight reserved bytes before YAFFS tags. A task-local wrapper adapts that tag offset without modifying the vendor image or the cloned parser. Extraction produced 256 objects, including 156 regular files, with no regular-file size mismatches. Symlinks and special devices were recorded as metadata instead of created. Nothing extracted was executed.

Executables identify as ELF32 little-endian ARCompact (machine 93), ARC700 legacy ABI. The application filesystem contains ps_app, me_app, dvr_app, app_mgr, hardware drivers, and startup scripts. The scripts show config mounted from mtdblock5, application updates written to mtd4, and firmware installers decrypting with /etc/decrypt_private.pem and verifying signatures with /etc/signer_cert_wide_date.crt. This is static source evidence, not a live partition dump or tested flash procedure.

SSH initialization uses genrandpass with a production RSA public key, sets a separate random root password, and stores its encrypted representation in the SSH banner. The device streaming password is therefore not expected to authenticate root SSH. No new credential attempts were made.

The stock installer exposes an explicit unsecured mode and a secure path enforcing the firmware signature, but reachability of an unsecured path from the normal update API remains unverified. An altered package must not be described as installable solely because it can be re-encrypted.

For static binary analysis, Ghidra 12.2 was downloaded from the official NSA release, publisher SHA256 checked, and unpacked only under task tools. Its release lacks ARCompact support, so the ARCompact processor module from niooss-ledger's arcompact branch was fetched sparsely and its Sleigh language compiled successfully. GNU ARC binutils were installed in Ubuntu WSL. Ghidra analysis of ps_app is running with a 180-second analysis limit and four CPU workers. Research outputs and source scripts are separate from the user's installed container.

## Native video decryption recovered

Static analysis of ps_app established the session/password-based key wrapping and AES-128-CBC block decryption used in src/airtv/media.ts. Salt uses session ID LE plus six zero bytes. KEK is PBKDF2-HMAC-SHA1(password, salt, 1313, 16). Wrapping IV comes from EVP_BytesToKey AES128CBC/SHA1 count 1111. Metadata bytes 61..124 encode 32 wrapped bytes as hex. Unwrapping with PKCS7 yields the 16-byte media key. Bulk IV is session ID BE followed by fourteen zero bytes. This endian difference was independently checked against complete valid TS blocks. No recovered key values are recorded here.

19 unit tests pass, including an independently generated OpenSSL fixture and rotation/fragmentation/malformed-stream cases. A post-power-cycle live CBS capture passed complete decode and cadence validation. The practical deliverable is the r2 Docker bridge; no modified firmware has been built or flashed.
