# How gpm2x is put together

```
gpm2-decomp ──tools/import_decomp.py──> src/game/        the game, never edited here
                                        src/port/        functions that replace imported ones
                                        src/modern/      records, saves and network of the modern career
                                        src/ui/          the modern interface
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

`src/port/*.c` holds what several replacements share: `shortcuts.c` (keys), `race_pace.c` (steps of the race by the clock), `autosave.c`, `career.c` (the modern career beside the 1996 game), `talk.c` (what was said in contract talks, for the modern interface), `livery.c` (the liveries of the player's own: the paint of every picture of a car, the films of the race messages, the `.liv` files), `livery_editor.c` (the editor panel), `livery_presets.h` (the 40 presets) and `livery_designs.h` (the 15 layouts that are not of 1996). `docs/LIVERY-EDITOR.md` describes the feature for the player, and `src/ui/screens/livery.c` is its screen in the modern interface.

After an import, look at the changes in `src/game/functions/` for every function that has a replacement; the importer lists them.

## src/modern/

The modern career: records with numbers of their own, its saved games and its network protocol, without the game and without Windows. `docs/MODERN.md` has the design and the rules for changes.

## src/ui/

The modern interface (`display.modern_ui`): another view of the page that the game has open. `docs/MODERN-UI.md` describes it and how to add a screen.

## src/platform/

- `main.c`: finds the game folder (command line, `GPM2_FOLDER`, `gpm2x.ini`, the program's folder, the current folder), opens the player's `GPM2.EXE`, then calls the game's own `WinMain`, which `compat.h` renames to `game_main`. `folder.c` tells a game folder or `GPM2.EXE` path on the command line from the save the game loads from there.
- `original.c`: texts, dialogs, menus, icons and one picture from the player's `GPM2.EXE`. `compat.h` sends the calls for resources here.
- `wing.c`: WinG, the drawing library of Windows 3.1, on top of GDI (the drawing functions of Windows).
- `options.c`: the table of all options, from `gpm2x.ini`; `option(OPTION_...)` asks for one. `settings_page.c` shows the table in the look of the game, `options_page.c` with the parts of Windows (`modern_messages=0`). A new option is one line there.
- `view.c`: the window layer. The game draws its page of 640 by 460; the view shows it in any size, turns places of the mouse back, and looks after the race windows. The race shows two small pictures for each car at each step, so `view_blit` composes only the part it is given and the changes of the HUD (`hud_changed_parts`) that touch it. Changes elsewhere wait until the game shows their place, because the page there may be half drawn. A page is only 638 wide, like the inside of the window of 1996; the two columns beside it are black, and `stop_movie` clears them after a film, which fills all 640.
- `hud.c`: draws text, boxes, buttons and the top bar sharply over the page, from a list of what the game drew. It has to know what the game draws over them later: `hud_drawn_on_page` for small pictures and fills, `hud_add_overlay` for a page picture with see-through pixels, such as the shelves of the car parts or the television of the weather report. `load_page_picture` clears the list only for a picture without them.
- `icons.c`: the drawn icons on buttons, in the bar below the menu and in its menus. `icon_art.h` has their shapes, and `icon_pictures.c`, written by `tools/icon_pictures.py`, says by a hash which picture of the original each one replaces. The replacements of `draw_picture`, `draw_shadowed_picture` and `draw_tinted_picture` ask for them through `src/port/button_icons.c`; a picture without an icon, such as that of a mod, is drawn as ever. The symbols in the strip below the track and on the page of two cars are part of the picture of the page (`TRAKBASE.PCX`, `TVSTUDIO.PCX`): `icon_places()` lists where they are, `load_page_picture` looks for them, and `hud.c` covers each with the page from beside it and draws the icon there. The pixels of the page itself stay as they are. `hud.c` shows all icons. The stars of a rating are letters 0x80 to 0x83 of the game's font; with `vector_ui`, `draw_rating` in `button_icons.c` puts drawn stars in their place. `src/port/rating_texts.c` gives each rating a text of its own, because Clang keeps only one copy of equal texts and the game writes the stars over them.
- `messages.c`: what the game says in message boxes. `show_message_window` and `show_message_box` (replaced) pass what only informs to `message_notice`; `compat.h` sends every `MessageBoxA` of the game to `message_MessageBoxA`, which draws the question and waits as Windows does. Both are windows of their own above the race windows. A box with another owner than the main window or a drawn dialog, or before the main window is there, stays one of Windows.
- `dialogs.c`: the dialogs of `GPM2.EXE` in the same look. Their parts stay those of Windows, so the handlers of the game work unchanged; only sizes and painting are new. Handlers that paint a text themselves call `dialog_draw_text` (`notice_dialog`, `modal_message_proc`). `compat.h` sends the file windows of the game to a list of the files in the folder. The darkened page is a window that owns the dialog, or a window manager may put it on top.
- `card.c`: colours, round corners and texts that `messages.c`, `dialogs.c` and `settings_page.c` share.
- `hud.c`: also shows the texts in scalable fonts, whose letters are not as wide as those of the game (`letter_width`). The game goes on laying out its pages with its own widths; what has to stand at a letter does not. The caret of a text field, a click in it (`hud_field_letter_at`) and the line under a hotkey (`draw_label` in `src/port/labels.c`) are given as the number of a letter, and `hud.c` measures its place in the font it draws with.
- `audio.c`: mixes music, films, speech and effects for one sound device.
- `mods.c`: opens the file of a mod in place of the game's. `compat.h` sends `_lopen` here.
- `image.c`: PNG, JPEG, BMP, TGA and GIF pictures in `images`, mods or beside the original, decoded by `third_party/stb_image.h` and mapped to the palette of the game. `load_page_picture`, `load_file` and `load_file_block` in `src/port/functions/` ask it for a picture before the original PCX or EDY path; `wing.c` gives it the current palette. `tools/export_images.py` writes the game's own pictures as PNG in the same layout. `docs/IMAGES.md` describes the folders and the colours.
- `network.c`: DirectPlay on top of sockets. The Master relays between the others, and the game's own network code runs as it was. The serial port still fails.
- `screen.c`: answers like a screen with 256 colours, 20 of them fixed by Windows.
- `runtime.c`: the `qsort` of 1994, whose order of equal entries the game shows, and two functions with names of their own.
- `paint.c`: true colour over the 256 colours of the game. The pixels of a picture of a car are marked as it is drawn and shown in the colours of a table when the window is painted.

## Liveries of the player's own

With the option `livery_editor`, `src/port/livery.c` shows the 13 paint layouts of 1996 in the colours the player chooses. It reads the pictures of the player's game, finds the paint in them and keeps a table of colours for each livery. The window shows that paint in true colour through the paint layer (`src/platform/paint.h`), which watches the framebuffers of the game. With the option off nothing of this runs.

The replacements in `src/port/functions/` tell livery.c what the game draws:

- `draw_picture`, `load_page_picture`: a picture of a car or a scene was drawn;
- `draw_car_on_track`: a car on the track stands for a team;
- `draw_font_letter`, `draw_letter_pixels`, `draw_pixel`, `draw_horizontal_line`, `draw_vertical_line`, `fill_area`, `fill_with_pattern`, `fill_screen`, `recolour_screen`, `shade_area`, `shade_page_area`, `draw_menu_strip`, `clear_screen`: something else was drawn over it, and the marks go;
- `save_screen`, `restore_screen`, `save_or_restore_area`, `restore_area`, `copy_to_saved_screen`: pixels are kept and put back with their marks;
- `open_window`, `destroy_window`, `start_game`: which framebuffers there are;
- `play_movie`, `next_movie_frame`, `paint_movie`, `stop_movie`: the films of the race messages;
- `save_or_load`: the `.liv` file beside a saved game;
- `show_car_colours_panel`: the editor in place of the panel of 1996.

## Why 32-bit, and why not optimised

The game keeps addresses in `int` variables in most of its files, so it has to stay a 32-bit program until those are typed. It is compiled without optimisation and with x87 floating point, as the original was, so that races come out the same. Change either only with a test that compares results.
