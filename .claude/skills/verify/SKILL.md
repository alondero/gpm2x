---
name: verify
description: Prove that a change to gpm2x works, beyond compiling. Use before committing or handing over any change to src/, tests/, tools/ or CMakeLists.txt, and when asked whether something works.
---

# Verify a change to gpm2x

1. Run `python3 tools/build.py --test` (`python` on Windows). If it names missing tools, run the command it gives.
2. Ask which test would fail if the change were wrong. If none would, add one:
   - Game rules, money, staff, races, seasons, saving: `tests/game_test.c`. It links the whole game, so it can call any function and set any variable.
   - Windows, drawing, sorting: `tests/platform_test.c`. Sizes of tables: `tests/layout_test.c`. Tools: `tests/test_*.py`.
3. See that test fail: undo or break the changed line, run step 1, put the line back, run step 1 again.
4. For a change to starting, windows or drawing, also run `python3 tools/run_game.py 4 --output build/shots` and look at the picture. `--do 5:click:X,Y` and `--do 5:key:13` operate the game. Pictures of the real game show original artwork: keep them out of Git.

## When a digest in game_test differs

The race and the seasons are compared with digests from a fixed random seed. The first table that differs shows where to look; a different "next random number" means that the game rolled more or fewer numbers.

If the change was not meant to alter results, it is a mistake: fix the change, not the digest. If it was, first check that the original behaviour is still there with the option off (`AGENTS.md`), then update the digests and give the reason in the commit.

## Traps

- A test that runs into its time limit usually waits for a message box. The game shows one when a team belongs to a player (`teams[i].control == 1`).
- `cars` is a pointer that `allocate_race` fills; texts are empty without `GPM2.EXE`.

## Report

Say what you ran, which test covers the change and that you saw it fail. Name what stays unproven: on Linux the build with Visual C++, and without the player's files every page, sound and the race view.
