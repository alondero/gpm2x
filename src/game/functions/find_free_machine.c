/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535bb0.

#include "network.h"

int find_free_machine()
{
    int i;

    for (i = 0; i < 4; i++) {
        if (link_machines[i].name[0] != 0) {
            continue;
        } else {
            break;
        }
    }
    return i;
}
