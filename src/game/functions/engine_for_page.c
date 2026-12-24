/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f16f0.

#include "team.h"

extern short page_context;
extern short race_index;

int engine_for_page(int team)
{
    int result;

    if (((int)(short)page_context == 10) && ((int)(short)race_index == 0)) {
        if ((int)teams[team].engine_seasons > 1) {
            result = (unsigned int)teams[team].engine;
        }
        else {
            result = (unsigned int)teams[team].engine_races_left;
        }
    }
    else {
        result = (unsigned int)teams[team].engine;
    }
    return result;
}
