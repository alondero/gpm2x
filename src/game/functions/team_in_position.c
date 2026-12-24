/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c3bb0.

#include "team.h"

int team_in_position(int position)
{
    int team;

    for (team = 0; team < 0xd; team++) {
        if (teams[team].position == position) {
            return team;
        }
    }
}
