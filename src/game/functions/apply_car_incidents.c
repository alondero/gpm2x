/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a80f0.

#include "car.h"
#include "chassis.h"

extern char car_incident[];
int part_can_fail(int team, int seat, int component);
int rand();

void apply_car_incidents(void)
{
    struct chassis *the_car_chassis;
    int this_random;
    int the_counter;
    int the_flag;

    for (the_counter = 0; the_counter < 0x27; the_counter = the_counter + 1) {
        if ((cars[the_counter].status == STATUS_RACE) ||
            (cars[the_counter].status == STATUS_OUT_OF_RACE)) {
            the_flag = 1;
        }
        else {
            the_flag = 0;
        }
        if (the_flag && (car_incident[the_counter] != 0)) {
            the_car_chassis = &chassis[cars[the_counter].team][cars[the_counter].seat];
            switch(car_incident[the_counter]) {
            case 4:
                do {
                    this_random = (rand() * 0x13) / 0x7fff;
                } while (part_can_fail((int)cars[the_counter].team,
                    cars[the_counter].seat, this_random) == 0);
                the_car_chassis->condition[this_random] = 0;
                break;
            case 5:
                the_car_chassis->condition[3] = 0;
                break;
            case 7:
                the_car_chassis->condition[0] = 0;
                break;
            case 8:
                the_car_chassis->condition[7] = 0;
                break;
            case 9:
                the_car_chassis->condition[2] = 0;
                break;
            case 0xf:
                the_car_chassis->condition[4] = 0;
                break;
            }
        }
    }
}
