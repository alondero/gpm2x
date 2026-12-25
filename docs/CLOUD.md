# Working on gpm2x in the cloud

A Claude Code session on claude.ai/code runs on a Linux computer, without Visual C++ and without the game. `tools/cloud/setup.sh` installs Clang, the MinGW-w64 headers and libraries of Windows, and Wine (which runs Windows programs on Linux). `python3 tools/build.py --test` then builds the same `gpm2x.exe` with Clang and runs the tests with Wine.

## Create the environment

Do this once, on claude.ai/code:

1. Give Claude access to the private repository: install the Claude GitHub App on `gpm2x`, or run `/web-setup` in Claude Code on a computer where `gh` is signed in.
2. Open the environment selector under the message box and choose **New environment**. Name it `gpm2x`.
3. **Network access**: keep **Limited** with **Allow package managers** ticked. The script fetches everything from Ubuntu's package servers.
4. **Setup script**: press **Choose file** and pick `tools/cloud/setup.sh`.
5. **Environment variables**: `BASH_DEFAULT_TIMEOUT_MS=600000`, because a first build takes longer than a short command.
6. Press **Add environment**, then start a session with the repository `gpm2x` in it.

Choose the file again after changing `tools/cloud/setup.sh`: the environment keeps its own copy.

To take newer game source with `tools/import_decomp.py`, add the repository `gpm2-decomp` to the session as well.

## What a cloud session can prove

- The program compiles and links, and the tests pass. Clang also stops at mistakes that Visual C++ accepts.
- Visual C++ on Windows makes the program that people play. A change is finished when `python tools/build.py --test` passes there as well.
- The Clang program rounds differently in places: its runtime sets the x87 arithmetic unit to 64 bits of precision, that of Visual C++ to 53. Compare numbers of a race on Windows.
- Playing, `tools/run_game.py` and comparing with the original need the player's copy of the game, which stays out of Git. Do them on Windows.

## Two compilers

`CMakeLists.txt` keeps one set of options for each compiler; change both together. `cmake/linux.cmake` chooses Clang, `tools/gnu_variables.py` translates `src/game/variables.asm` for it, and `src/platform/clang.c` holds linker names that only Clang needs.
