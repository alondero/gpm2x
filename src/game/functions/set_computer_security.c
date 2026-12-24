/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00447d40.

#include "team.h"

unsigned int security_price(int supplier, int races);

void set_computer_security(void)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control == 0) || (teams[team].difficulty == 0)) {
            teams[team].security_adviser =
                (char)((int)(unsigned int)teams[team].quality >> 1);
            teams[team].security_races = 0x10;
            teams[team].security_races_left = teams[team].security_races;
            teams[team].security_cost = security_price(teams[team].security_adviser, 0x10);
        }
    }
}
