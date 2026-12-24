/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5050.

#include "window.h"

int activate_window(int window);

void activate_first_window(void)
{
    int window;

    for (window = 0; window < 7; window = window + 1) {
        if ((windows[window].handle != 0) &&
            (windows[window].in_use != 0)) {
            activate_window(window);
            return;
        }
    }
}
