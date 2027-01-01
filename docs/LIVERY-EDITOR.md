# Livery editor

With `game.livery_editor=1`, the default, **Select Car Colours** on the page of a new game opens the livery editor. With the modern interface on, it is a screen of the new interface, described below; with `display.modern_ui=0` it is the panel in the style of 1996. The panel of 1996, which swaps the 13 liveries between the teams, is shown instead when the option is off or the pictures of the game cannot be read.

## The editor

- **Teams.** The 13 teams of the new game are listed at the left, each with its car as the track shows it. Click a team to design its car.
- **Presets.** Below the teams are liveries of the seasons since 1996, five to a page; the arrows turn the pages. A click gives the chosen team that livery.
- **Views.** The car from above and from the side, the helmet of the team's drivers, and the car on the track in its 16 headings.
- **Layout.** The arrows under the car from above change the shape of the paint: the 13 layouts of 1996, whose paint is that of the pictures of a livery, and the 15 designs below, which are drawn over the pictures of the team's own livery. A team that takes a layout of 1996 from another team gives it its own in exchange; a design takes nobody's.
- **Paint.** A layout has up to eight groups of paint colours, the largest first. The chips show them; click one to choose which part of the car you colour. The line below says how much of the car it covers.
- **Colours.** Click one of the 256 colours of the game's pictures, or any colour: the strip chooses the hue, the square beside it the strength and the brightness.
- **Reset** gives the layout its colours of 1996 back, and a design the colours it comes with. **Export** writes the livery of the chosen team to a `.liv` file, **Import** reads one. **OK** keeps the liveries, **Cancel** puts back what was there when the editor opened.

R, E and I are the keys for Reset, Export and Import, Ctrl+Enter for OK and Ctrl+Esc for Cancel.

A preset is a layout in the colours of a real car: a layout of 1996 with its paint groups recoloured, or one of the designs with the colours of the real car. The 40 of them were put together from memory of the seasons, so they are near the real ones, and they carry no sponsors:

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

## The designs

A design is a shape of paint that the pictures of 1996 do not have. It is drawn over the pictures of the team's own livery, which keeps the shading, the tyres and the shadows, and it is had in any colours. There are 15 of them, in `src/port/livery_designs.h`:

| Design | What it colours besides the body |
|---|---|
| Plain | nothing: one colour over the whole car |
| Wings | the front wing and the rear wing |
| Nose and wings | the nose, the front wing and the rear wing |
| Nose | the nose alone |
| Spine stripe | a stripe along the spine, from the rear wing to the nose tip |
| Sidepods | the sidepods |
| Sweep | a band that runs from the rear of the spine to the front corners |
| Two-tone | the front half of the car |
| Engine cover | the engine cover |
| Stripes | two stripes along the body |
| Lower body | the lower body, out to the edges |
| Airbox and wings | the airbox and both wings |
| Wings apart | the front wing and the rear wing, each in a colour of its own |
| Nose & wings apart | the nose and the front wing in one colour, the rear wing in another |
| Nose and airbox | the nose and the airbox |

A design shows in every picture of the car: from above and from the side, on the track in its 16 headings, on the helmet, on the suit of the driver, in the pictures of the race messages and the news, and in their films. A scene shows the car small and at an angle, where no part can be told from another; there a design gives each group of 1996 one of its own groups.

## In the modern interface

With `display.modern_ui=1`, the default, the editor is a screen of the new interface (`src/ui/screens/livery.c`) in place of the panel in the style of 1996. It shows the same records in three cards:

- **Teams** at the left: the 13 teams, each with its car as the track shows it, and a mark when it has colours of its own.
- **Paint** in the middle: the groups of paint of the layout as chips, the 256 colours of the game's pictures, the square and the strip of hues for any colour, the numbers of the colour chosen, and Reset, Export and Import.
- The car of the chosen team at the right, in true colour: from above, from the side, the helmet, and its 16 headings on the track. Below them are two tabs. **Liveries** lists the 40 liveries of the seasons since 1996, **Layouts** the 13 layouts of 1996 and the 15 designs, with the one the team drives marked.

**Done** keeps the liveries and **Cancel** puts back what was there when the editor opened. R, E and I are the keys for Reset, Export and Import, Enter for Done and Esc for Cancel.

