# Livery editor

With `game.livery_editor=1`, the default, **Select Car Colours** on the page of a new game opens the livery editor. The panel of 1996, which swaps the 13 liveries between the teams, is shown instead when the option is off or the pictures of the game cannot be read.

## The editor

- **Teams.** The 13 teams of the new game are listed at the left, each with its car as the track shows it. Click a team to design its car.
- **Presets.** Below the teams are liveries of the seasons since 1996, five to a page; the arrows turn the pages. A click gives the chosen team that livery.
- **Views.** The car from above and from the side, the helmet of the team's drivers, and the car on the track in its 16 headings.
- **Layout.** The arrows under the car from above change the shape of the paint. There are 13 layouts, the ones of 1996. A team that takes the layout of another team gives it its own in exchange.
- **Paint.** A layout has up to eight groups of paint colours, the largest first. The chips show them; click one to choose which part of the car you colour. The line below says how much of the car it covers.
- **Colours.** Click one of the 256 colours of the game's pictures, or any colour: the strip chooses the hue, the square beside it the strength and the brightness.
- **Reset** gives the layout its colours of 1996 back. **Export** writes the livery of the chosen team to a `.liv` file, **Import** reads one. **OK** keeps the liveries, **Cancel** puts back what was there when the editor opened.

R, E and I are the keys for Reset, Export and Import, Ctrl+Enter for OK and Ctrl+Esc for Cancel.

A preset is a layout of 1996 in the colours of a real car. The 40 of them were put together from memory of the seasons, so they are near the real ones, and they carry no sponsors:

| Year | Liveries |
|---|---|
| 1997 | Williams FW19, Jordan 197 |
| 1998 | McLaren MP4/13, Benetton B198, Prost AP01, Stewart SF2, Tyrrell 026 |
| 1999 | Jordan 199 |
| 2000 | Arrows A21 |
| 2002 | Minardi PS02, Jaguar R3 |
| 2004 | BAR 006, Ferrari F2004 |
| 2005 | Renault R25, Toyota TF105, Red Bull RB1 |
| 2007 | McLaren MP4/22, Spyker F8-VII |
| 2009 | Brawn BGP 001, Red Bull RB5, Force India VJM02 |
| 2011 | Renault R31 |
| 2012 | Lotus E20 |
| 2014 | Williams FW36 |
| 2016 | Haas VF-16 |
| 2017 | Force India VJM10 |
| 2019 | Ferrari SF90, Haas VF-19 |
| 2020 | Mercedes W11, Racing Point RP20, AlphaTauri AT01, McLaren MCL35 |
| 2021 | Mercedes W12 |
| 2022 | Aston Martin AMR22, Alpine A522, Alfa Romeo C42 |
| 2023 | Williams FW45 |
| 2024 | Sauber C44, VCARB 01, McLaren MCL39 |

## In the game

The liveries of all 13 teams show wherever the game draws a car of a team:

- on the track, in both sizes of the car's picture;
- the car from above, the car from the side on the grid and the result pages, the parts of a damaged car and the suit of the driver;
- the helmets of the drivers;
- the pictures and the films of the race messages;
- the pictures of the news.

Tyres and shadows stay as they are, and so do the pages whose backdrop is one fixed photograph, such as the transport page and the start of a race.

## Sharing a livery

A `.liv` file is text:

```
gpm2x-livery 1
name Williams FW19
livery 1
colour 51,103,171 0,40,140
```

`name` is optional. `livery` says which of the 13 layouts it is. Every `colour` line gives the colour a group of paint had in 1996 and the colour it has now; a group that still has its colour of 1996 is left out. Import takes the first livery of the file and gives the chosen team its layout.

## Saved games

A saved game keeps its liveries in a file of the same name beside it, with `.liv` in place of `.gps`; the autosaves have one too. Loading a saved game without that file, or with a file that holds no livery, shows the colours of 1996. A network game does not share liveries, and a saved game of the original `GPM2.EXE` does not know them.

## How it works

The game draws into framebuffers of one byte a pixel, and every picture of a car takes its colours from the same 256. The paint layer (`src/platform/paint.h`) marks the pixels of such a picture as it is drawn and shows them in the colours of the livery when the window is painted, in true colour.

The paint of a picture is found from the pictures of the player's own game, with no data of gpm2x: where the 13 liveries of 1996 differ, and in a scene, a car in front of a track or a crowd, where they differ a lot. The paint of the car from above falls into the groups of like colours that the editor shows. Each colour of a group is drawn as bright or as dark as it was beside the colour of 1996.

The films of the race messages have a palette of their own. `src/port/livery.c` decodes the film of the race message beside the same film with another livery on the car, as the game does, and marks the pixels that differ in colour. Each colour of the film's palette belongs to the group whose colour of 1996 is nearest and is shown as bright or as dark as it was beside it. A film that shows no livery of the player is played as it is, and so is one whose frames gpm2x does not decode to the picture the game drew.

`tests/game_test.c livery` checks the pictures, the scenes and the films against the drawing of the game itself, and `tests/platform_test.c` the paint layer.
