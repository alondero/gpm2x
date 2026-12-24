/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f0df0.

#include "team.h"

int count_tyre_teams(unsigned char tyre_supplier)
{
    int team;
    int count;

    count = 0;
    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control != 2) &&
            (teams[team].tyre_supplier == tyre_supplier)) {
            count = count + 1;
        }
    }
    return count;
}
