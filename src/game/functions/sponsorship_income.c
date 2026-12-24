/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047e000.

#include "team.h"

int sponsorship_income(int team)
{
    unsigned int result;
    int i;

    for (i = 0, result = 0; i < 0x1e; i++) {
        if (teams[team].sponsor[i] != 0xff) {
            result = result + teams[team].sponsor_value[i];
        }
    }
    return result;
}
