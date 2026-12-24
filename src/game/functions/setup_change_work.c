/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b24d0.

#include "chassis.h"

int setup_change_work(struct chassis *old_chassis, struct chassis *new_chassis)
{
    int i;
    int count;

    count = 0;
    if (new_chassis->gears != old_chassis->gears) {
        count = count + 0x19;
    }
    else {
        for (i = 0; i < new_chassis->gears; i = i + 1) {
            if (new_chassis->gear_ratio[i] != old_chassis->gear_ratio[i]) {
                count = count + 1;
            }
        }
    }
    if (new_chassis->front_wing != old_chassis->front_wing) {
        count = count + ((int)new_chassis->rear_wing - (int)old_chassis->rear_wing);
    }
    if (new_chassis->rear_wing != old_chassis->rear_wing) {
        count = count + ((int)new_chassis->rear_wing - (int)old_chassis->rear_wing);
    }
    if (new_chassis->brake_balance != old_chassis->brake_balance) {
        count = count + 5;
    }
    for (i = 0; i < 4; i = i + 1) {
        if (new_chassis->suspension[i] != old_chassis->suspension[i]) {
            count = count + 10;
        }
    }
    if (new_chassis->centre_of_gravity != old_chassis->centre_of_gravity) {
        count = count + 5;
    }
    if (new_chassis->ballast != old_chassis->ballast) {
        count = count + 5;
    }
    return count;
}
