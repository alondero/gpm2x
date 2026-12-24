/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8ab0.

#include "window_place.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int window_place_count;
extern int memcpy();

int remember_window_place(int kind, int place)
{
    int the_result;
    int i;

    the_result = window_place_count;
    for (i = 0; window_place_count > i; i++) {
        if (window_places[i].kind == kind) {
            the_result = i;
            break;
        }
    }
    window_places[the_result].kind = kind;
    memcpy((int)&window_places[the_result].place, place, 0x10);
    if (window_place_count == the_result) {
        window_place_count++;
        if (window_place_count == 7) {
            window_place_count = 0;
        }
    }
    return the_result;
}
