/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049d290.

#include "engine.h"
#include "chassis.h"
#include "team.h"

int cooling_is_good_enough(int team, int seat)
{
    struct chassis *car_chassis;
    int cooling;

    car_chassis = &chassis[team][seat];
    cooling = 0;
    cooling += car_chassis->part[1] * 0xe;
    cooling += car_chassis->part[17] * 0xa;
    cooling += car_chassis->part[12] * 0x19;
    cooling += car_chassis->part[11] * 0x12;
    if (engines[teams[team].engine].horsepower - 0x258 > cooling) {
        return 0;
    }
    else {
        return 1;
    }
}
