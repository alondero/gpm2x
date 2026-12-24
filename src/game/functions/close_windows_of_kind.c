/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f4b70.

#include "window.h"

int close_window(int window);

void close_windows_of_kind(int kind)
{
    int window;

    for (window = 0; window < 7; window = window + 1) {
        if (windows[window].kind == kind) {
            close_window(window);
        }
    }
}
