# The modern interface

With `display.modern_ui=1`, the default, the main window shows an interface of its own instead of the pages of 1996: scalable, in true colour, laid out for wide screens. `display.modern_ui=0` or `original=1` brings the original pages back, and then nothing of `src/ui/` runs.

## How it works

The game goes on opening its pages, and `src/ui/` shows another view of the one that is open.

```
the game: open_page(draw_loans_page, loans_page_action, ...)      unchanged, still draws its 640 by 460 pixels
              │ page_draw says which page it is
stage.c   ────┴──> the screen with game_page == draw_loans_page   lays itself out from the game's records
              ┌───  stage_press(3)                                the player clicked "Repay"
the game: loans_page_action() with active_control = 3             the game's own rule, question and random number
```

So a screen never repeats a rule: it reads records and presses the buttons of the page. A page that has no screen yet is shown as the game drew it, inside the new frame; the interface can grow page by page.

| File | What it is |
|---|---|
| `canvas.c` | drawing: fills, round corners, gradients, images, icons and texts, with smooth edges in any size |
| `kit.c` | the parts: buttons, lists, sliders, text fields, cards, tabs, tooltips, keyboard focus |
| `stage.c` | the main window: finds the screen, passes mouse and keys on, does what the screen asked for |
| `shell.c` | navigation, title bar, the game menu |
| `art.c`, `trackmap.c` | the player's own pictures (portraits, flags, logos, photographs) and the circuits as lines |
| `game.c` | the records of the game, and texts made from them |
| `screens/*.c` | the screens, by subject; each file ends with the list of its own |
| `assets/fonts`, `assets/icons` | Barlow (SIL Open Font License) and Lucide (ISC); `tools/ui_assets.py` packs them into the program |

`view.c` gives the inside of the main window to the stage (`view_set_stage`).

The options and the list of mods (`screens/settings.c`) are an own window of the interface, opened with `stage_show`. Messages, questions and the dialogs of Windows are still drawn by `src/platform/card.c` and its users; `card_look()` gives them the colours of the interface, and `stage_start` its letters, while `modern_ui` is on.

## Writing a screen

1. Find the page: `src/game/functions/draw_<name>_page.c`, the `show_...` that adds its controls, and its handler `<name>_page_action`. The order in which `show_...` adds controls gives their places, from 0; `print` in a tour lists them. The icon bar adds controls as well.
2. Write a function `static void loans(struct area area)` in the file of its subject. It runs twice for each event, without drawing and with it, so it must not change anything: ask with `stage_press`, `stage_press_value`, `stage_press_at`, `stage_press_point` (a handler that looks at the mouse), `stage_text` or `stage_call`. The last wish of an event counts. When one click needs several steps, such as opening a panel and pressing a button in it, `stage_queue_press` and `stage_queue_text` keep them in order and look for each control only when its turn comes. `stage_visit` gives a new number whenever another page or panel opens, for a choice that a screen keeps only while it is open.
3. Add a line to the list at the end of the file: `{draw_loans_page, SCREEN_PAGE, loans, "Bank loan", 29}`. The number is that of `icon_bar_choice`; the navigation marks the page by it.
4. Add the page to a tour in `tests/tours/` and look at the pictures.

What goes where: `SCREEN_PAGE` beside the navigation, `SCREEN_EVENT` for the pages the game shows one after the other, `SCREEN_WHOLE` for a screen without a frame, `SCREEN_PANEL` for a card in front of the page (it calls `ui_modal` itself). In the evening after a race, a `SCREEN_PAGE` also stands in the frame of an event, without the navigation; it then draws its own Continue button (`event_continue`).

Rules of the look:

- Sizes are in units of a design of 1360 by 765. A larger window enlarges it; a wider or higher one has more units. Cut the area with `cut_top`, `cut_left` and so on, and let lists take the rest. A list that can grow goes into `ui_scroll`.
- Say what a thing means for the player, not what the record is called. Whole words, sentence case, no abbreviations of 1996.
- One main button (`BUTTON_MAIN`) on a screen: the step that most players take next.
- The accent is the colour of the player's team. Green, amber and red mean good, careful and bad; purple is only for a fastest time. Never colour alone: add a word or an icon.
- What cannot be used now is dimmed (`ui_button_if`, with `stage_can`) and its tip says why.
- An empty list says so and names the way to fill it (`ui_empty`).

## Pictures of it

`python tools/ui_tour.py tests/tours/desk.txt --output build/tour --size 1920x1080` starts the game without a mouse, goes where the script says and saves PNG files. It also names every text that did not fit. `tests/ui_tour.c` lists the commands. Two tours at the same time need their own `WINEPREFIX` and `GPM2_FOLDER`.
