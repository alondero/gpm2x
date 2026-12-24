/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00476ab0.

#include "team.h"

int unshared_line_percent(int team, int role)
{
    int i;
    int result;

    result = 100;
    for (i = 0; i < teams[team].line_share[role].active_lines;
        i = i + 1) {
        result = result - teams[team].line_share[role].line[i];
    }
    return result;
}
