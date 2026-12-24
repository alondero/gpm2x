/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004277a0.

#include "driver.h"

void swap_driver_teams(int driver, int other_driver)
{
    unsigned char swap;

    swap = drivers[driver].team;
    drivers[driver].team = drivers[other_driver].team;
    drivers[other_driver].team = swap;
    swap = drivers[driver].seat;
    drivers[driver].seat = drivers[other_driver].seat;
    drivers[other_driver].seat = swap;
    drivers[other_driver].contract_races = 1;
    drivers[other_driver].contract_races_left = drivers[other_driver].contract_races;
}
