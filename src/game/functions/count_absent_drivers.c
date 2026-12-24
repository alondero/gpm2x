/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041a890.

#include "driver.h"

int count_absent_drivers(void)
{
    int driver;
    int result;

    for (driver = 0, result = 0; driver < 0x4e; driver = driver + 1) {
        if (drivers[driver].absence_races != 0) {
            result = result + 1;
        }
    }
    return result;
}
