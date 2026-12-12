- <img width="1060" height="712" alt="promo" src="https://github.com/user-attachments/assets/e8371fb5-d8f6-4de0-adf7-4e38b8870fe5" />

# Osu_Replica

A lightweight 2D rhythm game inspired by **osu!**, written in C++17 using [olcPixelGameEngine](https://github.com/OneLoneCoder/olcPixelGameEngine) for rendering/input and [miniaudio](https://github.com/mackron/miniaudio) for low-latency audio playback.

## Features

- **Core Rhythm Gameplay**: Hit **Circles** and track **Sliders** in sync with the music using shrinking approach rings and visual trace lines connecting consecutive objects.
- **Accuracy & Combo Scoring**: Real-time hit judgments (`300`, `200`, `100`, and `0` Miss), combo multiplier tracking, and continuous slider-tracking points.
- **4 Difficulty Tiers**: Built-in support for `Easy`, `Medium`, `Hard`, and `Extreme` beatmap folders with cover artwork previews.
- **Audio Engine**: Streaming music playback (`.mp3`, `.wav`, `.ogg`) and pooled stereo-panned hitsounds with subtle pitch variation.
- **Customizable Settings**:
  - Independent **Music** and **Hitsound** volume sliders (`0–100`)
  - **Difficulty** selector (`Easy` / `Medium` / `Hard` / `Extreme`)
  - **Circle Color** picker (7 color themes)
  - Optional **Z / X** keyboard hit bindings alongside mouse clicks
  - **Relax Mode** (auto-clicks objects when your cursor passes over them)
- **Pause Menu**: Press `ESC` mid-map to pause both gameplay and audio, then resume or return to map selection.

## Controls

| Action | Input |
| :--- | :--- |
| Aim cursor | **Mouse** |
| Hit Circle / Hold Slider | **Left Click** (or **Z** / **X** when enabled in Settings) |
| Pause / Resume | **ESC** |

## Project Structure

```text
Osu_Replica/
├── main.cpp                 # Entry point (creates and starts Osu_Replica)
├── Game.h / Game.cpp        # Game states, UI controls, map loader, audio control
├── Map.h / Map.cpp          # Beatmap parser, hit detection, scoring, rendering
├── olcPixelGameEngine.h     # Single-header graphics & windowing library
├── miniaudio.h              # Single-header audio playback library
├── sounds/
│   └── hit.wav              # Hitsound effect
└── maps/
    ├── Easy/
    │   └── <Beatmap_Name>/
    │       ├── <Beatmap_Name>.txt
    │       ├── <song>.mp3   # Also supports .wav and .ogg
    │       └── <cover>.png  # Also supports .jpg and .jpeg
    ├── Medium/
    ├── Hard/
    └── Extreme/
```

## Custom Beatmap Format (`.txt`)

Each beatmap folder inside `maps/<Difficulty>/` is loaded automatically if it contains a `.txt` chart file, an audio track, and an optional cover image. Coordinates are normalized to `[0.0, 1.0]` relative to screen dimensions:

```text
Circle <apparition_time> <start_x> <start_y> <decreasing_speed>
Slider <apparition_time> <start_x> <start_y> <finish_x> <finish_y> <decreasing_speed> <travel_speed>
```

- `apparition_time`: Timestamp (in seconds) when the object appears on screen.
- `start_x`, `start_y`, `finish_x`, `finish_y`: Normalized screen positions (`0.0` to `1.0`).
- `decreasing_speed`: Approach circle shrink rate (pixels/sec at 1080p).
- `travel_speed`: Slider ball movement speed (pixels/sec at 1080p).

## Building from Source (Windows)

The project requires a **C++17** compiler (`std::filesystem`, `std::clamp`) and targets `1920x1080` resolution by default.

### Using MinGW (`g++`)

```bash
g++ -std=c++17 -O2 main.cpp Game.cpp Map.cpp -o Osu_Replica.exe \
    -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lwinmm \
    -static-libgcc -static-libstdc++
```

### Using Visual Studio (MSVC)

1. Create an **Empty C++ Project** (`x64`).
2. Add `main.cpp`, `Game.h`, `Game.cpp`, `Map.h`, `Map.cpp`, `olcPixelGameEngine.h`, and `miniaudio.h`.
3. Under **Project Properties → C/C++ → Language**, set **C++ Language Standard** to **ISO C++17 (`/std:c++17`)**.
4. Build in **Release** mode and run the executable from the root directory containing `maps/` and `sounds/`.

## Acknowledgments

- [olcPixelGameEngine](https://github.com/OneLoneCoder/olcPixelGameEngine) by Javidx9 (OneLoneCoder)
- [miniaudio](https://github.com/mackron/miniaudio) by David Reid

