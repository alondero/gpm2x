/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004752c0.

#include "team.h"

int memset();

void add_to_ledger(int team, int item, int amount)
{
    if (item <= 2) {
        if (item == 1) {
            memset(((char *)&teams[team]) + 0xa6a, 0, 0x80);
        }
        memset(((char *)&teams[team]) + 0x9ea, 0, 0x80);
    }
    else {
        teams[team].race_ledger[item] =
            teams[team].race_ledger[item] + amount;
        teams[team].year_ledger[item] =
            teams[team].year_ledger[item] + amount;
    }
}
