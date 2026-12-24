/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049d1f0.

#include "chassis.h"

int gearbox_is_strong_enough(int team, int seat, int horsepower)
{
    int the_threshold;
    struct chassis *car_chassis;

    car_chassis = &chassis[team][seat];
    the_threshold = (unsigned int)(unsigned char)car_chassis->part[2] * 0x19 + 0x294;
    if (car_chassis->gears == 6) {
        the_threshold = the_threshold + 10;
    }
    else if (car_chassis->gears == 5) {
        the_threshold = the_threshold + 0x14;
    }
    if (the_threshold < horsepower) {
        return 0;
        goto function_end;
    }
    return 1;
function_end:
    ;
}
