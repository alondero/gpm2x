/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00426f00.

#include "driver.h"

extern unsigned int sponsor_order[];

void find_largest_bonuses(void)
{
    int driver;

    for (driver = 0; driver < 0x4e; driver = driver + 1) {
        if (drivers[driver].team != 2) {
            if (sponsor_order[0] < drivers[driver].race_bonus) {
                sponsor_order[0] = drivers[driver].race_bonus;
            }
            if (sponsor_order[1] < drivers[driver].championship_bonus) {
                sponsor_order[1] = drivers[driver].championship_bonus;
            }
        }
    }
}
