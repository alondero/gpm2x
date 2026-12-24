/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049d120.

#include "chassis.h"
#include "team.h"

int aid_wears_out(int line);

unsigned int driver_aids_are_outdated(int team, int seat)
{
    int i;
    struct chassis *the_car_chassis;

    the_car_chassis = &chassis[team][seat];
    for (i = 0; i < 9; i = i + 1) {
        if (((aid_wears_out(i) == 1) &&
            (((unsigned int)the_car_chassis->driver_aids & (1 << i)) != 0)) &&
            (teams[team].line_progress[i] / 10 > (unsigned char)the_car_chassis->part[6] + 1)) {
            return 1;
        }
    }
    return 0;
}
