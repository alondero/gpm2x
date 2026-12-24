/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00516ca0.

#include "chassis.h"
#include "car.h"

extern signed char weather_now;
extern unsigned char session_type;
extern signed char session_started;

void reset_tyre_pressure(int record)
{
    cars[record].stability = 0x61;
    if (session_type == 5 && session_started != 0 && weather_now != 0) {
        chassis[cars[record].team][cars[record].seat].tyre_pressure = 0x5a;
    }
}
