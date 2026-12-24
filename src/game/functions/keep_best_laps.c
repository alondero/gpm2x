/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050cc30.

#include "lap.h"
#include "car.h"

void keep_best_laps(void)
{
    int car;

    for (car = 0; car < 0x27; car++) {
        best_laps[car].minutes = cars[car].best_minutes;
        best_laps[car].seconds = cars[car].best_seconds;
        best_laps[car].fraction = cars[car].best_fraction;
        best_laps[car].lap = cars[car].best_lap_number;
        if (cars[car].status >= STATUS_NOT_RUNNING || cars[car].lap < 1) {
            best_laps[car].minutes = 0x270f;
            best_laps[car].seconds = 0x270f;
            best_laps[car].fraction = 0x270f;
        }
    }
}
