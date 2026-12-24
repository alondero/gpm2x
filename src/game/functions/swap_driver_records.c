/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00427580.

#include "driver.h"
#include "team.h"

int find_free_driver(void);
unsigned int driver_has_next_contract(unsigned int driver);
int find_next_contract(unsigned int person, int *team, int *seat);
int rand();

int swap_driver_records(int driver, int other_driver)
{
    int seat_index;
    int the_other_team;
    struct driver driver_7;
    int this_seat;
    int other_team;

    if ((other_driver < 0) || (other_driver >= 78)) {
        other_driver = find_free_driver();
    }
    if ((driver < 0) || (driver >= 78)) {
        do {
            driver = (rand() * 0x30) / 0x7fff + 0x1e;
        } while (drivers[driver].team != 14);
    }
    driver_7 = drivers[other_driver];
    drivers[other_driver] = drivers[driver];
    drivers[driver] = driver_7;
    find_next_contract(other_driver, &other_team, &this_seat);
    find_next_contract(driver, &the_other_team, &seat_index);
    if (driver_has_next_contract(other_driver) != 0) {
        teams[other_team].contracts[this_seat + 4].person = (unsigned char)driver;
    }
    if (driver_has_next_contract(driver) != 0) {
        teams[the_other_team].contracts[seat_index + 4].person = (unsigned char)other_driver;
    }
    return other_driver;
}
