/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041a750.

#include "driver.h"

int find_driver(unsigned int team, unsigned int seat);

int money_from_drivers(unsigned int team)
{
    int the_driver;
    int driver;
    int driver_number_index;
    int result;

    the_driver = find_driver(team, 0) - 1;
    driver = find_driver(team, 1) - 1;
    driver_number_index = find_driver(team, 2);
    result = 0;
    if ((the_driver >= 0) && (drivers[the_driver].pays_to_drive == 1)) {
        result = drivers[the_driver].salary + (unsigned int)result;
    }
    if ((driver >= 0) && (drivers[driver].pays_to_drive == 1)) {
        result = drivers[driver].salary + (unsigned int)result;
    }
    if ((0 < driver_number_index) && (drivers[driver_number_index - 1].pays_to_drive == 1)) {
        result = drivers[driver_number_index - 1].salary + (unsigned int)result;
    }
    return result;
}
