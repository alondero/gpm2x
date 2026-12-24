/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00431000.

#include "staff.h"
#include "driver.h"
#include "team.h"

void reset_morale(void)
{
    int value_2;
    int the_row;

    for (the_row = 0; the_row < 0xe; the_row = the_row + 1) {
        value_2 = (unsigned int)teams[the_row].position;
        if (value_2 <= 2) {
            teams[the_row].morale = 4;
        }
        else if (value_2 <= 9) {
            teams[the_row].morale = 3;
        }
        else {
            teams[the_row].morale = 2;
        }
    }
    for (the_row = 0; the_row < 0x20; the_row = the_row + 1) {
        designers[the_row].morale = 4;
        engineers[the_row].morale = 4;
        mechanics[the_row].morale = 4;
        commercial_managers[the_row].morale = 4;
    }
    for (the_row = 0; the_row < 0x4e; the_row = the_row + 1) {
        value_2 = (unsigned int)teams[(unsigned int)drivers[the_row].team].last_position;
        if (value_2 < 3) {
            drivers[the_row].morale = 4;
        }
        else if (value_2 < 7) {
            drivers[the_row].morale = 3;
        }
        else {
            drivers[the_row].morale = 2;
        }
    }
}
