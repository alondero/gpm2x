# Contributing to gpm2x

Thank you for your interest in contributing to gpm2x. Before making changes, please read [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) to understand how the repository is organised.

## Golden rules

1. **Never commit copyrighted game files.** Original executables (`GPM2.EXE`), artwork (`.pcx`, `.edy`), audio (`.wav`, `.wtd`), films, fonts, saves containing original assets, and screenshots of original game art must never be committed or attached to issues/PRs.
2. **Never edit `src/game/` directly.** `src/game/` is imported verbatim from [gpm2-decomp](https://github.com/alondero/gpm2-decomp) (pinned in `DECOMP_COMMIT`).
   - To improve a symbol name, struct type, or comment in the decompiled game, make that change in `gpm2-decomp` and re-import with `tools/import_decomp.py`.
   - To change game behaviour, add a replacement file at `src/port/functions/<name>.c` whose opening comment starts with `Replaces src/game/functions/<name>.c.` and `Changed: ...`.
3. **Preserve the 1996 original.** Any change to gameplay, presentation, or behaviour goes behind an option in `src/platform/options.c` (documented in `docs/OPTIONS.md`). With every option off—or `original=1`—the game must behave as it did in 1996, including its random number sequence.
4. **Keep variable distances intact.** `src/game/variables.asm` preserves the original spacing between uninitialised globals because parts of the game read and write past array bounds. `tests/layout_test.c` and `tests/test_import.py` verify this.
5. **Document fixes to original bugs.** If you fix a bug that existed in the 1996 release, update [`docs/ORIGINAL-BUGS.md`](docs/ORIGINAL-BUGS.md).

## Setting up & running tests

### Windows (Visual Studio 2019+)

```powershell
python tools/build.py --test
```

### Linux (Clang + MinGW-w64 + Wine)

```bash
sudo bash tools/cloud/setup.sh
python3 tools/build.py --test
```

The test suite runs without any original game files:
- `game_test` (`functions`, `save`, `race`, `career`, `modern`, `livery`) links the whole game and verifies replacements, save/load round-trips, and deterministic simulation digests.
- `platform_test`, `icons_test`, `layout_test`, `functions_test`, `modern_test`, and `ui_test` cover the platform, modern career, and modern UI layers.
- `tests/test_*.py` verifies import invariants, build configuration, image export, and native 64-bit ASan/UBSan builds of `src/modern/` and `icons` on Linux.

## Writing tests

- **Bug fixes:** Add a failing test before the fix wherever the code can run without a window (`tests/game_test.c` can call any game function directly).
- **Simulation digests:** Only update the digests in `tests/game_test.c` when a change is intentionally supposed to alter simulation results (and ensure the original behaviour remains intact with the option off). Explain why in the commit message.
- **Visual changes:** If you have your own copy of GPM2 1.02b, run visual verification against a throwaway copy (never your original directory) using `tools/run_game.py` or `tools/ui_tour.py` (see [`docs/MODERN-UI.md`](docs/MODERN-UI.md) and [`docs/CLOUD.md`](docs/CLOUD.md)).

## Submitting a pull request

- Keep PRs focused on one bug fix or feature.
- Ensure `python tools/build.py --test` passes cleanly (CI runs both Windows MSVC and Linux Clang + Wine).
- Update relevant documentation (`docs/OPTIONS.md`, `docs/ORIGINAL-BUGS.md`, `docs/ARCHITECTURE.md`, etc.) when adding options, screens, or bug fixes.
