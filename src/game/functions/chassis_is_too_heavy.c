/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2710.

#include "rules.h"
#include "chassis.h"


int chassis_is_too_heavy(int team, int seat)
{
    if (rules.minimum_weight + 100 < (int)chassis[team][seat].weight) return 1;
    else return 0;
}
