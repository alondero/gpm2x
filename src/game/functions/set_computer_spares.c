/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00447bd0.

#include "team.h"

unsigned int spares_price(int supplier, int races);

void set_computer_spares(void)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control == 0) || (teams[team].difficulty == 0)) {
            teams[team].parts_supplier =
                (char)((int)(unsigned int)teams[team].quality >> 1);
            teams[team].parts_races = 0x10;
            teams[team].parts_races_left = teams[team].parts_races;
            teams[team].parts_cost = spares_price(teams[team].parts_supplier, teams[team].parts_races);
        }
    }
}
