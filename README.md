# gpm2x

A port of Grand Prix Manager 2 (MicroProse, 1996) to current Windows, built from the source that [gpm2-decomp](https://github.com/alondero/gpm2-decomp) recovered.

The two repositories have different jobs, like devilution and devilutionX:

| | gpm2-decomp | gpm2x (this one) |
|---|---|---|
| Goal | the exact bytes of version 1.02b | a game that runs well today |
| Compiler | Visual C++ 2.0, from 1994 | current Visual C++ |
| A bug of the original | stays | may be fixed, with a note |
| A better name or type | made there | arrives with the next import |

## State

It builds, starts, and gets from the title page to free practice of the first race. `docs/ROADMAP.md` says what works, what does not and what comes next.

## You need the game

This repository has no pictures, sounds, texts or dialogs. gpm2x reads them from your own copy of version 1.02b.

## Build and run

You need Windows, Visual Studio 2019 or newer with the C++ tools, CMake 3.20 or newer, Ninja and Python 3.

```
python tools/build.py
```

This makes `build/gpm2x.exe`. Tell it where the game is in one of these ways:

- copy it into the folder with `GPM2.EXE`;
- put a file `gpm2x.ini` beside it:

  ```ini
  [gpm2x]
  folder=C:\GPM2
  ```

- set the environment variable `GPM2_FOLDER`.

The folder needs the files of the CD as well, such as `TUNNEL1.WTD` and the folder `WAL`. The game saves into the same folder.

Run the tests with `python tools/build.py --test`. On Linux the same command builds with Clang and tests with Wine; see `docs/CLOUD.md`.

## Working on it

Read `docs/ARCHITECTURE.md` first. In short: `src/game/` is imported and never edited; to change a function, put a file with the same name into `src/port/functions/`.

## Licence

The MIT licence covers the new work: `src/platform/`, `tools/`, `tests/`, the documents and the changes in `src/port/`. It does not cover the original game, which belongs to its owners, nor the values in `src/game/data/`. This project has no connection with them.
