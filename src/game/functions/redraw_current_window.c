/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5ec0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

typedef int code();

extern int (*window_draw_calls[])();
extern int window_handle;
extern int current_window;
int show_page(unsigned int flags);
int paint_window(int window, int x, int y, int width, int height, unsigned char flags);

void redraw_current_window(void)
{
    RECT rect;

    GetClientRect(window_handle, &rect);
    if ((windows[current_window].flags & 4) == 4) {
        show_page(0);
    }
    else {
        if ((windows[current_window].flags & 1) == 1) {
            if (window_draw_calls[current_window] != 0) {
                window_draw_calls[current_window]();
            }
            if ((windows[current_window].flags & 8) == 8) {
                paint_window(current_window, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
                    0);
            }
        }
        else {
            paint_window(current_window, 0, 0, rect.right - rect.left, rect.bottom - rect.top, 0)
                ;
        }
    }
}
