/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f1c60.

#include "team.h"

int count_fuel_teams(unsigned char fuel_supplier)
{
    int team;
    int count;

    count = 0;
    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control != 2) &&
            (teams[team].fuel_supplier == fuel_supplier)) {
            count = count + 1;
        }
    }
    return count;
}
