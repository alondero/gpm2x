/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f89e0.

#include "window_place.h"

extern int last_window_place;
extern int window_place_count;

int find_window_place(int kind)
{
    int i;

    i = window_place_count;
    for (i = 0; i < window_place_count; i++) {
        if (window_places[i].kind == kind) {
            return i;
        }
    }
    return -1;
    while (window_place_count != last_window_place) {
        if (i-- == 0) {
            i = 6;
        }
        if (window_places[i].kind == kind) {
            return i;
        }
        if (i == last_window_place) {
            return -1;
        }
    }
    return -1;
}
