/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8b70.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#include "window.h"

extern int main_memory_dc;
extern int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

void show_main_window_area(int x, unsigned int y, unsigned int width, unsigned int height)
{
    HDC dc_8;
    int from_y;
    HWND handle;

    from_y = y;
    handle = windows[0].handle;
    dc_8 = GetDC(handle);
    use_palette(dc_8, palette, 0);
    WinGBitBlt(dc_8, x, y, width, height, main_memory_dc, x, from_y);
    ReleaseDC(handle, dc_8);
}
