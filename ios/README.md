# PSO iOS Port (`GPOE8P`)

Native iOS & iOS Simulator port of *Phantasy Star Online Episode I & II Plus* (`GPOE8P`), statically recompiled from `PsoV3.dol` + `movie.rel` via `gcn-recomp` and rendered on Metal.

## Prerequisites

- macOS with Xcode (iOS SDK + iOS Simulator SDK)
- CMake `>= 3.20` and Python 3 (`ninja` recommended for headless `pso_bench`)
- Your own legal dump of `GPOE8P` (`Phantasy Star Online Episode I & II Plus`, `.iso` or `.ciso`)

> **Note:** No disc images, extracted assets, or saves are stored in this repository. Place your disc image under `orig/GPOE8P/` (gitignored), set `PSO_ISO=/path/to/GPOE8P.ciso`, or pass `--iso` to the build scripts.

## Quickstart

### 1. Build for iOS Simulator

```bash
./ios/scripts/build_ios.sh --target sim --iso /path/to/GPOE8P.ciso
```

Launch in the currently booted iOS Simulator (or specify `--device "iPhone 17 Pro Max"` / `"iPad mini"`):

```bash
./ios/scripts/run_simulator.sh
```

By default `build_ios.sh` embeds `game.ciso` inside `pso_ios.app` (`-DPSO_BUNDLE_ISO=ON`) so the app is self-contained on device and simulator. Pass `--no-bundle-iso` to build a thin app that reads `.ciso`/`.iso` from the app's `Documents/` folder instead (which `run_simulator.sh --iso ...` can populate for you, or you can import in-app via Files).

### 2. Build for Physical iPhone / iPad

Pass your Apple Developer Team ID and a unique bundle ID to sign for your personal device:

```bash
./ios/scripts/build_ios.sh \
  --target device \
  --iso /path/to/GPOE8P.ciso \
  --team YOUR_TEAM_ID \
  --bundle-id com.yourname.psoios
```

### 3. Headless Benchmark & End-to-End Verification

Build `pso_bench` and run the automated boot-to-Pioneer-2 verification against a fresh temporary memory card:

```bash
./ios/scripts/build_ios.sh --target bench --iso /path/to/GPOE8P.ciso
./ios/scripts/verify_bench.sh --iso /path/to/GPOE8P.ciso
```

## Runtime Highlights

- **Metal GX Renderer (`ios/gcn-recomp/runtime/gx/render_metal.mm`)**: Translates GX TEV/vertex pipelines to Metal Shading Language (`CAMetalLayer`) with full-screen adaptive widescreen (`4:3` reference proportions without stretching), stretch, and classic `4:3` modes via the in-app `⚙️` menu.
- **Opening Movie (`movie.rel`)**: Recompiled FMV playback using direct CPU YUYV XFB scanout with per-address signature tracking in `vi.cpp`.
- **Host Clock & Setup Reliability**: Initializes GameCube Time Base from host RTC (`OSGetTime()` matches local wall-clock time on the Calendar prompt), patches `TAdTimeSetGC::update_calendar_prompt` (`0x802E25E0`/`0x802E25E4`) so choosing **YES** does not exit mid-setup, and pauses/drains Metal command buffers cleanly on backgrounding.
- **Controls & Saves**: Multi-touch virtual stick, D-Pad, GameCube face/shoulder buttons, latching **CAM LOCK** (`L`) and **R-SHIFT** (`R`) toggles, MFi / Bluetooth `GCController` support, and Memory Card saves persisted in the app's `Documents/memcard_a.raw`.
