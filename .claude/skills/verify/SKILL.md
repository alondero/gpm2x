---
name: verify
description: Prove that a change to gpm2x works, beyond compiling. Use before committing or handing over any change to src/, tests/, tools/ or CMakeLists.txt, and when asked whether something works.
---

# Verify a change to gpm2x

1. Run `python3 tools/build.py --test` (`python` on Windows). If it names missing tools, run the command it gives.
2. Ask which test would fail if the change were wrong. If none would, add one:
   - Game rules, money, staff, races, seasons, saving: `tests/game_test.c`. It links the whole game, so it can call any function and set any variable.
   - Screens of the modern interface: `tests/ui_test.c` lays out every screen in several sizes; it fails when a text does not fit, or when a screen changes the game by looking at it.
   - Windows, drawing, sorting: `tests/platform_test.c`. Sizes of tables: `tests/layout_test.c`. Tools: `tests/test_*.py`.
3. See that test fail: undo or break the changed line, run step 1, put the line back, run step 1 again.
4. For a change to starting, windows, drawing, pages or the track, operate the real game as below and look at the pictures. Without the player's files, `python3 tools/run_game.py 4` still shows that the program starts.

## Look at the modern interface

`python3 tools/ui_tour.py tests/tours/desk.txt --size 1920x1080` goes through the pages without a mouse and saves pictures in `build/tour`; `tests/tours/` has more ways, and `tests/ui_tour.c` lists the commands. It needs `GPM2_FOLDER`. The section below is about the pages of 1996, which the modern interface replaces unless `display.modern_ui=0`.

## Operate the real game

Set `GPM2_FOLDER` to a throwaway copy of the player's files, never to the originals: the game saves there. `docs/CLOUD.md` says how to make the copy in a cloud session.

This goes from the title page through Quick Start to free practice at Melbourne and starts the session, in 40 seconds:

```bash
python3 tools/run_game.py 10.5,13,15,17,19,21,23,25,27,40 --output build/shots \
    --do 3:click:300,200 --do 5:click:300,200 --do 7:click:300,200 --do 9:click:300,200 \
    --do 11.5:click:300,200 --do 13.5:click:100,128 --do 15.5:click:600,425 --do 17.5:click:600,425 \
    --do 19.5:click:595,300 --do 21.5:click:600,425 --do 23.5:click:600,425 --do 25.5:click:600,425 \
    --do 27.5:click:595,443 --option display.modern_ui=0
```

| Picture | Shows | The click after it |
|---|---|---|
| 10.5 | title page; four clicks skipped the logos, the film and the credits | anywhere |
| 13 | career options | Quick Start |
| 15 | difficulty | OK |
| 17 | team | OK |
| 19 | main desk, "Next Race: Melbourne" | Race |
| 21 | race announcement | OK |
| 23 | transport | OK |
| 25 | start lights, "Melbourne Free Practice" | OK |
| 27 | the track, no car yet | the three lights at the lower right |
| 40 | a small blue car on the circuit | |

The game runs with the default options, but for a window of the original size. `--option display.scale=200` sets one, `--screen 1600x1200` makes the screen larger, `--desktop` adds a window manager (package `openbox`), which dragging and the focus of race windows need, and `--option gpm2x.original=1` must look and behave as in 1996.

Look at every picture: exit code 0 only says that the game did not end. Places are inside the window of 640 by 460, and `--do 5:key:13` presses a key. On Linux a picture shows the whole screen of 1024 by 768, with the window at 195,148; `convert 27.png -crop 640x460+195+148 +repage track.png` cuts it out.

Pictures show original artwork. Keep them and the copy of the game under `build/`, which Git ignores, or outside the repository.

## When a digest in game_test differs

The race and the seasons are compared with digests from a fixed random seed. The first table that differs shows where to look; a different "next random number" means that the game rolled more or fewer numbers.

If the change was not meant to alter results, it is a mistake: fix the change, not the digest. If it was, first check that the original behaviour is still there with the option off (`AGENTS.md`), then update the digests and give the reason in the commit.

## Traps

- A test that runs into its time limit usually waits for a message box. The game shows one when a team belongs to a player (`teams[i].control == 1`).
- On Linux, clicks count from the newest window. While a notice is on the screen (`display.modern_messages`), that is the notice, so wait until it has gone. A question covers the inside of the main window exactly.
- Places for clicks count from the first window called Grand Prix Manager 2. In a network game the chat window has that name as well.
- The buttons beside the telephone on the track change with `=`; keys 1 to 5 press those on show.
- `cars` is a pointer that `allocate_race` fills; texts are empty without `GPM2.EXE`.
- One page behind in the pictures? A click came while a page was still fading and was spent on the page before. The title page also leaves by itself after 7 seconds. Move the times apart; the game is not at fault.
- Speckled blue on the car of the main desk is in the original picture `MAIN3.PCX`.

## Report

Say what you ran, which test covers the change and that you saw it fail. Name what stays unproven: on Linux the build with Visual C++ and all sound (a cloud session has no sound card), and without the player's files every page and the race view.
