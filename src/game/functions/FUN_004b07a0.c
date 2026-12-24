/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b07a0.

#include "car.h"
#include "driver.h"

extern short focus_car;

void FUN_004b07a0()
{
    int seat;

    seat = drivers[cars[focus_car].driver].seat;
}
