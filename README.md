# Neural 3D Rendering of Novel Scene Views

> **Undergraduate Thesis (ВКР):** *Нейросетевой 3D-рендеринг альтернативного ракурса сцены*  
> **Advisor:** Anton V. Shokurov (Антон Вячеславович Шокуров)

## Overview
This repository contains the research overview, reproducible containerized baselines, and custom C++/CUDA rendering module for novel view synthesis (NVS).

## Repository Structure
```text
thesis-neural-3d-rendering/
├── docs/           # Architecture overview, comparison, and benchmark notes
├── containers/     # Reproducible Dockerfiles & run scripts for open-source baselines
│   ├── nerfstudio/ # NeRF / Instant-NGP / Nerfacto baselines
│   └── 3dgs/       # 3D Gaussian Splatting baseline
└── viewer/         # Native Windows C++/CUDA volumetric rendering module (CMake + vcpkg)
