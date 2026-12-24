/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052ffd0.

#include "result.h"
#include "car.h"

extern unsigned char session_type;
void add_race_time();

void record_pit_time(int car, int milliseconds)
{
    if (milliseconds != 0 && session_type == 5) {
        add_race_time(&fastest_pit_times, car, 0, 0, milliseconds / 1000, (milliseconds - (milliseconds / 1000) * 1000) / 100,
            cars[car].lap);
    }
}
