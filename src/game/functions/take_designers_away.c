/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c18f0.

#include "team.h"

void take_designers_away(int team, int rank, int count)
{
    int work;

    work = (rank + 1) * count * 0x14;
    teams[team].design.output =
        teams[team].design.output -
        (teams[team].line_share[0].overall * work) / 100;
    teams[team].design.available =
        teams[team].design.available -
        ((100 - teams[team].line_share[0].overall) * work) / 100;
    if (teams[team].design.output < 0) {
        teams[team].design.output = 0;
    }
    if (teams[team].design.available < 0) {
        teams[team].design.available = 0;
    }
}
