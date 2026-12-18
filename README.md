# Embarcadero Sunset

Procedural C++/CUDA/OptiX renderer and synthesized stereo soundscape of San Francisco's Embarcadero at sunset (Mission Bay to the Ferry Building, 2.53 km, 58 seconds at 60 fps).

All geometry, materials, lighting, motion, and audio layers are generated from code.

## Route

The camera starts at China Basin Park, crosses the Lefty O'Doul Bridge, and passes Oracle Park, South Beach Harbor, Pier 40, Bayside Village, the Bay Bridge, Hills Plaza, and Rincon Park before ending in the Ferry Building plaza under a late-June sunset (8:26 pm).

## Repository Layout

- `src/` — Procedural geometry, materials, sky/cloud optics, water, traffic, pedestrians, and OptiX path tracer (`*.cpp`, `*.hpp`, `*.cu`, `*.cuh`).
- `sound/` — Motion exporter (`motion.cpp`) and procedural stereo soundscape generators (`*.py`).
- `build/` — Modal GPU render farm script (`farm.py`) and validation/inspection tools.
- `Makefile` & `nvrtc.py` — Native C++20 and NVRTC PTX build setup.
- `RESTORE.txt` — Detailed build, render, audio, and reference notes.
- `SHA256SUMS` — Checksums for all original source files (`sha256sum -c SHA256SUMS`).

## Build Requirements

Linux with an NVIDIA driver supporting CUDA 12.8 and OptiX, GNU C++20, GNU make, Linux CUDA driver library, zlib development headers, single-precision FFTW (`libfftw3f`), FFmpeg/ffprobe, and Python 3.

```bash
python3 -m pip install --target lib/cuda \
  nvidia-cuda-runtime-cu12==12.8.90 \
  nvidia-cuda-nvcc-cu12==12.8.93 \
  nvidia-cuda-nvrtc-cu12==12.8.93

git clone https://github.com/NVIDIA/optix-dev.git lib/optix
git -C lib/optix checkout 50021ea0af6d41609a97777ceebbdf1e1d34efe7

python3 -m pip install numpy==2.4.6 pandas==3.0.3 scipy==1.17.1 pillow==12.1.1

make -j4
```

## Rendering a Test Frame

```bash
mkdir -p frames sound/tracks
FPS=60 ANGLE=208 ADAPT=192 ./walk frames 2764 2764 1920 64
```

## Synthesizing Audio

```bash
python3 build/extend.py
python3 build/clearance10.py
python3 build/motion13.py
python3 sound/ballpark.py
python3 sound/chant.py
python3 sound/bay.py
python3 sound/people.py
python3 sound/streets.py
python3 sound/mix.py
```

For full 1920×1080 sequence rendering on Modal, sampling checks, and visual reference links, see `RESTORE.txt`.

## License

[MIT](LICENSE)
