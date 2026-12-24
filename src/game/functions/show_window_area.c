/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8630.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#include "window.h"

extern int memory_dc;
extern int palette;
extern int current_window;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

void show_window_area(int x, unsigned int y, unsigned int width, unsigned int height)
{
    int dc;
    int handle;
    int the_y;

    the_y = y;
    if (current_window >= 0) {
        handle = *(HWND *)((int)&windows[current_window].handle);
        dc = GetDC(handle);
        use_palette(dc, palette, 0);
        WinGBitBlt(dc, x, y, width, height, memory_dc, x, the_y);
        ReleaseDC(handle, dc);
    }
}
