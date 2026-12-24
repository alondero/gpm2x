/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8570.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#include "window.h"

extern unsigned int memory_dc;
extern unsigned int palette;
extern int current_window;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

void show_whole_window(void)
{
    HWND hWnd;
    RECT the_rect;
    HDC dc;

    if (current_window >= 0) {
        hWnd = *(HWND *)((int)&windows[current_window].handle);
        GetClientRect(hWnd, &the_rect);
        dc = GetDC(hWnd);
        use_palette(dc, palette, 0);
        WinGBitBlt(dc, the_rect.left, the_rect.top, the_rect.right, the_rect.bottom, memory_dc,
            the_rect.left, the_rect.top);
        ReleaseDC(hWnd, dc);
    }
}
