# Images in common formats

gpm2x can draw the pictures of the game from PNG, JPEG, BMP, TGA and GIF files in folders, instead of only the PCX
pictures and EDY sprite sheets of 1996. The files of the game stay as they are; a common-format file with the name of a
picture takes its place when the game loads it.

The option is `game.image_files` (1 by default). With 0, or with `original=1`, only the original PCX and EDY files
are read.

## Where a picture is looked for

For a PCX picture, such as `MAIN3.PCX`, `DUMGAME.PCX` or `NEWS\DF0.PCX`, the name without its extension is looked
for with `.png`, `.jpg`, `.jpeg`, `.bmp`, `.tga` or `.gif` (in any case). The first place that has one wins:

```
<mod 1>\images\main3.png        (for each mod, in the order of [mods] folders)
<mod 1>\main3.png
<mod 1>\MAIN3.PCX              (a PCX in the mod is the original path)
images\main3.png                 (in the game folder)
MAIN3.PNG                        (beside the original)
```

Subfolders keep their places: `NEWS\DF0.PCX` is `images\news\df0.png` or `news\df0.png`. The names of the
exported files are lower-case, which Windows finds in any case. A common-format file passed with its own name to the
loader is used directly.

For a block of an EDY sprite sheet, such as the driver pictures of `helm1.edy`, the team logos of `compicon.edy` or
the sponsor panels of `spons\visor.edy` (block 3 and block 2 in these examples), the picture is
looked for as `images\helm1\3.png` or `images\spons\visor\2.png` (also in mods, in `<mod>\images\...`
or `<mod>\...`, and beside the sheet). The block number is the one the game passes to `load_file_block`. The known
sheets are:

| Sheet | Blocks | Size of a block |
|---|---|---|
| `helm1.edy` | 78 | 64 by 64 |
| `compicon.edy` | 40 | 32 by 32 |
| `flagpics.edy` | 24 | 64 by 32 |
| `resulcar.edy` | 13 | 128 by 30 |
| `redbloks.edy` | 29 | 33 by 33 |
| `racebutt.edy` | 100 | 20 by 20 |
| `tcars16a.edy`, `tcars16b.edy` | 208 | 8 by 8 |
| `sponpics.edy` | 3 | 16 by 16 |
| `spons\*.edy` | 26 | the size of the block of that sheet |

The sheets of sponsors are `visor`, `chin1`, `topcrsh`, `rearwing`, `car_top1`, `sidecar`, `legs_gen`,
`tleftarm`, `bleftarm`, `shldr`, `brghtarm`, `sidecrsh`, `fwings` and `general`.

A sheet read whole with `load_file` (`compicon.edy`, `flagpics.edy`, `sponpics.edy`, `tcars16a.edy` and the like)
has its blocks replaced after the file is read; if the EDY file is not there at all, the sheet is built from the
pictures that exist (other blocks are empty). The menu strip `mtcstrip.pcx`, which is read whole as a PCX, is rebuilt
from `images\mtcstrip.png`. Other files loaded whole (texts, fonts, data) are not pictures and stay as they are.

A one-byte check for the existence of a page picture, such as the news page's check for `news\df%d.pcx`, finds a
common-format picture in `images` or a mod as well. A picture can therefore exist without its PCX.

## Colours and see-through pixels

The game draws with a palette of 256 colours: indices 10 to 244 belong to the picture, index 0 is see-through in the
operations that skip it, and index 255 is white. A common-format picture is mapped to those indices:

- if the original PCX is there, its size and palette are used; the image is resized to the size of the PCX and each
  opaque pixel takes the nearest colour of that palette. An indexed PNG whose palette matches the PCX keeps its
  palette indices, also where several entries share a colour, such as the black markers of the track pictures. This is
  why an exported PNG of the game's own art comes back pixel for pixel when loaded;
- if the PCX is not there, the picture keeps its own size and, when the picture sets the palette, an adaptive palette
  is made from its colours (indices 10 to 244, and 255 white);
- pixels with alpha below 128 become index 0 (see-through); the others are opaque;
- index 0 of a palette PNG (transparent) maps to 0, so exported pictures keep their see-through areas.

PNG, JPEG, BMP, TGA and GIF are recognised by their contents, not only by their extension. A file that is not a
picture is refused and the original PCX path is used.

## Exporting the game's own pictures

`tools/export_images.py` writes the PCX pictures and the blocks of the known EDY sheets of a game folder as indexed
PNG files, with `tRNS` for index 0 and the game's colours:

```
python tools/export_images.py GPM2_FOLDER
python tools/export_images.py GPM2_FOLDER --what portraits
python tools/export_images.py GPM2_FOLDER --what backgrounds --out SOME\FOLDER
```

By default it writes into `GPM2_FOLDER\images`, which gpm2x reads as replacements for the original files. It skips
the palette carriers `dumgame.pcx` and `dumrace.pcx`. `--what` selects `all` (the default), `pcx`, `edy`,
`portraits` (`news\df*.pcx` and the driver pictures of `helm1.edy`) or `backgrounds` (the other PCX pictures, including
the page backgrounds and the menu strip). `--palette FILE` names a PCX whose palette colours the EDY blocks when no
`dumgame.pcx` is there.

A PNG exported this way is a normal indexed PNG that can be edited in any image program: change pixels and keep the
palette indices, or replace it with any PNG/JPEG/BMP/TGA/GIF of the same size (it is scaled to the original size when
the original PCX is present). The game's original files are not changed and stay out of Git.

Dropping a PNG, JPEG, BMP, TGA or GIF onto the main window also makes it the backdrop, as dropping a PCX did.
