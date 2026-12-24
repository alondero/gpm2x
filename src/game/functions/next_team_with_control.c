/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ab510.

#include "team.h"

int next_team_with_control(int team, unsigned int control)
{
    int i;

    for (i = 0; i < 0xd; i = i + 1) {
        team = team + 1;
        if (team == 0xd) {
            team = 0;
        }
        if (teams[team].control == control) {
            return team;
        }
    }
    return -1;
}
