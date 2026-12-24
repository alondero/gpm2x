/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537a20.

#include "network.h"

extern char short_team_names[];
int strcmp();

int first_free_team()
{
    int i;
    int j;

    for (j = 0; j < 0xd; j++) {
        for (i = 0; i < 4; i++) {
            if (strcmp((char *)link_machines[i].name + 0x18, &short_team_names[j * 10]) == 0) {
                break;
            }
        }
        if (i == 4) {
            return j;
        }
    }
}
