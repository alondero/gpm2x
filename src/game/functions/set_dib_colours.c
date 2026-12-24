/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004013c0.

#include <windows.h>

extern int memory_dc;
extern int palette;
extern int __stdcall WinGSetDIBColorTable(int, int, int, void *);

void set_dib_colours(void)
{
    RGBQUAD rgb[256];
    PALETTEENTRY pe[256];
    int i;

    GetPaletteEntries((HPALETTE)palette, 0, 0x100, pe);
    for (i = 0; i < 0x100; i++) {
        rgb[i].rgbRed = pe[i].peRed;
        rgb[i].rgbGreen = pe[i].peGreen;
        rgb[i].rgbBlue = pe[i].peBlue;
        rgb[i].rgbReserved = 0;
    }
    WinGSetDIBColorTable(memory_dc, 0, 0x100, rgb);
}
