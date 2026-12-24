/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004111c0.

#include "team.h"

int points_in_season(int team, int season)
{
    return teams[team].history[season].points;
}
