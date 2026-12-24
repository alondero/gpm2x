/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d2020.

#include "team.h"

extern int first_team_parts[][0x1a];

void check_first_team_parts(void)
{
    int j;
    int i;

    for (j = 0; j < 0x13; j++) {
        for (i = 0; i < 0x10; i++) {
            if (teams[0].part_owned[j][i] != first_team_parts[j][i]) {
            }
        }
    }
}
