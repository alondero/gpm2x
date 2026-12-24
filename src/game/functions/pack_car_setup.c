/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046d250.

#include "chassis.h"

int pack_car_setup(int *buffer, int team, int seat)
{
    struct chassis *car_chassis;
    int f;

    car_chassis = &chassis[team][seat];
    *buffer = team;
    buffer++;
    *buffer = seat;
    buffer++;
    *buffer = 7;
    buffer++;
    *buffer = car_chassis->gears;
    buffer++;
    for (f = 0; f < 7; f++) {
        *buffer = car_chassis->gear_ratio[f];
        buffer++;
    }
    *buffer = car_chassis->tyre_pressure;
    buffer++;
    *buffer = car_chassis->front_wing;
    buffer++;
    *buffer = car_chassis->rear_wing;
    buffer++;
    *buffer = car_chassis->tyre_pressure;
    buffer++;
    *buffer = car_chassis->centre_of_gravity;
    buffer++;
    *buffer = car_chassis->ballast;
    buffer++;
    *buffer = car_chassis->weight;
    buffer++;
    *buffer = car_chassis->brake_balance;
    buffer++;
    *buffer = car_chassis->suspension[0];
    buffer++;
    *buffer = car_chassis->suspension[1];
    buffer++;
    *buffer = car_chassis->suspension[2];
    buffer++;
    *buffer = car_chassis->suspension[3];
    buffer++;
    return (int)buffer;
}
