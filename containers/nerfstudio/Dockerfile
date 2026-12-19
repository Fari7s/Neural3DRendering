FROM thesis-base:cu128

RUN --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt,sharing=locked \
    apt-get update && apt-get install -y --no-install-recommends \
    ffmpeg \
    colmap

RUN --mount=type=cache,target=/root/.cache/pip \
    python -m pip install --no-build-isolation \
    "git+https://github.com/NVlabs/tiny-cuda-nn/#subdirectory=bindings/torch"

RUN --mount=type=cache,target=/root/.cache/pip \
    python -m pip install nerfstudio

EXPOSE 7007
WORKDIR /workspace

CMD ["/bin/bash"]
