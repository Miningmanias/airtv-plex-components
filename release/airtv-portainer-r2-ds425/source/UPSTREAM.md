Based on https://github.com/ChronoStriker1/airtv-plex-bridge
Upstream commit: c424528a3436abfd5daba0cf8acc1a2d4f7ae7b8
Local changes: original-AirTV truncated-lineup support, HTTP/UDP peer access lists, configurable encoder settings, environment username, container health check, and DS425+ Portainer packaging.
Rebuild: docker build --platform linux/amd64 -t airtv-plex-bridge:2026.10.25-ds425-amd64 .
Tests: bun install --frozen-lockfile; bun test; bun run typecheck
