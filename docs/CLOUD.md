# Working on gpm2x in the cloud

A Linux development environment (or a Claude Code cloud session) runs without Visual C++. `tools/cloud/setup.sh` installs Clang, the MinGW-w64 headers and libraries of Windows, and Wine (which runs Windows programs on Linux). `python3 tools/build.py --test` then builds the same `gpm2x.exe` with Clang and runs the tests with Wine, in about a minute.

## The environment

In a cloud session, choose the environment `gpm2x` when you start. It needs only this:

- **Setup script**: the text of `tools/cloud/setup.sh`. The environment keeps its own copy, so update it there after changing the file.
- **Network access**: **Limited** with **Allow package managers**. The script fetches everything from Ubuntu's package servers.

In a session with another environment, `tools/build.py` says what is missing; `sudo bash tools/cloud/setup.sh` installs it in less than a minute.

To take newer game source with `tools/import_decomp.py`, add the repository `gpm2-decomp` to the session as well. Without it, the test that compares `src/game/` with its commit is skipped.

## The real game

Operating the real game (for visual verification with `tools/run_game.py` or `tools/ui_tour.py`) needs your own copy of *Grand Prix Manager 2* version 1.02b, including the CD files, with `GPM2.EXE` at its top. Maintainer cloud sessions pull this from a private mirror (`gpm2x-assets`), while contributors can copy their own installation. Because the game writes saves into its folder, always point `GPM2_FOLDER` at a throwaway copy (530 MB; `build/` is ignored by Git):

```bash
rm -rf build/GPM2 && mkdir -p build/GPM2 && cp -r /path/to/your/GPM2/. build/GPM2
```

(Or, if using a local Git archive of your game files: `git -C ../gpm2x-assets archive HEAD | tar -x -C build/GPM2`.)

```bash
export GPM2_FOLDER=$PWD/build/GPM2
```

To also run the optional icon-hash check in `tests/test_icons.py`, set `GPM2_ASSETS=/path/to/your/GPM2`.

`.claude/skills/verify/SKILL.md` has the command that then plays from the title page to free practice at Melbourne, and says what each picture has to show. Lines of `ALSA lib` in its output only mean that there is no sound card, and `X connection ... broken` is the end of the run.

Never commit the copy or any screenshots of original artwork.

## What a cloud session can prove

- The program compiles and links, and the tests pass. Clang also stops at mistakes that Visual C++ accepts.
- The rules of the game work as before: `tests/game_test.c` links the whole game and checks single functions, saving and loading, a race that the computer plays out, and three seasons.
- The program starts: `python3 tools/run_game.py 4` takes a picture of its screen. Without the game's files, that is the message that they are missing.
- With them, the pages from the opening film to free practice at Melbourne work in Wine, and a car drives round the track (seen on 2026-12-25).

It cannot prove these:

- Visual C++ on Windows makes the program that people play. A change is finished when `python tools/build.py --test` passes there as well.
- The Clang program rounds differently in places: its runtime sets the x87 arithmetic unit to 64 bits of precision, that of Visual C++ to 53. `tests/game_test.c` sets 53, and its results are the same with 64. Compare a race that runs lap by lap on Windows.
- Sound: a cloud session has no sound card. The game runs on without it.
- How the window behaves in the desktop of Windows: its shadows, its scaling on high-DPI screens.

## Wine

Wine 9.0 of Ubuntu 24.04 crashes at its start when `TMPDIR` is set, as it is in a cloud session. The tools here remove it; for a command of your own, write `env -u TMPDIR wine ...`. A second program with a window appears on the screen of the first. To run two, as for a network game, give each its own `Xvfb` screen, `WINEPREFIX`, `GPM2X_INI` and copy of the game.

With `HALFTONE`, Wine's `StretchBlt` gives other pixels when only a part is let through by the clipping. `view.c` therefore stretches smooth pictures itself in Wine (`stretch_smooth`); on Windows it goes on using `StretchBlt`. So the test `platform_smooth` proves the code for Wine here, and that for Windows only on Windows.

## Two compilers

`CMakeLists.txt` keeps one set of options for each compiler; change both together. `cmake/linux.cmake` chooses Clang, `tools/gnu_variables.py` translates `src/game/variables.asm` for it, and `src/platform/clang.c` holds linker names that only Clang needs.
