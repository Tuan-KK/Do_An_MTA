# VOIDLINE

A small original 2D top-down survival shooter built with C++17 + SFML 3.0.

## Controls

- WASD: move
- Left mouse: shoot
- P: pause
- R: restart after death
- Esc: quit

## Features

- Wave-based survival
- Chaser, Dasher and Tank enemies
- Mouse aiming and automatic fire
- HP, score and kill progression
- Procedural particles, muzzle flashes and explosions
- Entire visual style uses SFML primitives
- WAV sound effects are synthesized by the program at first launch
- No external game art/audio assets are required

## Ubuntu build

Prerequisites:

```bash
sudo apt update
sudo apt install build-essential cmake git libx11-dev libxcursor-dev \
    libxi-dev libudev-dev libgl1-mesa-dev libfreetype6-dev \
    libopenal-dev libflac-dev libvorbis-dev libvorbisfile3 libogg-dev
```

Then:

```bash
cd VOIDLINE
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
./build/Voidline
```

CMake downloads SFML 3.0.0 from the official SFML repository, so the first configure/build requires Internet access.

The generated audio files are placed in:

```text
assets/generated/
```

They are WAV files created by the program itself.
