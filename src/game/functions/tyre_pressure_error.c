/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2aa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "track.h"
#include "chassis.h"

unsigned int tyre_pressure_step(int pressure);
int ideal_tyre_pressure(int pressure);

unsigned int tyre_pressure_error(int team, int seat)
{
    int second;
    int first;

    first = tyre_pressure_step((int)chassis[team][seat].tyre_pressure);
    second = ideal_tyre_pressure((int)session_track.tyre_pressure);
    if (second < first) {
        return 1;
    }
    if (first < second) {
        return 2;
    }
    return 0;
}
