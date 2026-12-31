# Phantasy Star Online Episode I & II Plus

A work-in-progress matching decompilation of *Phantasy Star Online Episode I & II Plus* for the Nintendo
GameCube, USA version 1.02 (`GPOE8P`): C and C++ source that compiles to the same code as the game's executable,
function for function, in its original translation units.

Nothing from the game is included here. You need your own copy of the game to build it; see [Legal](#legal).

## Progress

[![Code matched]][progress page] [![Data matched]][progress page] [![Functions matched]][progress page]<br>
[![Code linked]][progress page] [![Data linked]][progress page] [![Units linked]][progress page]

[progress page]: https://zeroz41.github.io/pso-decomp/
[treemap]: https://zeroz41.github.io/pso-decomp/treemap.html
[Code matched]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fpso-decomp%2Fbadges%2Fcode.json
[Data matched]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fpso-decomp%2Fbadges%2Fdata.json
[Functions matched]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fpso-decomp%2Fbadges%2Ffunctions.json
[Code linked]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fpso-decomp%2Fbadges%2Fcode-linked.json
[Data linked]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fpso-decomp%2Fbadges%2Fdata-linked.json
[Units linked]: https://img.shields.io/endpoint?url=https%3A%2F%2Fzeroz41.github.io%2Fpso-decomp%2Fbadges%2Funits-linked.json

Measured on `PsoV3.dol` from the latest build of `master`. The [progress page] breaks it down by unit and
function, and the [treemap] shows every function and data section as a tile sized by its bytes. A function is
matched when it compiles to the original's exact bytes. Code, data and units are linked when the build takes them
from compiled source instead of the original. Data includes `.bss`.

## Target

| | |
|---|---|
| Game | Phantasy Star Online Episode I & II Plus, USA v1.02 (`GPOE8P`) |
| Disc | SHA-1 `0ff155311f4cc57951c03baeb1a8cc15de5fe1cd` |
| Executable | `files/PsoV3.dol`, SHA-1 `0d85744b51d7379efb025a943d0cd5aaae2191a3` |
| Compiler | Metrowerks CodeWarrior for GameCube: GC/1.3.2 for the game code (GC/1.3 for one unit), other versions for the SDK, MetroTRK, MusyX and the other middleware |

## Building

You need Python 3.10 or newer, [Ninja](https://ninja-build.org/) and your own dump of the disc.

1. Put the disc image (ISO, GCM, RVZ, WIA, GCZ or CISO) in `orig/GPOE8P/`.
2. Run:

       python configure.py
       ninja

The first build downloads the compilers, [decomp-toolkit](https://github.com/encounter/decomp-toolkit),
[objdiff](https://github.com/encounter/objdiff) and binutils into `build/`. On Linux and macOS the compilers run
through [wibo](https://github.com/decompals/wibo); to use Wine instead, pass its path to `configure.py --wrapper`.

`ninja` rebuilds `PsoV3.dol` and checks it against the original's SHA-1, along with the 648 relocatable data files
and the language files the game loads. Code that is not decompiled yet still comes from the disc, so a passing
build does not mean the decompilation is complete. The same goes for the functions Nintendo and Metrowerks wrote
in assembly: `tools/orig_asm.py` rebuilds their bodies from your disc before anything is compiled. Files the game
embeds in its executable (font textures, the MusyX DSP program, debug models) are written out of your disc's
executable by the split step, and `tools/extract_convert.py` turns the debug models into typed initializer lists.

### USA v1.00 reference build

Place the USA v1.00 disc image in `orig/GPOE8P-r00/`, then run:

    python configure.py --version GPOE8P-r00
    ninja

This compiles the [matched v1.00 units](config/GPOE8P-r00/psov3/linked_units.txt) and relinks them with the
remaining original objects. The build verifies the SHA-1 of `build/GPOE8P-r00/psov3.dol`.
Run `python configure.py` to return to the USA Plus v1.02 source build.

## Objdiff and the progress page

`ninja` also writes `objdiff.json` in the repository folder and the objdiff progress report,
`build/GPOE8P/report.json`.

- **objdiff.** Download [objdiff](https://github.com/encounter/objdiff/releases) and open the repository folder
  in it. It reads `objdiff.json`, rebuilds a unit when you save its source and shows each function next to the
  original.
- **Progress page.** Turn the report into a page you can browse by unit and function:

      python tools/progress_map.py build/GPOE8P/report.json -o build/progress

  Then open `build/progress/index.html`, or `build/progress/treemap.html` for the treemap, in a browser. They
  are the pages the [progress page] and [treemap] links show for `master`.

## Working on it

- **Check for regressions.** Run `ninja baseline` before a change and `python tools/check_pr.py` after it. It
  rebuilds, compares the reports by original address, so renaming, folding or splitting units never hides a lost
  match, and checks that every linked unit still links from source.

[CONTRIBUTING.md](CONTRIBUTING.md) covers what a change can do and the rules for it.
[docs/architecture.md](docs/architecture.md) describes how the executable and the source tree are laid out.

## Credits

Built with [decomp-toolkit](https://github.com/encounter/decomp-toolkit), [objdiff](https://github.com/encounter/objdiff)
and [dtk-template](https://github.com/encounter/dtk-template). The Dolphin SDK and runtime sources are adapted from
other GameCube decompilations; [third_party/](third_party/README.md) lists them.
----disclaimer. DTK was custom patched by this project this failed on Epilogue. Splits had to be manually fixed and defined.

## Legal

This repository contains no game assets, no game files, no assembly and no code copied from the game. Every line of
source was written by hand, by this project's contributors or by the open-source projects credited above, to
compile into the same machine code as the original. Everything else the build needs comes from your own legally
obtained copy of the game, on your machine, when you build.

*Phantasy Star Online* is a trademark of SEGA. This project is not affiliated with or endorsed by SEGA or Nintendo.

## License

[MIT](LICENSE). Code adapted from other projects keeps its original notices.
