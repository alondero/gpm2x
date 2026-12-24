/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004417d0.

#include "driver.h"

int find_driver(unsigned int team, unsigned int seat)
{
    int driver;

    for (driver = 0; driver < 0x4e; driver = driver + 1) {
        if ((drivers[driver].team == team) &&
            (drivers[driver].seat == seat)) {
            return driver + 1;
        }
    }
    return 0;
}
