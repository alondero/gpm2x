/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2c60.

#include "rules.h"
#include "chassis.h"


int chassis_is_overweight(int team, int seat)
{
    int excess;

    excess = ((int)chassis[team][seat].weight - (int)rules.minimum_weight)
        / 10;
    if (excess >= 5) {
        return 1;
    }
    else {
        return 0;
    }
}
