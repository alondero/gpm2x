/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00527180.

#include "car.h"
#include "team.h"

int car_number(int car)
{
    int value;

    value = teams[cars[car].team].car_number[cars[car].seat];
    if (cars[car].seat == 3) {
        if (cars[car - 1].status >= STATUS_NOT_RUNNING) {
            value = teams[cars[car].team].car_number[1];
        } else if (cars[car - 2].status >= STATUS_NOT_RUNNING) {
            value = teams[cars[car].team].car_number[0];
        }
    }
    return value;
}
