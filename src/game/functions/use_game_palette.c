/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00402e20.

#include <windows.h>

extern char game_colours[];
extern int palette;
int set_system_colours();

void use_game_palette(void)
{
    int d;
    PALETTEENTRY pe[256];

    for (d = 0; d < 0x100; d++) {
        pe[d].peGreen = 0;
        pe[d].peRed = pe[d].peGreen;
        pe[d].peBlue = pe[d].peRed;
        pe[d].peFlags = 0;
    }
    for (d = 0xa; d < 0xf6; d++) {
        pe[d].peBlue = (unsigned char)(game_colours[d * 3] << 2);
        pe[d].peGreen = (unsigned char)(game_colours[d * 3 + 1] << 2);
        pe[d].peRed = (unsigned char)(game_colours[d * 3 + 2] << 2);
    }
    if (palette != 0) {
        DeleteObject((HPALETTE)palette);
    }
    palette = set_system_colours(pe, 0x100);
}
