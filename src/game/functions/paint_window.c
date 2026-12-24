/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f60b0.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#define WinGStretchBlt WinGStretchBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#undef WinGStretchBlt
#include "window.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern unsigned int memory_dc;
extern unsigned int palette;
extern unsigned int current_window;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int push_window(int window);
int pop_window(void);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

void paint_window(int window, int x, int y, int width, int height, unsigned char flags)
{
    RECT the_rc;
    RECT rect_2;
    unsigned int flag_k;
    int offset_y;
    HDC dc_2;

    offset_y = 0;
    flag_k = 1;
    if (((0 <= window) && (windows[window].handle != 0)) &&
        (windows[window].in_use != 0)) {
        if (window == current_window) {
            flag_k = 0;
        }
        if (flag_k != 0) {
            push_window(window);
        }
        GetClientRect(*(HWND *)((int)&windows[window].handle), &rect_2);
        the_rc = rect_2;
        dc_2 = GetDC(*(HWND *)((int)&windows[window].handle));
        if ((flags & 4) == 4) {
        }
        else {
            rect_2.left = rect_2.left < x ? rect_2.left : x;
            rect_2.top = rect_2.top < y ? rect_2.top : y;
            rect_2.right = rect_2.right - rect_2.left;
            rect_2.bottom = rect_2.bottom - rect_2.top;
            rect_2.right = rect_2.right < width ? rect_2.right : width;
            rect_2.bottom = rect_2.bottom < height ? rect_2.bottom : height;
        }
        if ((flags & 1) == 1) {
            offset_y = 0x1cc;
        }
        if (0x5af < rect_2.bottom + offset_y) {
            rect_2.bottom = 0x5af - offset_y;
        }
        use_palette(dc_2, palette, 0);
        if ((flags & 2) == 2) {
            WinGStretchBlt(dc_2, rect_2.left, rect_2.top, rect_2.right, rect_2.bottom, memory_dc
                , x, y, width, height);
        }
        else {
            WinGBitBlt(dc_2, rect_2.left, rect_2.top, rect_2.right, rect_2.bottom, memory_dc,
                x, offset_y + y);
        }
        ReleaseDC(*(HWND *)((int)&windows[window].handle), dc_2);
        if (flag_k != 0) {
            pop_window();
        }
    }
}
