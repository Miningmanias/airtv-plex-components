#!/bin/bash
set -euo pipefail
buildroot=/tmp/airtv-docker-build-01a17408
export PATH="$buildroot/docker:$PATH"
export DOCKER_HOST="unix://$buildroot/docker.sock"
root=/mnt/c/Users/ryan/Documents/Codex/2026-10-25/this-dvr-tuner-is-sitting-on
docker load -i "$root/release/airtv-portainer-r3-ds425/airtv-plex-bridge-ds425-amd64.tar.gz"
if [ -n "$(docker ps -q)" ]; then echo 'An isolated build container is still running; inspect before shutdown.'; exit 1; fi
pid=$(cat "$buildroot/dockerd.pid")
cmd=$(tr '\0' ' ' < "/proc/$pid/cmdline")
case "$cmd" in
  *dockerd*--data-root=/tmp/airtv-docker-build-01a17408/data*) kill -TERM "$pid" ;;
  *) echo 'Build daemon identity mismatch; not stopping it.'; exit 1 ;;
esac
for n in $(seq 1 20); do
  if ! kill -0 "$pid" 2>/dev/null; then echo 'Isolated build daemon stopped.'; exit 0; fi
  sleep 1
done
echo 'Build daemon shutdown has not completed.'
exit 1


