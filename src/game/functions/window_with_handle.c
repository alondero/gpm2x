/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5e30.

#include "window.h"

int window_with_handle(int handle)
{
    int window;

    for (window = 0; window < 7; window = window + 1) {
        if ((windows[window].in_use != 0) &&
            (windows[window].handle == handle)) {
            return window;
        }
    }
    return -1;
}
