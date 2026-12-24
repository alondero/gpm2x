/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f1f70.

#include "team.h"

int count_spares_teams(unsigned char parts_supplier)
{
    int team;
    int count;

    count = 0;
    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control != 2) &&
            (teams[team].parts_supplier == parts_supplier)) {
            count = count + 1;
        }
    }
    return count;
}
