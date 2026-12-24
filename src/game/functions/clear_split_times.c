/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00489770.

#include "car.h"

void clear_split_times(void)
{
    int car;

    car = 0;
    for (car = 0; car < 0x27; car = car + 1) {
        cars[car].time_at_split_1[0] = 0xffff;
        cars[car].time_at_split_2[0] = 0xffff;
        cars[car].time_at_line[0] = 0xffff;
    }
}
