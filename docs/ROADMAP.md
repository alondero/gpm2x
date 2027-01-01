# Roadmap

## What works

Seen on Windows 11 on 2026-12-24, next to the original program with the same clicks:

- The opening film, the title page, the career menu, the difficulty and team pages of Quick Start and the main desk. They look the same as in the original.
- The page for choosing a test circuit, and the way into a race weekend: race announcement, transport, start lights, and the track page of free practice at Melbourne. These were not compared with the original yet.
- The same way from the title page to free practice also works in Wine on Linux (2026-12-25, `docs/CLOUD.md`). There a car left the pits and drove round the track for half a minute.
- Texts, dialogs and icons come from the player's `GPM2.EXE`.
- No 256-colour mode, no CD and no compatibility settings are needed.

Seen in Wine on Linux on 2026-12-26:

- A race weekend through practice, qualifying, warm-up, formation lap, part of the race, the result, the podium and back to the desk with the next race. Each session was watched for a short time and then skipped.
- Saving from the desk, the autosave, and loading it again.
- Two copies in a network game: they find each other, share the saved game, and run free practice and qualifying with the cars at the same places.
- Window sizes, the full screen, race windows, the page of options, the keys and a picture from a mod.

Seen in Wine on Linux on 2026-12-27, with `modern_career=1`: a career saved at the desk, loaded again in a new start, and taken to free practice at Melbourne. `tests/game_test.c modern` plays ten seasons with it.

Seen on Windows 11 on 2026-12-28, with `game.livery_editor=1`, the default: the livery editor with its 40 presets, the export and import of liveries, and the designed liveries on the track, on the grid, in the pictures and films of the race messages and in the pictures of the news. The film of a pit stop was compared with a decode of the film file, picture by picture. `docs/LIVERY-EDITOR.md` tells more.

Seen in Wine on Linux on 2026-12-28, with the drawn icons (`modern_icons`): the main desk and its menus, car internals and externals, the championship pages, e-mail, the pages for the toolbar and the main screen, the sound options, the way to free practice at Melbourne, the strip below the track, the page of two cars with a car on the track, and the stars of the ratings on the pages of the drivers, the chief designer, the fuel and engine contracts, in the list of the recruitment agency and in the driver editor. With `modern_icons=0` the title menu, team page, desk, race announcement and strip below the track are the same to the pixel as before. Still pictures of 1996: the car parts, driver aids and portraits.

Seen in Wine on Linux on 2026-12-28, with `modern_messages`: the question before a test, the list of keys, the notice after saving, and with `original=1` the message box of before. Saving under a new name, loading from the list of files, and the page of options as well; with `modern_messages=0` the dialogs of Windows. The other dialogs of `GPM2.EXE`, those of network games among them, were opened by a test program with made-up contents, not in a network game. Still drawn by Windows: scroll bars, the open list of a drop-down field, and the file window behind "Other folder...".

Seen in Wine on Linux on 2026-12-31, with `modern_ui`, the default: the new interface from the front page through the pages of the team, a whole race weekend, testing, and the pages after a race (`tests/tours/`); the pages of 1996 with `modern_ui=0` and with `original=1`. Still pictures of 1996 inside the new interface: the editor for a game of one's own (teams, drivers, engines, calendar, points), the pages that set up a network game, and the TV coverage list.

Seen on Windows 11 on 2026-12-31: the livery editor in the new interface, from the grid of a new game, in windows of 1920 by 1080, 1280 by 720, 1024 by 768 and 2560 by 1080, the 1280 by 720 and the 2560 by 1080 also at 115% (`tests/tours/livery.txt`, `tests/ui_test.c`).

Seen on Windows 11 on 2027-01-01: the tyres of the cars keep the colours they have in 1996. The teams drew their wheels differently, so the wheels looked like paint that differs from team to team, and the livery editor coloured them with the paint of the car. The wheel of each layout is now taken out of the paint of that layout, in the car from the side and in the cars on the track, so that the paint of a layout is its own. `tests/game_test.c livery` checks that the wheels keep their colours, that the wheel of one team is not the paint of another and that the paint of 1996 that is not a wheel is still paint, and the pictures of `tests/tours/livery.txt` show it.

**Not tried yet**: the new interface on Windows beyond the livery editor, a driver signed or a facility sold in it and then checked in the records, gpm2x with these options on Windows, anything one can hear, a network race to its end or over the internet, films later in the game other than the one of a pit stop, the end of a season on the pages (`tests/game_test.c` plays seasons without them), and a saved game that goes to the original and back.

## Next

1. **Windows.** Version `9c7daf2` built with Visual C++ 19.28 and passed all tests there. Still open: play with sound and on a high-DPI screen.
2. **Compare results, not pictures.** Start both programs with the same random seed, run the same race and compare the cars at the end of each lap. This is the test that allows any later change to optimisation, floating point or types. `tests/game_test.c` already keeps the port the same as itself: a race that the computer plays out and three seasons, from fixed seeds. Still open are the comparison with the original and the race that runs lap by lap, which needs the track files.
3. **Saved games of the original.** One has to go from the original to the port and back.
4. **One declaration for each variable.** Files of the game declare the same variable with different types. One header with one type each, first in gpm2-decomp, then lets the compiler find mistakes.
5. **Network games**: a whole race, a player who leaves in the middle, and checks on what arrives from other computers.
6. **Mods**: they can be chosen and ordered in the options; next a format with a description of each (#37), and texts from files.
7. **The modern career** (`docs/MODERN.md`, issue #14). The records, the saves and the network protocol are there. Next, longer careers and history (#8) take over the season. Still open: the pages of a network game use the protocol of 1996, not `src/modern/session.c`.
8. **The new interface** (`docs/MODERN-UI.md`, issue #38): the pages that are still pictures of 1996, and help of its own in place of WinHelp.
9. **Other systems and 64 bits (native Linux, macOS, Android).** Addresses have to leave the `int` variables first (in `gpm2-decomp`), and `src/game/variables.asm` needs a portable C layout so 64-bit x86 and ARM64 builds work. Then the platform layer in `src/platform/` can move to a cross-platform library such as SDL (`src/modern/` is already portable 64-bit C99 with no Windows dependencies).

## Kinds of mistakes to expect

Each of these was found once while the port learned to start. The exact C is right for the compiler of 1994, and the current one differs in these ways:

| Kind | Example | How it is caught now |
|---|---|---|
| no return value | `newest_part` never ended a loop of its caller | the compiler refuses it (4715, 4716) |
| a local without a value | `race_strength` | the compiler refuses it (4700) |
| a function that returns nothing, but whose result is used | `draw_panel_text` | all 12 are replaced; a scan of the sources found them |
| packing of structures | tables overwrote their neighbours | `tests/layout_test.c` |
| separate locals used as one record | `set_system_colours` | `tools/match_reach.py` in gpm2-decomp |
| equal entries in a sort | `qsort` | `tests/platform_test.c` |
| an answer of Windows that changed | 20 fixed colours | `tests/platform_test.c`, `tests/functions_test.c` |
| variables with a starting value that are used past their end | none seen yet | open: their distance is not kept, only that of the empty ones |
