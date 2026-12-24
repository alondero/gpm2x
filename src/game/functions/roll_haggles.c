/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d1630.

#include "team.h"

int rand();

void roll_haggles(void)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if (teams[team].control != 2) {
            teams[team].tyre_haggle = (rand() * 10) / 0x7fff - 5;
            teams[team].fuel_haggle = (rand() * 10) / 0x7fff - 5;
            teams[team].parts_haggle = (rand() * 10) / 0x7fff - 5;
            teams[team].security_haggle = (rand() * 10) / 0x7fff - 5;
        }
    }
}
