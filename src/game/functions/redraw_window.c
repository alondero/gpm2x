/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5770.

#include "window.h"

int redraw_current_window(void);
int push_window(int window);
int pop_window(void);

void redraw_window(int window)
{
    int flag;

    flag = 1;
    if (((0 <= window) && (windows[window].handle != 0)) &&
        (windows[window].in_use != 0)) {
        if (push_window(window) == -1) {
            flag = 0;
        }
        redraw_current_window();
        if (flag != 0) {
            pop_window();
        }
    }
}
