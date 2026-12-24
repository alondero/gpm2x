/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f58c0.

#include "window.h"

int find_window(int kind)
{
    int window;

    for (window = 0; window < 7; window = window + 1) {
        if ((windows[window].in_use != 0) &&
            (windows[window].kind == kind)) {
            return window;
        }
    }
    return -1;
}
