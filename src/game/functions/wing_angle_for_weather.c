/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2bd0.

#include "track.h"

extern int weather_now;

unsigned int wing_angle_for_weather(void)
{
    int result;

    result = (unsigned int)current_track.wing_angle;
    if (weather_now >= 2) {
        result = result + 5;
    }
    return result;
}
