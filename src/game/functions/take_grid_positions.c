/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00487020.

#include "result.h"
#include "car.h"

extern unsigned char pole_driver;
extern unsigned char roll_length;

void take_grid_positions(void)
{
    int car;

    for (car = 0; car < 0x27; car = car + 1) {
        cars[car].position =
            cars[car].grid_slot;
    }
    roll_length = (unsigned char)qualifying_times.count;
    pole_driver = (unsigned char)qualifying_times.rows[0].driver;
}
