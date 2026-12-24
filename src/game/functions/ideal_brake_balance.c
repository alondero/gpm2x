/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e26c0.

#include "rules.h"
#include "chassis.h"


int ideal_brake_balance(int first, int second)
{
    int local;

    local = (chassis[first][second].weight - rules.minimum_weight) / 10;
    return local + 0x37;
}
