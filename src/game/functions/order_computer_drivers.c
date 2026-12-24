/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c0ca0.

#include "driver.h"
#include "team.h"

int find_driver(unsigned int team, unsigned int seat);

void order_computer_drivers(void)
{
    int the_first;
    int this_second;
    int this_loop;

    for (this_loop = 0; this_loop < 0xd; this_loop = this_loop + 1) {
        if (teams[this_loop].control == 0) {
            the_first = find_driver(this_loop, 2) - 1;
            if (0 <= the_first) {
                this_second = find_driver(this_loop, 1) - 1;
                if ((0 <= this_second) &&
                    (drivers[this_second].salary < (unsigned int)drivers[the_first].salary)) {
                    drivers[this_second].seat = 2;
                    drivers[the_first].seat = 1;
                }
            }
            the_first = find_driver(this_loop, 1) - 1;
            if (0 <= the_first) {
                this_second = find_driver(this_loop, 0) - 1;
                if ((0 <= this_second) &&
                    (drivers[this_second].salary < (unsigned int)drivers[the_first].salary)) {
                    drivers[this_second].seat = 1;
                    drivers[the_first].seat = 0;
                }
            }
            the_first = find_driver(this_loop, 2) - 1;
            if (0 <= the_first) {
                this_second = find_driver(this_loop, 1) - 1;
                if ((0 <= this_second) &&
                    (drivers[this_second].salary < (unsigned int)drivers[the_first].salary)) {
                    drivers[this_second].seat = 2;
                    drivers[the_first].seat = 1;
                }
            }
        }
    }
    for (this_second = 0; this_second < 0x4e; this_second = this_second + 1) {
        if ((((0x30 < drivers[this_second].contract_races) ||
            (drivers[this_second].contract_races < 0)) ||
            (0x30 < drivers[this_second].contract_races_left)) ||
            (drivers[this_second].contract_races_left < 0)) {
            drivers[this_second].contract_races_left = 0x30;
            drivers[this_second].contract_races = drivers[this_second].contract_races_left;
        }
    }
}
