#!/bin/bash
set -euo pipefail
buildroot=/tmp/airtv-docker-build-01a17408
export PATH="$buildroot/docker:$PATH"
export DOCKER_HOST="unix://$buildroot/docker.sock"
root=/mnt/c/Users/ryan/Documents/Codex/2026-10-25/this-dvr-tuner-is-sitting-on
image=airtv-plex-bridge:2026.10.25-r3-ds425-amd64
name=airtv-verify-r3-01a17408
docker run --rm --network none --read-only --cap-drop ALL --security-opt no-new-privileges --mount "type=bind,source=$root/airtv-plex-bridge/test,target=/app/test,readonly" --entrypoint bun "$image" test
if docker container inspect "$name" >/dev/null 2>&1; then echo 'Test container name already exists; refusing to replace it.'; exit 1; fi
cleanup() { docker logs "$name" > "$root/airtv-plex-bridge/.local/container-r3-validation.log" 2>&1 || true; docker stop --time 30 "$name" >/dev/null 2>&1 || true; docker rm "$name" >/dev/null 2>&1 || true; }
trap cleanup EXIT
docker run -d --name "$name" --network host --read-only --cap-drop ALL --security-opt no-new-privileges --tmpfs /tmp:rw,noexec,nosuid,size=32m --env-file "$root/airtv-plex-bridge/.local/container-test.env" -e AIRTV_ENCODER_RESOLUTION=16 -e AIRTV_ENCODER_BITRATE_KBPS=8000 "$image" serve 192.168.10.58 http://127.0.0.1:8098
for n in $(seq 1 20); do
  if curl -fsS http://127.0.0.1:8098/healthz > "$root/airtv-plex-bridge/.local/container-health.json" 2>/dev/null; then break; fi
  sleep 1
done
cat "$root/airtv-plex-bridge/.local/container-health.json"
curl -fsS http://127.0.0.1:8098/lineup.json > "$root/airtv-plex-bridge/.local/container-lineup.json"
docker exec "$name" bun src/healthcheck.ts
capture() {
  local channel="$1" file="$2" status=0
  curl -fsS --max-time 25 "http://127.0.0.1:8098/auto/v$channel" -o "$file" 2>"$file.curl.log" || status=$?
  if [ "$status" -ne 0 ] && [ "$status" -ne 28 ]; then echo "Channel $channel HTTP test failed: $status"; return 1; fi
  if [ ! -s "$file" ]; then echo "Channel $channel delivered no bytes"; return 1; fi
  echo "Channel $channel delivered $(stat -c %s "$file") bytes"
}
capture 2.1 "$root/airtv-plex-bridge/.local/container-r3-cbs.ts"
sleep 2
capture 5.1 "$root/airtv-plex-bridge/.local/container-r3-nbc.ts"


sleep 3
curl -fsS http://127.0.0.1:8098/healthz > "$root/airtv-plex-bridge/.local/container-health-after-streams.json"
cat "$root/airtv-plex-bridge/.local/container-health-after-streams.json"
docker restart --time 30 "$name" >/dev/null
for n in $(seq 1 20); do
  if docker exec "$name" bun src/healthcheck.ts; then break; fi
  sleep 1
done
docker logs "$name" > "$root/airtv-plex-bridge/.local/container-r3-validation.log" 2>&1
docker inspect "$name" --format '{{json .State}}' > "$root/airtv-plex-bridge/.local/container-r3-state.json"
docker stop --time 30 "$name" >/dev/null
docker inspect "$name" --format '{{.State.ExitCode}}' > "$root/airtv-plex-bridge/.local/container-r3-exit-code.txt"
echo 'Container streams, cleanup, restart, and health checks completed.'




