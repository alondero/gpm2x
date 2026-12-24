/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00440070.

#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;

int find_driver_with_number(unsigned int car_number)
{
    int driver;

    for (driver = 0; driver < 0x4e; driver = driver + 1) {
        if ((drivers[driver].team < 0xd) &&
            (teams[(unsigned int)drivers[driver].team].car_number[(unsigned int)drivers[driver].seat] == car_number)) {
            return driver;
        }
    }
    return -1;
}
