# gpm2x

A modern port of *Grand Prix Manager 2* (MicroProse, 1996) for current Windows, built on the decompiled source from [gpm2-decomp](https://github.com/alondero/gpm2-decomp).

The two repositories have different jobs, like Devilution and DevilutionX:

| | gpm2-decomp | gpm2x (this repository) |
|---|---|---|
| Goal | the exact bytes of version 1.02b | a game that runs well today |
| Compiler | Visual C++ 2.0 (1994) | current Visual C++ (or Clang + MinGW) |
| Original bugs | kept | may be fixed, with a note in `docs/ORIGINAL-BUGS.md` |
| Better names or types | made there | arrive with the next import |

## Features

gpm2x runs natively on modern Windows with no 256-colour mode, no CD check, and no compatibility shims. Every enhancement can be toggled individually (press **F10** in-game), and setting `original=1` in `gpm2x.ini` restores the exact 1996 experience—including the original random number stream:

- **Modern scalable interface** ([`docs/MODERN-UI.md`](docs/MODERN-UI.md)): a widescreen, true-colour UI laid out for modern resolutions and high-DPI displays, with a switch back to the classic 1996 pages (which also support an HD top bar, scalable TrueType fonts, vector buttons/panels, redrawn HD icons, and in-game card dialogs and notices).
- **Livery editor** ([`docs/LIVERY-EDITOR.md`](docs/LIVERY-EDITOR.md)): paint all 13 teams in true colour with 40 historical presets (1997–2024), 15 custom paint designs, `.liv` import/export, and live updates across track sprites, car views, news scenes, and race-message films.
- **Common image formats** ([`docs/IMAGES.md`](docs/IMAGES.md)): replace original PCX backgrounds and EDY sprite sheets with PNG, JPEG, BMP, TGA, or GIF files, plus `tools/export_images.py` to export the game's art as editable PNGs.
- **Window & race quality of life**: resizable window and borderless full screen, scaling/snapping race windows that remember their positions, smoother car movement, fast forward, keyboard shortcuts (**F1**), and rolling autosaves.
- **Audio & multiplayer**: built-in mixer playing music, effects, and speech together with independent volume sliders; TCP/IP network play over LAN or internet.
- **Mods & modern career**: non-destructive mod folders managed in-game, plus an opt-in modern career data model and versioned save format ([`docs/MODERN.md`](docs/MODERN.md)).

See [`docs/OPTIONS.md`](docs/OPTIONS.md) for all settings and shortcuts, and [`docs/ROADMAP.md`](docs/ROADMAP.md) for what has been verified and what comes next.

## You need the original game

This repository contains **no** copyrighted game files (no executables, pictures, sounds, texts, or dialogs). You need your own copy of *Grand Prix Manager 2* version 1.02b, including the CD files (such as `TUNNEL1.WTD` and the `WAL` folder).

## Running gpm2x

Download a release from the Releases page (or build from source below) and tell `gpm2x.exe` where your game files live in any of these ways:

1. Pass the folder—or its `GPM2.EXE`—on the command line:
   ```bat
   gpm2x.exe C:\GPM2
   gpm2x.exe C:\GPM2\GPM2.EXE
   ```
2. Copy `gpm2x.exe` into your `GPM2` folder beside `GPM2.EXE`.
3. Create a `gpm2x.ini` beside `gpm2x.exe`:
   ```ini
   [gpm2x]
   folder=C:\GPM2
   ```
4. Set the `GPM2_FOLDER` environment variable.

Saved games are stored in the `SaveGame` folder inside your game directory.

## Building from source

gpm2x builds as a 32-bit Windows executable (`build/gpm2x.exe`) on both Windows and Linux.

### Windows (Visual Studio)

Prerequisites:
- Visual Studio 2019 or newer (or Build Tools) with the **Desktop development with C++** x86 tools
- [CMake](https://cmake.org/) 3.20 or newer
- [Ninja](https://ninja-build.org/)
- [Python](https://www.python.org/) 3.10 or newer

```powershell
python tools/build.py          # build build/gpm2x.exe
python tools/build.py --test   # build and run the full test suite
```

`tools/build.py` locates Visual Studio automatically via `vswhere.exe` and configures an x86 environment—no need to open a Developer Command Prompt manually.

### Linux (Clang + MinGW-w64 + Wine)

On Ubuntu 24.04 (or compatible Debian-based systems), install the cross-compilation and test toolchain:

```bash
sudo bash tools/cloud/setup.sh
python3 tools/build.py --test
```

This cross-compiles `build/gpm2x.exe` with Clang and MinGW-w64, runs the Windows tests under Wine, and runs native 64-bit AddressSanitizer/UBSan checks on `src/modern/` and the icon renderer. See [`docs/CLOUD.md`](docs/CLOUD.md) for details and differences from the Visual C++ build.

## Documentation

| Document | Contents |
|---|---|
| [`docs/OPTIONS.md`](docs/OPTIONS.md) | All `gpm2x.ini` options, keyboard shortcuts, mods, and TCP/IP multiplayer |
| [`docs/MODERN-UI.md`](docs/MODERN-UI.md) | How the modern interface works and how to add screens |
| [`docs/LIVERY-EDITOR.md`](docs/LIVERY-EDITOR.md) | Livery editor guide, presets, custom designs, and `.liv` format |
| [`docs/IMAGES.md`](docs/IMAGES.md) | Replacing PCX/EDY artwork with PNG/JPEG/BMP/TGA/GIF files |
| [`docs/MODERN.md`](docs/MODERN.md) | Modern career records, versioned saves, and session protocol |
| [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) | Repository layout and how imported code, replacements, and platform layers fit together |
| [`docs/ORIGINAL-BUGS.md`](docs/ORIGINAL-BUGS.md) | Original 1996 bugs fixed, handled, or intentionally preserved |
| [`docs/ROADMAP.md`](docs/ROADMAP.md) | Verification status, open work, and future platform plans (64-bit, native Linux, Android) |
| [`docs/CLOUD.md`](docs/CLOUD.md) | Building and testing on Linux with Clang and Wine |

## Contributing

Contributions are welcome—see [`CONTRIBUTING.md`](CONTRIBUTING.md) and [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) before opening a pull request. In short: `src/game/` is imported from `gpm2-decomp` and never edited directly; behaviour changes live in `src/port/functions/` behind an option in `gpm2x.ini`, and original game assets must never be committed.

## Licence

- **New code and documentation:** The [MIT Licence](LICENSE) covers the new work in `src/platform/`, `src/port/`, `src/modern/`, `src/ui/`, `tools/`, `tests/`, and `docs/`.
- **Third-party assets and libraries:** Fonts (`assets/fonts/`), icons (`assets/icons/`), and single-header libraries (`third_party/`) are licensed under their respective permissive licences; see [`THIRD_PARTY_LICENSES.md`](THIRD_PARTY_LICENSES.md).
- **Imported decompilation (`src/game/`):** Imported from [gpm2-decomp](https://github.com/alondero/gpm2-decomp). The MIT licence covers the reconstructed source, not the original game's data tables and strings in `src/game/data/` or the original *Grand Prix Manager 2* executable, artwork, audio, or other media. This project has no affiliation with MicroProse or the rights holders of *Grand Prix Manager 2*.
