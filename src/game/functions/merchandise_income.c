/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047df70.

#include "team.h"


int merchandise_income(int team)
{
    unsigned int result;
    int i;

    i = 0;
    result = 0;
    for (; i < 0x14; i = i + 1) {
        if (teams[team].goods_state[i] == 0) {
            result = result + teams[team].goods_value[i];
        }
    }
    return result;
}
