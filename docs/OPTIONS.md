# Options

Press **F10** in the game for the page with all options. gpm2x keeps them in `gpm2x.ini` beside `gpm2x.exe`; the environment variable `GPM2X_INI` can name another file. A name without a folder is in the folder that the game is started from.

To play exactly as in 1996, switch on **Play exactly as in 1996** (`original=1`). It counts from the next start and turns every other option off, F10 included. What you chose stays in `gpm2x.ini`; to get it back, set `original=0` there.

The options marked with a star on the page count from the next start. Until then the game goes on with the old choice.

No option changes the rules of the game or its random numbers.

| Section | Key | Default | What it does |
|---|---|---|---|
| `gpm2x` | `folder` | | the folder with your copy of the game; the command line (`gpm2x.exe C:\GPM2`) takes precedence |
| `gpm2x` | `original` | 0 | 1 turns all options off (after a new start) |
| `display` | `scale` | 0 | size of the window in percent: 0 fits the screen, 100 is the original |
| `display` | `resize` | 1 | resize the window by its edges; the picture keeps its shape |
| `display` | `full_screen` | 0 | full screen without a frame |
| `display` | `smooth` | 1 | smooth pixels when the size is not a whole number |
| `display` | `sharp_screen` | 1 | draw in real pixels when Windows enlarges programs (after a new start) |
| `display` | `mini_windows` | 1 | the windows of the race grow with the main one and can be resized |
| `display` | `snap` | 1 | windows of the race stick to edges; hold Shift to prevent it |
| `display` | `remember_places` | 1 | windows open where you left them; window and full screen each have their own places |
| `display` | `message_scale` | 0 | size of the messages, notices and questions in percent: 0 follows the window |
| `display` | `modern_ui` | 1 | the new interface (`docs/MODERN-UI.md`): a desk with navigation, start flow and pages laid out anew for any window; pages that have none yet appear in it as they were. 0 brings back the pages of 1996, with the options below |
| `display` | `ui_scale` | 100 | size of texts and buttons of the new interface in percent, 80 to 115 |
| `display` | `modern_hud` | 1 | reactive full-width HD top bar and dropdown menus |
| `display` | `modern_fonts` | 1 | modern scalable TrueType fonts matching the game's motorsport style |
| `display` | `vector_ui` | 1 | vectorised HD translucent glass buttons, panels, boxes, text fields and stat bars, and sharp stars for the ratings |
| `display` | `modern_icons` | 1 | the gold icons, the bar below the menu, the strip below the track and the weather redrawn as sharp shapes at any size; needs `vector_ui`. A picture that a mod changed stays as the mod has it |
| `display` | `modern_messages` | 1 | what only informs is a notice at the upper right that goes by itself (a click closes it, the mouse on it keeps it); a question is a card on the darkened page (Enter, Escape, Tab, or the first letter of an answer). Amounts and names, saved games (newest first), network games and the options have the same look; **Other folder...** in the list of saved games opens the file window of Windows. 0 brings back the boxes and dialogs of Windows |
| `game` | `skip_quit_question` | 0 | quit without being asked |
| `game` | `shortcuts` | 1 | the keys below |
| `game` | `smooth_race` | 1 | the cars move more often in smaller steps, at the same speed |
| `game` | `pit_board_pause` | 0 | 1 stops the race each time the watched car passes its pit board, as in 1996. With 0 the new interface shows the board in a corner while the race goes on. The pages of 1996 (`modern_ui` 0) and network games always stop. The switch in the orders of a driver turns the board of that car off |
| `game` | `autosave` | 3 | save at each race announcement as `SaveGame\Auto1.gps` (newest) to `Auto3.gps`; 0 to 10 |
| `game` | `modern_career` | 0 | keep a career with full history beside the game, and save it in a format of gpm2x that `GPM2.EXE` cannot load (`docs/MODERN.md`) |
| `game` | `livery_editor` | 1 | design the liveries of the teams in an editor with 40 presets of the seasons since 1996, and show them in the game (`docs/LIVERY-EDITOR.md`) |
| `game` | `image_files` | 1 | PNG, JPEG, BMP, TGA and GIF pictures in `images` and in mods take the place of PCX pictures and EDY sprite blocks (`docs/IMAGES.md`) |
| `sound` | `mixer` | 1 | play music, effects and speech at the same time (after a new start) |
| `sound` | `music`, `effects`, `speech` | 100 | volumes from 0 to 100 |
| `network` | `sockets` | 1 | network games over TCP/IP (after a new start) |
| `network` | `port` | 47630 | port of network games |
| `network` | `hosts` | | addresses to look for games at, such as `192.168.1.20,example.org:47630`, besides the local network |
| `mods` | `folders` | | folders inside `mods`, such as `season97,sounds`; the first one that has a file wins |

## Keys

F1 shows this list in the game.

| Key | What it does |
|---|---|
| F10 | options |
| F11, Alt+Enter | full screen |
| Ctrl+1 to Ctrl+4 | window 1 to 4 times as large as the original |
| Ctrl+S, Ctrl+O | save, open a saved game (at your desk) |
| Pause | stop the race and go on, as Enter does |
| F | fast forward on the track; the title of the window shows it, and each session starts without it |

The game's own keys on the track stay: Enter, Left and Right, Space, P, O, W, =, 1 to 5, Escape.

## Mods

In the modern interface, **Mods** on the front page, or the last tab of the options, lists the folders, turns them on and off and changes their order, from the next start. At most eight can be on.

A mod is a folder in `mods` of the game folder. Its files take the place of those with the same name and subfolder:

```
GPM2\mods\season97\DEFAULTS.GPS
GPM2\mods\season97\CARS\...
```

```ini
[mods]
folders=season97
```

Nothing in the game folder is overwritten. Texts and dialogs are inside `GPM2.EXE` and cannot be replaced this way. Pictures in a mod can also be common-format images in `images` inside the mod (`docs/IMAGES.md`).

## Network games

All players need gpm2x and the same game files. Career options → Link Play → TCP/IP; one player is Master, the others are Slaves. Games in the local network are found by themselves. Over the internet the Master opens TCP port 47630, and the others put the Master's address into `hosts`.

The game trusts what the other computers send, as in 1996, and nothing is encrypted. Play only with people you know. Pause and fast forward are off, and saves of different versions do not mix.
