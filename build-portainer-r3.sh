#!/bin/bash
set -euo pipefail
buildroot=/tmp/airtv-docker-build-01a17408
export PATH="$buildroot/docker:$PATH"
export DOCKER_HOST="unix://$buildroot/docker.sock"
export DOCKER_BUILDKIT=0
if docker info >/dev/null 2>&1; then echo 'Existing isolated daemon available'; else
  if pgrep -f '^dockerd .*--data-root=/tmp/airtv-docker-build-01a17408/data' >/dev/null; then echo 'Daemon exists but unavailable'; exit 1; fi
  nohup dockerd --host="$DOCKER_HOST" --data-root="$buildroot/data" --exec-root="$buildroot/exec" --pidfile="$buildroot/dockerd.pid" --bridge=none --iptables=false --ip6tables=false --ip-masq=false >"$buildroot/dockerd-r3.log" 2>&1 </dev/null &
  for n in $(seq 1 20); do if docker info >/dev/null 2>&1; then break; fi; sleep 1; done
fi
cd /mnt/c/Users/ryan/Documents/Codex/2026-10-25/this-dvr-tuner-is-sitting-on/airtv-plex-bridge
docker build --platform linux/amd64 --network host -t airtv-plex-bridge:2026.10.25-r3-ds425-amd64 .
docker image inspect airtv-plex-bridge:2026.10.25-r3-ds425-amd64 --format 'ID={{.Id}} Architecture={{.Architecture}} User={{.Config.User}}'

