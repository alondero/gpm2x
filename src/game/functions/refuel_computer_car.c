/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00520980.

#include "team.h"
#include "car.h"

int laps_to_next_stop();

void refuel_computer_car(int car)
{
    if (teams[cars[car].team].control == 0) {
        cars[car].fuel_laps = laps_to_next_stop(car);
    }
}
