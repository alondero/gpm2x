/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004416b0.

#include "staff.h"

int find_engineer(int team)
{
    int engineer;

    for (engineer = 0; engineer < 0x20; engineer++) {
        if (engineers[engineer].team == team) {
            return engineer;
        }
    }
    return 0xe;
}
