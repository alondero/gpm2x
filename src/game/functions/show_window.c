/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5610.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern int page_draw;
extern char ui_mode;
int draw_race_page(void);

void show_window(int window)
{
    if ((((window >= 0) && (windows[window].handle != 0)) &&
        (windows[window].in_use != 0)) &&
        ((windows[window].kind != 1 ||
        ((ui_mode == 11 && (page_draw == draw_race_page)))))) {
        ShowWindow(*(HWND *)((int)&windows[window].handle), 5);
    }
}
