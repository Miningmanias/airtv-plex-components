# Original AirTV firmware work

The user's unit identifies as SBSDK product x000050, hardware 01.01.0000, firmware 03.05.164 (device reports date 09/08/2025). The published Sling SDK maps product 000050 to Rooster.

Matching official vendor update metadata and five component files have been acquired. Size/CRC checks match the manifest where available, and SHA256 provenance is recorded in vendor-rooster-3.5.164/acquisition.json. These checks do not replace signature verification or a backup of this particular device's flash/calibration data.

The application tar contains fw5.yaffs2.gz.smime. Its envelope is PKCS7 encryptedData with a Rooster-specific RSA recipient and RC2-CBC content encryption, parameter version 160 (40 effective bits). The precise CMS type reported by OpenSSL is envelopedData. Offline CUDA effective-key recovery succeeded. The decrypted nested PKCS7 SignedData passed OpenSSL signature verification against its embedded certificate; external CA trust was not verified. Gzip CRC verification succeeded. The 54,565,632-byte YAFFS filesystem was extracted into 256 objects / 156 regular files with no file-size mismatches. No device writes were involved.

Source/analysis tools:
- austin_local.py: authenticated local device information, channels, and session cleanup.
- download-vendor-images.py: download only manifest-listed Rooster component URLs; skip placeholder URLs.
- recover_rc2.py and cuda_runtime.py: bounded batches of offline effective-key search; no other GPU processes stopped.
- extract_firmware_fs.py: prepared YAFFS extraction wrapper. Regular files/directories only; preserve symbolic links and device nodes as metadata. Validated on the recovered firmware; adapts the vendor eight-byte OOB tag prefix.

The local HTTP API supplies all 98 channel entries, but tested HLS setup has not yielded a usable playlist. HTTP success alone did not prove channel selection or playback success.

No patched image has been produced or flashed. Actual signing enforcement, accepted update packaging, boot checks, recovery behavior, and partition contents remain unverified. The user has serial/flash hardware but needs setup time; offline analysis is proceeding first.
