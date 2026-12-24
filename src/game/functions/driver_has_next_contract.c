/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042af30.

#include "team.h"

unsigned int driver_has_next_contract(unsigned int driver)
{
    int other_team;
    int i;

    for (other_team = 0, i = 0; other_team < 0xd; other_team = other_team + 1) {
        if (teams[other_team].control != 2) {
            for (i = 0; i < 3; i = i + 1) {
                if ((teams[other_team].contracts[i + 4].is_signed != 0) &&
                    (teams[other_team].contracts[i + 4].person == driver)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
