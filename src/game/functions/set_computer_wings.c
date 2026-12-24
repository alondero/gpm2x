/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bba90.

#include "chassis.h"
#include "team.h"

extern int wing_reference_angle();
extern int rand();

void set_computer_wings(void)
{
    struct chassis *the_car_chassis;
    int wing_angle_7;
    int the_team;
    int the_seat;

    for (the_team = 0; the_team < 0xd; the_team++) {
        if (teams[the_team].control == 1) {
            continue;
        }
        wing_angle_7 = wing_reference_angle();
        wing_angle_7 -= teams[the_team].quality + rand() * 0xa / 0x7fff + 4;
        for (the_seat = 0; the_seat < 3; the_seat++) {
            the_car_chassis = &chassis[the_team][the_seat];
            the_car_chassis->rear_wing = wing_angle_7;
            the_car_chassis->front_wing = the_car_chassis->rear_wing - 7;
            if (the_car_chassis->front_wing < 5) {
                the_car_chassis->front_wing = 5;
            }
        }
    }
}
