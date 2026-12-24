/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004aba40.

#include "car.h"

unsigned char car_is_in_pits(int car)
{
    if (((int)cars[car].state == CAR_IN_PIT_LANE) ||
        ((int)cars[car].state == CAR_IN_PIT) ||
        ((int)cars[car].state == CAR_IN_PITS_UNUSED)) {
        return 1;
    }
    else {
        return 0;
    }
}