A livery or a layout is chosen as in 1996: the panel's page of liveries is turned to the one that holds the livery and its row is pressed, and the panel's arrows for the layout are pressed as often as the chosen layout is away. Stepping over a layout of 1996 on the way exchanges liveries between the teams, as the arrows of the panel do.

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
design 3
colour 51,103,171 0,40,140
```

`name` is optional. `livery` says which of the 13 liveries the pictures come from. A `design` line, which a file of an earlier version does not have, names the design (0 to 14) that is drawn over them; without it the livery has its layout of 1996. A `design` line that names no design leaves the livery at its layout of 1996, and the colour lines after it are not taken. Every `colour` line gives the colour a group of paint had and the colour it has now; a group that still has its colour is left out. Import takes the first livery of the file and gives the chosen team that livery, with its design.

## Saved games

A saved game keeps its liveries in a file of the same name beside it, with `.liv` in place of `.gps`; the autosaves have one too. Loading a saved game without that file, or with a file that holds no livery, shows the colours of 1996. A network game does not share liveries, and a saved game of the original `GPM2.EXE` does not know them.

## How it works

The game draws into framebuffers of one byte a pixel, and every picture of a car takes its colours from the same 256. The paint layer (`src/platform/paint.h`) marks the pixels of such a picture as it is drawn and shows them in the colours of the livery when the window is painted, in true colour.

The paint of a picture is found from the pictures of the player's own game, with no data of gpm2x: where the 13 liveries of 1996 differ, and in a scene, a car in front of a track or a crowd, where they differ a lot. The paint of the car from above falls into the groups of like colours that the editor shows. Each colour of a group is drawn as bright or as dark as it was beside the colour of 1996. In a scene, which takes every colour of the palette for one of a group, a colour is drawn no darker and no brighter than the paint of that group is in 1996: the highlight of a photograph or the white of a sponsor would else be drawn as white or as black, whatever colour the player chose, and the car of a scene was covered in specks.

The teams drew their wheels differently, so the wheels look like paint that differs from team to team; but a wheel is not paint. The wheel of each layout is taken out of the paint of that layout, so that the paint of a layout is its own and the paint of one team is not held back by the wheel of another; and the paint of 1996 that is not a wheel is still paint. The colours of the tyre of the game are the only ones gpm2x knows: the seven of the rubber and the two of the mark of its maker in yellow. In the pictures of the track the tyre is the only pixel of the rubber; in the car from the side the rim of the wheel is the hole that the rubber holds, so the wheel is found by the rim, by the rubber and the mark of the tyre about it, and by what the tyre holds inside the rim, which is where the teams left the gaps of their drawing. A tyre keeps the colours it has in 1996.

A design is rules, not pictures. Each of them says in a few rules which group a point of the paint belongs to, by where it lies on the car: `u` runs along the car, from 0 at the rear wing to 1 at the nose tip, and `w` across it, from 0 at the spine to 1 at the outer edge, which in the side view is from the top of the car to the floor. livery.c takes the frame of every picture from its own paint, so that a design holds for any pictures of the game, and gives every group a context of its own: each colour of the palette takes the colour of its group, as bright or as dark as it was beside the colour of 1996 it belongs to. The frames of the sprites of the track come from the way their 16 headings look, which the course of a track gives as 90 degrees plus 22.5 degrees a heading.

The films of the race messages have a palette of their own. `src/port/livery.c` decodes the film of the race message beside the same film with another livery on the car, as the game does, and marks the pixels that differ in colour. Each colour of the film's palette belongs to the group whose colour of 1996 is nearest and is shown as bright or as dark as it was beside it. A film that shows no livery of the player is played as it is, and so is one whose frames gpm2x does not decode to the picture the game drew.

The screen of the modern interface is another view of the panel and keeps no rule of its own: it reads which team, layout, group and hue the panel has, and presses the panel's controls, the colours at the places of the screen of 1996 where the panel looks for the mouse. Its pictures come from `livery_view_pixels`, every pixel of 1996 a whole number of pixels of the window. `tests/ui_test.c` drives the screen without a window, and `tests/tours/livery.txt` goes through it in the game.

`tests/game_test.c livery` checks the pictures, the scenes and the films against the drawing of the game itself, and `tests/platform_test.c` the paint layer.
