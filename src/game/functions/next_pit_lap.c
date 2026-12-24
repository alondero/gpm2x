/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052a830.

#include "car.h"

int next_pit_lap(int slot)
{
    int result;
    int i;

    result = -1;
    i = 0;
    for (; i < 4; i++) {
        if (cars[slot].pit_lap[i] != 0xff &&
            cars[slot].pit_lap[i] >= cars[slot].lap) {
            result = cars[slot].pit_lap[i];
            break;
        }
    }
    return result;
}
