/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a1f20.

#include "car.h"

extern short focus_car;

int team_car(int seat, int team)
{
    int this_car;
    int this_other_car;

    this_other_car = focus_car;
    this_car = 0;
    this_car = team * 3 + seat;
    if (cars[this_car].state == CAR_NOT_IN_SESSION || cars[this_car].status >= STATUS_NOT_RUNNING) {
        return focus_car;
    }
    else {
        return this_car;
    }
    for (; this_car < 0x27; this_car++) {
        if (cars[this_car].team == team && cars[this_car].seat == seat && cars[this_car].state != CAR_NOT_IN_SESSION) {
            return this_car;
        }
    }
    return this_other_car;
}
