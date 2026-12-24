/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004278d0.

#include "driver.h"

int weakest_test_driver(void);
int find_driver(unsigned int team, unsigned int seat);

int put_driver_in_weakest_team(int driver)
{
    int the_result;
    int the_driver;
    int first_driver;
    int other_team;
    int second_driver;

    the_driver = weakest_test_driver();
    other_team = drivers[the_driver].team;
    first_driver = find_driver(other_team, 1);
    drivers[first_driver - 1].seat = 2;
    second_driver = find_driver(other_team, 0);
    drivers[second_driver - 1].seat = 1;
    drivers[driver].team = other_team;
    drivers[driver].seat = 0;
    the_result = the_driver;
    if (the_result >= 0) {
    }
    return the_result;
}
