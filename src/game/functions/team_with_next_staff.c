/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041d4d0.

#include "team.h"

int team_with_next_staff(int kind, unsigned int person)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if (teams[team].contracts[kind - 4].person == person) {
            return team;
        }
    }
    return 0xe;
}
