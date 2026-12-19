#!/usr/bin/env bash
set -euo pipefail

export DOCKER_BUILDKIT=1
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
docker build -t thesis-base:cu128 "$SCRIPT_DIR"
