/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00464a80.

#include "team.h"

int copy_better_parts(int team, int other_team, int component)
{
    int i;
    unsigned char *part_owned_2;
    unsigned char *part_owned_3;

    i = 0;
    if (component >= 0x13) {
        if (teams[other_team].line_progress[component - 0x13] < teams[team].line_progress[component - 0x13]) {
            teams[other_team].line_progress[component - 0x13] = teams[team].line_progress[component - 0x13];
        }
    }
    else {
        part_owned_2 = (unsigned char *)(teams[team].part_owned[component]);
        part_owned_3 = (unsigned char *)(teams[other_team].part_owned[component]);
        for (; i < 0x10; i++) {
            if ((*part_owned_3) >= *part_owned_2) {
                *part_owned_3 = *part_owned_2;
            }
            part_owned_2++;
            part_owned_3++;
        }
    }
    return 0;
}
