/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d1570.

#include "team.h"

unsigned int team_has_test_car(int team);

void reset_engine_test_laps(int team)
{
    if (team_has_test_car(team) != 0) {
        teams[team].engine_test_laps = 200;
    }
    else {
        teams[team].engine_test_laps = 0;
    }
}
