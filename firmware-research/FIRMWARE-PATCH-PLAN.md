# Firmware patch acceptance criteria

Target only original AirTV / Rooster product x000050, hardware 01.01.0000. Current stock update version is 3.5.164. Other Slingbox/AirTV Player images are not compatible evidence.

The requested result is reliable local antenna streaming to Plex without recurring Sling account sign-in. The preferred minimal change will preserve the vendor kernel, demodulator/encoder support, calibration, and network setup, and replace or adjust only the relevant startup/authentication/stream service. The exact patch cannot be selected until the application filesystem is readable.

Before a candidate image is described as installable:

1. Decrypt and extract the matching vendor application image; confirm payload integrity and executable architecture.
2. Identify the native stream encryption implementation, its key negotiation, and whether a clear stream setting exists. A corrected bridge is an acceptable way to satisfy the user's "firmware or something" request if it avoids a flash entirely.
3. Identify firmware updater checks, signatures, packaging, partition mappings, boot-time verification, and recovery behavior. Preserve device-specific data.
4. Obtain a backup/recovery path for this physical unit before a flash write. The public update files are not a complete device backup.
5. Build a separately named candidate and inspect its actual differences. No placeholder image, renamed archive, or unrelated board firmware qualifies.
6. Validate stream block consumption, TS continuity, long audio/video cadence, and real Plex/iPhone playback. Verify offline restart separately before claiming complete cloud independence.

No firmware writes or factory reset have occurred. Vendor manifest signatures have not yet been verified. The active offline recovery search does not contact or change the AirTV.
