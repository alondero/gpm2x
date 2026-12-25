# Working on gpm2x in the cloud

A Claude Code session on claude.ai/code runs on a Linux computer, without Visual C++ and without the game. `tools/cloud/setup.sh` installs Clang, the MinGW-w64 headers and libraries of Windows, and Wine (which runs Windows programs on Linux). `python3 tools/build.py --test` then builds the same `gpm2x.exe` with Clang and runs the tests with Wine, in about a minute.

## The environment

Choose the cloud environment `gpm2x` when you start a session. It needs only this:

- **Setup script**: the text of `tools/cloud/setup.sh`. The environment keeps its own copy, so update it there after changing the file.
- **Network access**: **Limited** with **Allow package managers**. The script fetches everything from Ubuntu's package servers.

In a session with another environment, `tools/build.py` says what is missing; `sudo bash tools/cloud/setup.sh` installs it in less than a minute.

To take newer game source with `tools/import_decomp.py`, add the repository `gpm2-decomp` to the session as well. Without it, the test that compares `src/game/` with its commit is skipped.

## What a cloud session can prove

- The program compiles and links, and the tests pass. Clang also stops at mistakes that Visual C++ accepts.
- The rules of the game work as before: `tests/game_test.c` links the whole game and checks single functions, saving and loading, a race that the computer plays out, and three seasons.
- The program starts: `python3 tools/run_game.py 4` takes a picture of its screen. Without the game's files, that is the message that they are missing.

It cannot prove these:

- Visual C++ on Windows makes the program that people play. A change is finished when `python tools/build.py --test` passes there as well.
- The Clang program rounds differently in places: its runtime sets the x87 arithmetic unit to 64 bits of precision, that of Visual C++ to 53. `tests/game_test.c` sets 53, and its results are the same with 64. Compare a race that runs lap by lap on Windows.
- Pages, sound and the race view need the player's copy of the game, which stays out of Git. Set `GPM2_FOLDER` to a copy where there is one; nobody has tried the whole game in Wine yet.

## Wine

Wine 9.0 of Ubuntu 24.04 crashes at its start when `TMPDIR` is set, as it is in a cloud session. The tools here remove it; for a command of your own, write `env -u TMPDIR wine ...`. Run only one program with a window at a time: a second one appears on the screen of the first.

## Two compilers

`CMakeLists.txt` keeps one set of options for each compiler; change both together. `cmake/linux.cmake` chooses Clang, `tools/gnu_variables.py` translates `src/game/variables.asm` for it, and `src/platform/clang.c` holds linker names that only Clang needs.
