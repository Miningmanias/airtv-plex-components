#!/bin/bash
set -euo pipefail
buildroot=/tmp/airtv-docker-build-01a17408
if [ -e "$buildroot" ]; then
  echo 'Build directory already exists; inspect it before reuse.'
  exit 1
fi
mkdir -m 700 "$buildroot"
curl -fL --retry 2 https://download.docker.com/linux/static/stable/x86_64/docker-27.5.1.tgz -o "$buildroot/docker.tgz"
tar -xzf "$buildroot/docker.tgz" -C "$buildroot"
export PATH="$buildroot/docker:$PATH"
nohup dockerd --host="unix://$buildroot/docker.sock" --data-root="$buildroot/data" --exec-root="$buildroot/exec" --pidfile="$buildroot/dockerd.pid" --bridge=none --iptables=false --ip6tables=false --ip-masq=false >"$buildroot/dockerd.log" 2>&1 </dev/null &
echo $! > "$buildroot/launcher.pid"
for n in $(seq 1 20); do
  if docker -H "unix://$buildroot/docker.sock" version --format '{{.Server.Version}}' 2>/dev/null; then exit 0; fi
  sleep 1
done
tail -30 "$buildroot/dockerd.log"
exit 1
