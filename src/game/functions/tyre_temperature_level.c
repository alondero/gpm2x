/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052a910.

#include "car.h"

int tyre_temperature_level(int car)
{
    if (cars[car].stability > 0x6e) {
        return -2;
        goto end;
    }
    if (cars[car].stability < 0x5a) {
        return 2;
        goto end;
    }
    if (cars[car].stability > 0x66) {
        return -1;
        goto end;
    }
    if (cars[car].stability < 0x62) {
        return 1;
        goto end;
    }
    return 0;
end:
    ;
}
