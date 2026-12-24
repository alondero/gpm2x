/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00441710.

#include "staff.h"

int find_mechanic(int team)
{
    int mechanic;

    for (mechanic = 0; mechanic < 0x20; mechanic++) {
        if (mechanics[mechanic].team == team) {
            return mechanic;
        }
    }
    return 0xe;
}
