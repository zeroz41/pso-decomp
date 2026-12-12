# Native iOS Port & iPhone Duo UI/UX Design — *Phantasy Star Online Episode I & II Plus* (`GPOE8P`)

## 1. Recompilation & Native Runtime Architecture

`pso-decomp` is a 100%-matched 32-bit Big-Endian PowerPC decompilation of `files/PsoV3.dol` (27,571 functions). Because the decompilation preserves CodeWarrior 32-bit pointer casts, struct offsets, and PowerPC ABI layouts (and loads 648 big-endian `.rel` data modules), compiling `src/pso/` directly as 64-bit little-endian ARM64 C++ is impractical without rewriting most of the codebase.

Instead, the iOS port uses **static recompilation via `gcn-recomp` guided by `pso-decomp`'s exact symbol table**:

1. **Executable Extraction (`ios/recomp/extract_psov3.py`)**:
   - The `GPOE8P` disc header (`0x420`) points to `sys/main.dol` (SHA-1 `5f74659ed8968974ad3d334c4f22843800357dfe`), which is only the boot loader.
   - The actual game executable is `files/PsoV3.dol` (FST entry, SHA-1 `0d85744b51d7379efb025a943d0cd5aaae2191a3`, entry point `0x8000C040`).
   - `extract_psov3.py` extracts `files/PsoV3.dol` from the user's `.iso`/`.ciso`, verifies its SHA-1, and feeds it plus `config/GPOE8P/psov3/symbols.txt` into `gcn-recomp/recomp/recomp.py`.
2. **PPC → C Static Recompilation**:
   - Every PowerPC function in `PsoV3.dol` is translated ahead of time into portable C (`recomp_NNN.c`) operating on a `CPU` struct (`r[32]`, `f[32]`, `ps1[32]`, `gqr[8]`, etc.) and 1 GB byte-swapped guest memory mapping (`g_mem`).
   - Compiled natively for `arm64` (iOS device & iOS Simulator) by Clang/Xcode.
3. **Boot & OS/Hardware Runtime (`gcn-recomp/runtime/`)**:
   - `boot.cpp` with `GCN_BOOT_DOL_FST_NAME="PsoV3.dol"` loads `PsoV3.dol` from the disc's FST into guest RAM alongside IPL low-memory words, BI2, and FST.
   - `hle_os.cpp` + `threads.cpp` handle `OSSaveContext`, `OSLoadContext`, `OSReport`, `OSPanic`, `OSResetSystem`, and cooperative/preemptive guest thread scheduling.
   - `hw/di.cpp` streams directly from `.ciso` or `.iso` on device/simulator storage.
   - `hw/memcard.cpp` backs GameCube Memory Card Slot A/B to `<Documents>/memcard_a.raw` & `memcard_b.raw`.
4. **MusyX DSP HLE (`hw/dsp_hle.cpp` + `hw/musyx_hle.cpp`)**:
   - PSO uses Factor 5's **MusyX** DSP microcode (`dspSlave`, `0x19E0` bytes, `ucode_hash = 0x4E8A8B21`, init vector `0x10`, resume vector `0x30`), rather than Nintendo's AX or JAudio.
   - `dsp_hle.cpp` detects MusyX by ucode hash/geometry, answers the boot/resume handshake (`DSP_INIT` `0xDCD10000` / `DSP_RESUME` `0xDCD10001`), processes `0xBABE0000` command lists, and returns `DSP_YIELD` (`0xDCD10002`) interrupts so MusyX's AI DMA callback loop and `TLobby::wait_for_sound_init()` advance without stalling.
   - CoreAudio (`RemoteIO` 48 kHz stereo output) drives audio playback on iOS.
5. **Native Metal GX Renderer & Full-Screen Aspect Adaptation (`gx/render_metal.mm`, `gx/shadergen_metal.mm`, `PSOMetalView.swift`)**:
   - Uses native `CAMetalLayer` and Metal Shading Language (MSL) TEV/vertex shader generation (`MTLDepthClipModeClamp` / `MTLDepthClipModeClip` per draw), running hardware-accelerated on iPhone/iPad and iOS Simulator without OpenGL ES.
   - `render_set_aspect_mode(int mode)` supports:
     - `0` **Full-Screen Adaptive Widescreen (Default)**: fills 100% of the drawable while scaling both perspective projections and non-fullscreen-fade orthographic projections + partial scissors cleanly (`4:3` reference proportions without stretching).
     - `1` **Full-Screen Stretch**: fills 100% of display without projection scaling.
     - `2` **Classic 4:3**: centered 4:3 letterboxed/pillarboxed output.
6. **FMV Opening Movie Playback (`recomp/rel_symbols/movie.txt`, `hw/vi.cpp`)**:
   - Recompiles `movie.rel` and supports direct CPU XFB YUYV-to-RGBA scanout (`CmdType::PresentXfb`) in 4:3 framing with per-XFB-address FNV-1a signature tracking so returning from movies back to GX never flashes stale frames.
7. **Host RTC Time Base, Calendar Prompt Fix & App Lifecycle Hardening**:
   - `boot.cpp` seeds the PowerPC Time Base from `exi.cpp`'s `rtc_now()` so `OSGetTime()` / `OSTicksToCalendarTime()` show local wall-clock time instead of `01/01/2000`.
   - `recomp/patches.txt` keeps **YES** on PSO's Calendar confirmation prompt from triggering `OSResetSystem` mid-setup, while `PSOViewController` surfaces an interactive reset alert for intentional resets (e.g., License Declined / Quit Game).
   - `PSOViewController` pauses and drains in-flight Metal command buffers (`pso_ios_set_paused` / `gx::render_wait_idle`) on `willResignActive` / `didEnterBackground`, and optional `PSO_BUNDLE_ISO=ON` embeds the user-provided disc image cleanly at build time.

