/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fcd10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char cycling_colours[];
extern unsigned int palette;

void read_palette_for_cycling(void)
{
    int i;
    PALETTEENTRY entries [256];

    GetPaletteEntries(palette, 0, 0x100, entries);
    for (i = 0; i < 0x100; i = i + 1) {
        (cycling_colours + 2)[i * 4] = entries[i].peRed;
        (cycling_colours + 1)[i * 4] = entries[i].peGreen;
        cycling_colours[i * 4] = entries[i].peBlue;
        (cycling_colours + 3)[i * 4] = 0;
    }
}
