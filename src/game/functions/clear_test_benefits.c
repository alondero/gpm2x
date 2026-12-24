/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051fa20.

#include "team.h"

extern short race_index;

void clear_test_benefits()
{
    int team;
    int mask;

    team = 0;
    if (race_index == 0) {
        mask = 0;
    } else {
        mask = 4;
    }
    for (; team < 0xe; team++) {
        teams[team].test_benefits &= mask;
        teams[team].test_went_wrong = 0;
    }
}
