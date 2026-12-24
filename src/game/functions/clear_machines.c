/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537960.

#include "network.h"

void clear_machines()
{
    int i;

    for (i = 0; i < 4; i++) {
        link_machines[i].name[0] = 0;
        link_machines[i].conversation = 0;
        link_machines[i].team_name[0] = 0;
        link_machines[i].player = 0;
        link_machines[i].difficulty = 0;
        link_machines[i].team = 0;
    }
}
