/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004724d0.

#include "team.h"

void reset_insurance(void)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        teams[team].insurance_premium[0] = 0;
        teams[team].insurance_premium[1] = 0;
        teams[team].insurance_premium[2] = 0;
        teams[team].insurance_policy[0] = 1;
        teams[team].insurance_policy[1] = 1;
        teams[team].insurance_policy[2] = 1;
    }
}
