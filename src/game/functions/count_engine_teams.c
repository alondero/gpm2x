/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00452350.

#include "team.h"

int count_engine_teams(unsigned int engine)
{
    int the_team;
    int the_result;

    for (the_team = 0, the_result = 0; the_team < 0xd; the_team = the_team + 1) {
        if ((teams[the_team].engine == engine) &&
            (teams[the_team].control != 2)) {
            the_result = the_result + 1;
        }
    }
    return the_result;
}
