/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004568d0.

#include "rules.h"
#include "track.h"

extern short race_index;

int percentage_of_race(int percent)
{
    int laps;

    laps = tracks[rules.season_tracks[race_index]].laps;
    laps = laps + 1;
    laps = laps * percent;
    laps = laps / 100;
    return laps;
}
