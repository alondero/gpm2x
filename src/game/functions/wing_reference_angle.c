/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2c10.

#include "track.h"

extern int weather_now;

unsigned int wing_reference_angle(void)
{
    int result;

    result = current_track.wing_angle + 7;
    if (weather_now >= 2) {
        result = result + 5;
    }
    if (0x57 < result) {
        result = 0x57;
    }
    return result;
}
