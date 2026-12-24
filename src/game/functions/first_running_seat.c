/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051bd00.

#include "car.h"

int first_running_seat(int team)
{
    int i;
    int this_car;

    i = 0;
    for (i = 0; i < 3; i++) {
        this_car = team * 3 + i;
        if (cars[this_car].status < STATUS_NOT_RUNNING) {
            return i;
        }
    }
    return 0;
}
