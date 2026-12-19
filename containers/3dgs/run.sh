#!/usr/bin/env bash
set -euo pipefail

DATA_DIR="${DATA_DIR:-$HOME/datasets}"
OUT_DIR="${OUT_DIR:-$HOME/outputs/3dgs}"
TORCH_CACHE_DIR="${TORCH_CACHE_DIR:-$HOME/.cache/torch}"

if [ ! -d "$DATA_DIR" ]; then
    echo "Warning: DATA_DIR '$DATA_DIR' did not exist, creating it on host." >&2
    mkdir -p "$DATA_DIR"
fi
mkdir -p "$OUT_DIR" "$TORCH_CACHE_DIR"

docker run --gpus all --rm -it \
    --shm-size=16g \
    -v "$DATA_DIR:/data" \
    -v "$OUT_DIR:/outputs" \
    -v "$TORCH_CACHE_DIR:/root/.cache/torch" \
    thesis-3dgs:cu128-sm120 "$@"
