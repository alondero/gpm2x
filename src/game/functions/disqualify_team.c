/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c59e0.

#include "result.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern unsigned char roll_length;
extern char car_incident[];

void disqualify_team(int team)
{
    struct finisher finisher_9;
    int this_car;
    int this_other_car;

    this_other_car = 0;
    this_car = 0;
    if (roll_length > 0x1a) {
        roll_length = 0x1a;
    }
    for (; this_other_car < 0x27; this_other_car++) {
        if (cars[this_other_car].team == team) {
            for (this_car = 0; this_car < 0x27; this_car++) {
                if (cars[this_car].position > cars[this_other_car].position && cars[this_car].status < STATUS_NOT_RUNNING) {
                    cars[this_car].position--;
                }
            }
            for (this_car = 0; race_finishers.count - 1 > this_car; this_car++) {
                if (race_finishers.rows[this_car].car == this_other_car) {
                    finisher_9 = race_finishers.rows[this_car];
                    race_finishers.rows[this_car] = race_finishers.rows[this_car + 1];
                    race_finishers.rows[this_car + 1] = finisher_9;
                }
            }
            cars[this_other_car].position = roll_length - 1;
            cars[this_other_car].state = CAR_OUT;
            car_incident[this_other_car] = 0x46;
        }
    }
}
