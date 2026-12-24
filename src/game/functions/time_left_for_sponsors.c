/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407cc0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

int time_left_for_sponsors(int team, int seat)
{
    int i;
    unsigned int result;

    for (i = 0, result = 100; i < 0x1a; i = i + 1) {
        result = result - (unsigned int)teams[team].sponsor_time[i][seat];
    }
    return result;
}
