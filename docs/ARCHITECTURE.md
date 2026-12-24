# How gpm2x is put together

```
gpm2-decomp ──tools/import_decomp.py──> src/game/        the game, never edited here
                                        src/port/        functions that replace imported ones
                                        src/platform/    what Windows no longer has, and where the program starts
```

## src/game/ — imported

- `functions/<name>.c`: one file for each of the 2,277 functions. gpm2-decomp proves each against the original program.
- `data/`: the variables that start with a value.
- `include/`: the structures.
- `variables.asm`: the variables that start empty, at their original distance from each other. The game reads and writes past the end of some, and what lies there is part of how it behaves. The file also holds two records with starting values, because other functions know their members by names of their own; `src/platform/main.c` fills them in.
- `callbacks.c`: second names for functions that Windows calls. Files refer to them by their plain name.

`DECOMP_COMMIT` names the version. The importer turns numbered file names into the names of the functions and changes nothing else in them.

## src/port/functions/ — replacements

A file here takes the place of the imported file with the same name. Its first comment says what it replaces and what changed. The build stops if there is nothing to replace.

After an import, look at the changes in `src/game/functions/` for every function that has a replacement; the importer lists them.

## src/platform/

- `main.c`: finds the game folder, opens the player's `GPM2.EXE`, then calls the game's own `WinMain`, which `compat.h` renames to `game_main`.
- `original.c`: texts, dialogs, menus, icons and one picture from the player's `GPM2.EXE`. `compat.h` sends the calls for resources here.
- `wing.c`: WinG, the drawing library of Windows 3.1, on top of GDI (the drawing functions of Windows).
- `network.c`: stands in for DirectPlay and the serial port library; every connection fails.
- `screen.c`: answers like a screen with 256 colours, 20 of them fixed by Windows.
- `runtime.c`: the `qsort` of 1994, whose order of equal entries the game shows, and two functions with names of their own.

## Why 32-bit, and why not optimised

The game keeps addresses in `int` variables in most of its files, so it has to stay a 32-bit program until those are typed. It is compiled without optimisation and with x87 floating point, as the original was, so that races come out the same. Change either only with a test that compares results.
