/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047f2a0.

#include "team.h"

extern int page_choice_1;

int sponsors_free_time(int team)
{
    int i;
    int this_result;
    int unread_8;

    i = 0;
    unread_8 = page_choice_1;
    this_result = 0x64;
    for (; i < 0x1a; i++) {
        this_result -= teams[team].sponsor_time[i][0];
    }
    return this_result;
}
