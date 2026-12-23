#!/bin/bash
set -euo pipefail
buildroot=/tmp/airtv-docker-build-01a17408
export PATH="$buildroot/docker:$PATH"
export DOCKER_HOST="unix://$buildroot/docker.sock"
root=/mnt/c/Users/ryan/Documents/Codex/2026-10-25/this-dvr-tuner-is-sitting-on
release="$root/release/airtv-portainer-r3-ds425"
docker save airtv-plex-bridge:2026.10.25-r3-ds425-amd64 | gzip -n > "$release/airtv-plex-bridge-ds425-amd64.tar.gz"
docker image inspect airtv-plex-bridge:2026.10.25-r3-ds425-amd64 --format '{{json .}}' > "$root/airtv-plex-bridge/.local/release-r3-image-inspect.json"
echo "Saved image archive: $(stat -c %s "$release/airtv-plex-bridge-ds425-amd64.tar.gz") bytes"


