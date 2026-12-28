# How gpm2x is put together

```
gpm2-decomp ──tools/import_decomp.py──> src/game/        the game, never edited here
                                        src/port/        functions that replace imported ones
                                        src/modern/      records, saves and network of the modern career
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

`src/port/*.c` holds what several replacements share: `shortcuts.c` (keys), `race_pace.c` (steps of the race by the clock), `autosave.c`, and `career.c` (the modern career beside the 1996 game).

After an import, look at the changes in `src/game/functions/` for every function that has a replacement; the importer lists them.

## src/modern/

The modern career: records with numbers of their own, its saved games and its network protocol, without the game and without Windows. `docs/MODERN.md` has the design and the rules for changes.

## src/platform/

- `main.c`: finds the game folder (command line, `GPM2_FOLDER`, `gpm2x.ini`, the program's folder, the current folder), opens the player's `GPM2.EXE`, then calls the game's own `WinMain`, which `compat.h` renames to `game_main`. `folder.c` tells a game folder or `GPM2.EXE` path on the command line from the save the game loads from there.
- `original.c`: texts, dialogs, menus, icons and one picture from the player's `GPM2.EXE`. `compat.h` sends the calls for resources here.
- `wing.c`: WinG, the drawing library of Windows 3.1, on top of GDI (the drawing functions of Windows).
- `options.c`: the table of all options, from `gpm2x.ini`; `option(OPTION_...)` asks for one. `options_page.c` shows the table. A new option is one line there.
- `view.c`: the window layer. The game draws its page of 640 by 460; the view shows it in any size, turns places of the mouse back, and looks after the race windows. The race shows two small pictures for each car at each step, so `view_blit` composes only what changed: the part it is given, and what `hud_changed_parts` finds different in the HUD.
- `icons.c`: the drawn icons on buttons, in the bar below the menu and in its menus. `icon_art.h` has their shapes, and `icon_pictures.c`, written by `tools/icon_pictures.py`, says by a hash which picture of the original each one replaces. The replacements of `draw_picture`, `draw_shadowed_picture` and `draw_tinted_picture` ask for them through `src/port/button_icons.c`; a picture without an icon, such as that of a mod, is drawn as ever. The symbols in the strip below the track and on the page of two cars are part of the picture of the page (`TRAKBASE.PCX`, `TVSTUDIO.PCX`): `icon_places()` lists where they are, `load_page_picture` looks for them, and `hud.c` covers each with the page from beside it and draws the icon there. The pixels of the page itself stay as they are. `hud.c` shows all icons. The stars of a rating are letters 0x80 to 0x83 of the game's font; with `vector_ui`, `draw_rating` in `button_icons.c` puts drawn stars in their place. `src/port/rating_texts.c` gives each rating a text of its own, because Clang keeps only one copy of equal texts and the game writes the stars over them.
- `audio.c`: mixes music, films, speech and effects for one sound device.
- `mods.c`: opens the file of a mod in place of the game's. `compat.h` sends `_lopen` here.
- `network.c`: DirectPlay on top of sockets. The Master relays between the others, and the game's own network code runs as it was. The serial port still fails.
- `screen.c`: answers like a screen with 256 colours, 20 of them fixed by Windows.
- `runtime.c`: the `qsort` of 1994, whose order of equal entries the game shows, and two functions with names of their own.

## Why 32-bit, and why not optimised

The game keeps addresses in `int` variables in most of its files, so it has to stay a 32-bit program until those are typed. It is compiled without optimisation and with x87 floating point, as the original was, so that races come out the same. Change either only with a test that compares results.
