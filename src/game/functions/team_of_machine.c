/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535fb0.

#include "network.h"

extern char short_team_names[];
int strcmp();

int team_of_machine(int machine)
{
    int i;

    for (i = 0; i < 0xd; i++) {
        if (strcmp((char *)link_machines[machine].name + 0x18, &short_team_names[i * 10]) == 0) {
            return i;
        }
    }
    return 0;
}