---

## 2. iPhone Duo & iOS GameCube Touch UI/UX Design

### Target Screen Geometries
| Device / Mode | Resolution (px) | Aspect Ratio | Layout Strategy |
|---|---|---|---|
| **iPhone Duo (Unfolded Inner)** | 1878 × 2670 (7.6") | ~1.42 : 1 (near 4:3) | Edge-to-edge full-screen game render; controls anchored to bottom-left / bottom-right corners with generous center playfield |
| **iPhone Duo (Folded Cover)** | 1398 × 2034 (5.4") | ~1.45 : 1 | Compact corner clusters automatically scaled from safe-area & smallest screen dimension |
| **Slab iPhone (Landscape)** | e.g. 2868 × 1320 (19.5:9) | ~2.17 : 1 | Full-screen adaptive widescreen; thumb clusters tucked into safe-area left/right wings |
| **Slab iPhone (Portrait)** | e.g. 1320 × 2868 | ~0.46 : 1 | Full-screen render with lower-corner touch deck and top system bar |

### Lessons Applied from GameCube iOS Emulators (DolphiniOS / Delta / Provenance)
- **Glass Ergonomics & No Claw Grip**: Physical GameCube requires holding `L` (Camera Lock / Target) or `R` (PSO Action Palette Shift 4–6) while pressing `A`/`B`/`X`. On glass, requiring simultaneous two-finger holds on the right thumb is fatiguing. Therefore:
  - **R** supports both **hold-to-shift** (sliding or pressing R) AND a **toggleable R-SHIFT latch** so players can tap to stay on palette slots 4–6 (Techs / Mates / Telepipe) while using `B`/`A`/`X` one-thumbed.
  - **L (Camera Lock)** provides both a **tap/hold `L / CAM` button** (for quick camera snap behind character) AND a dedicated **`CAM LOCK` toggle button** that latches `PAD_L + trig_l = 255` with a glowing cyan indicator.
- **Semi-Transparent Glass Aesthetics + Haptics**:
  - Translucent dark glass pills (`alpha` user-adjustable 25%–100%, default ~68%) with crisp GameCube-inspired color accents (Green **A**, Red **B**, Silver/Cyan **X**, Amber **Y**, Orange **R**, Indigo **Z**, Cyan **CAM LOCK**).
  - `UIImpactFeedbackGenerator` triggers light haptics on face buttons and medium haptics on triggers/locks for tactile confirmation without physical travel.
- **Independent Multi-Touch Tracking**:
  - `PSOTouchOverlayView` maps each active `UITouch` object independently (`ObjectIdentifier(touch) -> ActiveControl`) so sliding from `B` to `A` or holding `CAM LOCK` while steering the left stick and tapping `X` never drops an input.
- **MFi / Backbone / DualSense / Xbox Controller Support**:
  - `GCController` inputs merge with touch controls; when a physical controller is actively sending input, the user can hide/dim the touch overlay from the quick settings drawer.

### On-Screen Control Map

```
+-----------------------------------------------------------------------+
|  [ MENU (START) ]   [ CAM LOCK ]   [ R-SHIFT ]        [ FPS | ⚙️ ]    |  <- Top Translucent Bar
|                                                                       |
|                                                                       |
|                      FULL-SCREEN PSO GAMEPLAY                         |
|                  (Open center drag = C-Stick Camera)                  |
|                                                                       |
|                                                                       |
|   [ L / CAM ]                                           [ Z ]   [ R ] |
|    +-------+                                             (Y)          |
|    | STICK |                                        (B) ( A ) (X)     |  <- Lower-Right Action Cluster
|    +-------+   [+] D-Pad                                              |
+-----------------------------------------------------------------------+
```

1. **Lower-Right Action Cluster (PSO Action Palette)**:
   - **A** (Large Green Circle): Action Slot 2 / Confirm / Heavy Attack
   - **B** (Red Circle, lower-left of A): Action Slot 1 / Cancel / Normal Attack
   - **X** (Cyan/Silver Pill, upper-right of A): Action Slot 3 / Extra Attack / Technique
   - **Y** (Amber Pill, upper-left of A): Quick Menu / Word Select / Chat
   - **R** (Orange Shoulder Pill, above X): Action Palette Shift (Slots 4–6)
   - **Z** (Purple Pill, upper-right corner of cluster): Map Zoom / Sub-view
2. **Lower-Left Movement Cluster**:
   - **Virtual Analog Stick** (`stick_x` / `stick_y` `0..255`, centered `128`): floating thumb cap inside translucent outer boundary ring.
   - **D-Pad** (Up/Down/Left/Right): menu navigation, quick camera angle, quick item/chat scrolling (toggleable in Settings).
   - **L / CAM** trigger button above the stick for one-thumb camera centering (`PAD_L`).
3. **Top Translucent System Bar**:
   - **MENU (START)**: sends `PAD_START` to open PSO's in-game Main Menu (Equip, Items, Mag, Technique, System).
   - **CAM LOCK**: latching toggle continuously holding `PAD_L` / `trig_l = 255`.
   - **R-SHIFT**: latching toggle continuously holding `PAD_R` / `trig_r = 255`.
   - **Settings (`⚙️`)**: live drawer with Aspect Mode (`Adaptive` / `Stretch` / `4:3`), Opacity slider, Scale slider, D-Pad & C-Stick toggles, Haptics toggle, and live FPS/frame counter.
