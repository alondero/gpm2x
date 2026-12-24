/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00427ab0.

#include "driver.h"

extern int driver_has_next_contract();

int find_free_driver(void)
{
    int the_driver;

    for (the_driver = 0; the_driver < 0x4e; the_driver++) {
        if (drivers[the_driver].team == 0xe && driver_has_next_contract(the_driver) == 0) {
            return the_driver;
        }
    }
    for (the_driver = 0; the_driver < 0x4e; the_driver++) {
        if (drivers[the_driver].team == 0xe) {
            return the_driver;
        }
    }
}
