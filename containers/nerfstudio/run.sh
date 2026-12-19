#!/usr/bin/env bash
set -euo pipefail

DATA_DIR="${DATA_DIR:-$HOME/datasets}"
OUT_DIR="${OUT_DIR:-$HOME/outputs/nerfstudio}"
TORCH_CACHE_DIR="${TORCH_CACHE_DIR:-$HOME/.cache/torch}"

if [ ! -d "$DATA_DIR" ]; then
    echo "Warning: DATA_DIR '$DATA_DIR' did not exist, creating it on host." >&2
    mkdir -p "$DATA_DIR"
fi
mkdir -p "$OUT_DIR" "$TORCH_CACHE_DIR"

docker run --gpus all --rm -it \
    --shm-size=16g \
    -e TORCH_FORCE_NO_WEIGHTS_ONLY_LOAD=1 \
    -p 7007:7007 \
    -v "$DATA_DIR:/workspace/data" \
    -v "$OUT_DIR:/workspace/outputs" \
    -v "$TORCH_CACHE_DIR:/root/.cache/torch" \
    thesis-nerfstudio:cu128-sm120 "$@"
