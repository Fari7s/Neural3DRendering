FROM thesis-base:cu128

RUN --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt,sharing=locked \
    apt-get update && apt-get install -y --no-install-recommends \
    libopencv-dev

RUN git clone --recursive https://github.com/graphdeco-inria/gaussian-splatting.git /workspace/gaussian-splatting

WORKDIR /workspace/gaussian-splatting

# CUDA 12.8 does not expose FLT_MAX implicitly in simple_knn.cu
RUN sed -i '1i #include <cfloat>' submodules/simple-knn/simple_knn.cu

RUN --mount=type=cache,target=/root/.cache/pip \
    python -m pip install \
    plyfile \
    tqdm \
    opencv-python-headless \
    joblib \
    lpips \
    scipy

RUN --mount=type=cache,target=/root/.cache/pip \
    python -m pip install --no-build-isolation submodules/diff-gaussian-rasterization \
    && python -m pip install --no-build-isolation submodules/simple-knn \
    && if [ -d submodules/fused-ssim ]; then python -m pip install --no-build-isolation submodules/fused-ssim; fi

CMD ["/bin/bash"]
