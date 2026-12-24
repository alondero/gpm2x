/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00520720.

#include "team.h"
#include "car.h"

int laps_to_next_stop();

void set_computer_fuel_loads()
{
    int unused;
    int the_car;

    the_car = 0;
    unused = 0;
    for (; the_car < 0x27; the_car++) {
        if (teams[cars[the_car].team].control == 0 &&
            cars[the_car].status < STATUS_NOT_RUNNING) {
            cars[the_car].fuel_laps = laps_to_next_stop(the_car);
        }
    }
}
