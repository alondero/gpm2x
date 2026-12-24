/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00408740.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background)
{
    HPALETTE ho;

    if ((new_palette != (HPALETTE)0x0) && (dc != (HDC)0x0)) {
        ho = SelectPalette(dc, new_palette, background);
        if (ho != new_palette) {
            DeleteObject(ho);
        }
        return RealizePalette(dc);
    }
    return 0;
}
