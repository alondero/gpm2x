/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00485fc0.

#include "car.h"

extern short car_count;

unsigned int car_is_drawn(int car)
{
    if ((car < 0) || (car_count < car)) {
        return 0;
    }
    if (cars[car].state == CAR_FINISHED) {
        return 0;
    }
    if (cars[car].state == CAR_OUT) {
        return 0;
    }
    if (cars[car].state == CAR_IN_GARAGE) {
        return 0;
    }
    if (cars[car].state == CAR_ON_GRID) {
        return 0;
    }
    if (cars[car].state == CAR_NOT_IN_SESSION) {
        return 0;
    }
    return 1;
}
