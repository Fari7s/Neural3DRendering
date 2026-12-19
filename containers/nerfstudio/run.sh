#!/usr/bin/env bash
set -euo pipefail

DATA_DIR="${DATA_DIR:-$HOME/datasets}"
OUT_DIR="${OUT_DIR:-$HOME/outputs/nerfstudio}"

if [ ! -d "$DATA_DIR" ]; then
    echo "Warning: DATA_DIR '$DATA_DIR' did not exist, creating it on host." >&2
    mkdir -p "$DATA_DIR"
fi
mkdir -p "$OUT_DIR"

docker run --gpus all --rm -it \
    --shm-size=16g \
    -p 7007:7007 \
    -v "$DATA_DIR:/workspace/data:ro" \
    -v "$OUT_DIR:/workspace/outputs" \
    thesis-nerfstudio:cu128-sm120 "$@"
