/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00402d00.

#include <windows.h>

extern int palette;
extern int test_palette_kind;
int set_system_colours();

void use_test_palette(void)
{
    int d;
    PALETTEENTRY pe[256];

    for (d = 0; d < 0x100; d++) {
        pe[d].peGreen = 0;
        pe[d].peRed = pe[d].peGreen;
        pe[d].peBlue = pe[d].peRed;
        switch (test_palette_kind) {
        case 0:
            pe[d].peBlue = (unsigned char)d;
            break;
        case 1:
            pe[d].peGreen = (unsigned char)d;
            break;
        case 2:
            pe[d].peRed = (unsigned char)d;
            break;
        }
        pe[d].peFlags = 0;
    }
    if (palette != 0) {
        DeleteObject((HPALETTE)palette);
    }
    palette = set_system_colours(pe, 0x100);
}
