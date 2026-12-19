FROM nvidia/cuda:12.8.0-devel-ubuntu22.04

ENV DEBIAN_FRONTEND=noninteractive \
    PYTHONUNBUFFERED=1 \
    TORCH_CUDA_ARCH_LIST="12.0" \
    TCNN_CUDA_ARCHITECTURES="120" \
    FORCE_CUDA="1" \
    MAX_JOBS="8"

# Keep apt .deb downloads across BuildKit cache mounts
RUN rm -f /etc/apt/apt.conf.d/docker-clean \
    && echo 'Binary::apt::APT::Keep-Downloaded-Packages "true";' > /etc/apt/apt.conf.d/keep-cache

RUN --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt,sharing=locked \
    apt-get update && apt-get install -y --no-install-recommends \
    python3 \
    python3-pip \
    python3-dev \
    git \
    build-essential \
    cmake \
    ninja-build \
    curl \
    ca-certificates \
    libgl1 \
    libglib2.0-0 \
    && ln -sf /usr/bin/python3 /usr/bin/python

RUN --mount=type=cache,target=/root/.cache/pip \
    python -m pip install --upgrade pip "setuptools<80" wheel ninja

RUN --mount=type=cache,target=/root/.cache/pip \
    python -m pip install \
    torch \
    torchvision \
    --index-url https://download.pytorch.org/whl/cu128
