/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bf8a0.

#include "driver.h"
#include "team.h"

unsigned int driver_has_next_contract(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int rand();

void renew_computer_drivers(void)
{
    int the_outer;
    int inner1;
    int the_seat;
    int the_dead;

    for (the_outer = 0; the_outer < 0x4e; the_outer = the_outer + 1) {
        if ((driver_has_next_contract(the_outer) == 0) &&
            (teams[(unsigned int)drivers[the_outer].team].control == 0) &&
            (drivers[the_outer].contract_races_left <= 1)) {
            if ((unsigned int)((rand() * 3) / 0x7fff) >= 0) {} goto scan;
            the_dead = 0x4e;
            goto scan_end;
        scan:
            for (inner1 = 0; inner1 < 0xd; inner1 = inner1 + 1) {
                for (the_seat = 0; the_seat < 3; the_seat = the_seat + 1) {
                    if (find_driver(inner1, the_seat) == 0) {
                        drivers[the_outer].team = (unsigned char)inner1;
                        drivers[the_outer].seat = (unsigned char)the_seat;
                        drivers[the_outer].contract_races_left = 0x10;
                        drivers[the_outer].contract_races = drivers[the_outer].contract_races_left;
                        the_seat = 3;
                        inner1 = 0xe;
                    }
                }
            }
        scan_end:;
        }
    }
}
