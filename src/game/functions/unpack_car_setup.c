/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046d0f0.

#include "chassis.h"

int unpack_car_setup(int *buffer)
{
    int the_team;
    struct chassis *car_chassis;

    the_team = *buffer;
    buffer++;
    car_chassis = &chassis[the_team][(&*buffer)[0]];
    buffer++;
    the_team = *buffer;
    buffer++;
    car_chassis->gears = *buffer;
    buffer++;
    for (the_team = 0; the_team < 7; the_team++) {
        car_chassis->gear_ratio[the_team] = *buffer;
        buffer++;
    }
    car_chassis->tyre_pressure = *buffer;
    buffer++;
    car_chassis->front_wing = *buffer;
    buffer++;
    car_chassis->rear_wing = *buffer;
    buffer++;
    car_chassis->tyre_pressure = *buffer;
    buffer++;
    car_chassis->centre_of_gravity = *buffer;
    buffer++;
    car_chassis->ballast = *buffer;
    buffer++;
    car_chassis->weight = *buffer;
    buffer++;
    car_chassis->brake_balance = *buffer;
    buffer++;
    car_chassis->suspension[0] = *buffer;
    buffer++;
    car_chassis->suspension[1] = *buffer;
    buffer++;
    car_chassis->suspension[2] = *buffer;
    buffer++;
    car_chassis->suspension[3] = *buffer;
    buffer++;
    return (int)buffer;
}
