/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041a8f0.

#include "driver.h"

extern int sponsor_order[];

int list_injured_drivers(void)
{
    int driver;
    int result;

    for (driver = 0, result = 0; driver < 0x4e; driver = driver + 1) {
        if ((drivers[driver].absence_races != 0) && (drivers[driver].team < 0xd))
        {
            sponsor_order[result] = driver;
            result = result + 1;
        }
    }
    return result;
}
