#!/bin/bash
set -euo pipefail
buildroot=/tmp/airtv-docker-build-01a17408
export PATH="$buildroot/docker:$PATH"
export DOCKER_HOST="unix://$buildroot/docker.sock"
export DOCKER_BUILDKIT=0
cd /mnt/c/Users/ryan/Documents/Codex/2026-10-25/this-dvr-tuner-is-sitting-on/airtv-plex-bridge
docker build --platform linux/amd64 --network host -t airtv-plex-bridge:2026.10.25-ds425-amd64 .
docker image inspect airtv-plex-bridge:2026.10.25-ds425-amd64 --format 'Architecture={{.Architecture}} User={{.Config.User}} Size={{.Size}}'
docker run --rm --network none --entrypoint bun airtv-plex-bridge:2026.10.25-ds425-amd64 --version
