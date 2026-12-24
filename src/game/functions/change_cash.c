/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407a50.

#include "team.h"

unsigned int change_cash(int team, int amount)
{
    if ((0 < amount) &&
        ((unsigned int)(teams[team].cash + amount) <
        teams[team].cash)) {
        teams[team].cash = 0xffffffff;
        return 2;
    }
    if ((amount < 0) && (teams[team].cash < (unsigned int)-amount)) {
        teams[team].cash = 0;
        return 3;
    }
    if (amount != 0) {
        teams[team].cash =
            teams[team].cash + amount;
    }
    else {
        return 3;
    }
    if (teams[team].cash <= 0) {
        teams[team].cash = 0;
        return 3;
    }
    return 0;
}
