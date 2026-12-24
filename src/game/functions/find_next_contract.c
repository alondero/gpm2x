/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042b030.

#include "team.h"

void find_next_contract(unsigned int person, int *team, int *seat)
{
    int other_team;
    int i;

    for (other_team = 0, i = 0; other_team < 0xd; other_team = other_team + 1) {
        if (teams[other_team].control != 2) {
            for (i = 0; i < 3; i = i + 1) {
                if ((teams[other_team].contracts[i + 4].is_signed != 0) &&
                    (teams[other_team].contracts[i + 4].person == person)) {
                    *team = other_team;
                    *seat = i;
                }
            }
        }
    }
    *team = -1;
    *seat = -1;
}
