# AirTV / Plex project

Bridges an AirTV 2 tuner to Plex and OBS. Start with [SETUP-STATUS.md](SETUP-STATUS.md).

| Folder | What it is |
| --- | --- |
| `airtv-plex-bridge/` | Main bridge. Local changes on top of [ChronoStriker1/airtv-plex-bridge](https://github.com/ChronoStriker1/airtv-plex-bridge) at c424528 |
| `airtv-obs-windows/` | Windows command-line source for OBS |
| `airtv-plex-components/` | Standalone components and tests |
| `deployment/` | Synology deployment source |
| `firmware-research/` | Notes, scripts and Ghidra exports |
| `release/` | Install guides and checksums (built packages are not stored here) |

## Not in this repo

- **Secrets:** device credentials, private env and config files, `.local/` captures, known-hosts and certificate files. You need your own to run or deploy.
- **Built or installed files:** `node_modules`, the Python environment, executables, ZIPs and images.
- **Vendor firmware and Ghidra projects:** see `firmware-research/download-vendor-images.py` and `vendor-rooster-3.5.164/acquisition.json`.
- **Unchanged public projects**, at the versions used:
  - [GerryDazoo/Slinger](https://github.com/GerryDazoo/Slinger) 574245d
  - [morluto/rea](https://github.com/morluto/rea) a174892
  - [devttys0/yaffshiv](https://github.com/devttys0/yaffshiv) f6f0ef7
  - [niooss-ledger/ghidra](https://github.com/niooss-ledger/ghidra) d3fbf10