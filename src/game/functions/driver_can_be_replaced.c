/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ce1c0.

#include "driver.h"

int find_driver(unsigned int team, unsigned int seat);

unsigned int driver_can_be_replaced(int driver)
{
    int team;
    int the_driver_number;
    int driver_number;
    int driver_number_index;

    if (drivers[driver].absence_races != 0) {
        return 0;
    }
    if (drivers[driver].contract_races_left < 4) {
        return 0;
    }
    team = drivers[driver].team;
    if (team >= 0xe) {
        return 0;
    }
    the_driver_number = find_driver(team, 0);
    driver_number = find_driver(team, 1);
    driver_number_index = find_driver(team, 2);
    if ((((drivers[driver].seat == 0) &&
        (drivers[driver_number - 1].absence_races == 0)) && (driver_number_index != 0)) &&
        (drivers[driver_number_index - 1].absence_races == 0)) {
        return 1;
    }
    if (((drivers[driver].seat == 1) &&
        (drivers[the_driver_number - 1].absence_races == 0)) &&
        ((driver_number_index != 0 && (drivers[driver_number_index - 1].absence_races == 0)))) {
        return 1;
    }
    if (((drivers[driver].seat == 2) &&
        (drivers[the_driver_number - 1].absence_races == 0)) &&
        (drivers[driver_number_index - 1].absence_races == 0)) {
        return 1;
    }
    return 0;
}
