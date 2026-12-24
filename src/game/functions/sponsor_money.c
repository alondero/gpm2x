/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047bae0.

#include "sponsor.h"

int sponsor_money(int team)
{
    int i;
    int result;

    for (i = 0, result = 0; i < 0x1a; i = i + 1) {
        if (sponsors[i].team == team) {
            result = result + sponsors[i].money_signed;
        }
    }
    return result;
}
