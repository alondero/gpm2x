/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ab760.

#include "team.h"

int count_computer_teams()
{
    int count;
    int i;

    i = 0;
    count = 0;
    for (; i < 13; i++) {
        if (teams[i].control == 0) {
            count++;
        }
    }
    return count;
}
