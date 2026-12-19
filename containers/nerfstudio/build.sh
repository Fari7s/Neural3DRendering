#!/usr/bin/env bash
set -euo pipefail

export DOCKER_BUILDKIT=1
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if ! docker image inspect thesis-base:cu128 >/dev/null 2>&1; then
    "$SCRIPT_DIR/../base/build.sh"
fi

docker build -t thesis-nerfstudio:cu128-sm120 "$SCRIPT_DIR"
