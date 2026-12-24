/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00441770.

#include "staff.h"

int find_commercial_manager(int team)
{
    int manager;

    for (manager = 0; manager < 0x20; manager = manager + 1) {
        if (commercial_managers[manager].team == team) {
            return manager;
        }
    }
    return 0xe;
}
