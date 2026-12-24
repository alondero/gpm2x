/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a0b20.

#include "car.h"

extern short car_count;
extern short track_points;

void find_cars_around(int car, unsigned short *cars_around)
{
    int nearest_behind;
    int other_car_7;
    int least_ahead;
    int car_3;
    int track_position;
    int this_car;

    if (car_count - 1 == car) {
        car_3 = 0;
    }
    else {
        car_3 = car + 1;
    }
    if (car == 0) {
        this_car = car_count - 1;
    }
    else {
        this_car = car - 1;
    }
    least_ahead = 0x7fff;
    nearest_behind = -0x7fff;
    for (other_car_7 = 0; other_car_7 < car_count; other_car_7 = other_car_7 + 1) {
        if (other_car_7 != car) {
            track_position = (int)cars[other_car_7].track_position -
                (int)cars[car].track_position;
            if (track_position < 0) {
                track_position = track_position + track_points;
            }
            if (least_ahead > track_position) {
                least_ahead = track_position;
                car_3 = other_car_7;
            }
            if (nearest_behind < track_position) {
                nearest_behind = track_position;
                this_car = other_car_7;
            }
        }
    }
    *cars_around = (short)car_3;
    cars_around[1] = (short)this_car;
}
