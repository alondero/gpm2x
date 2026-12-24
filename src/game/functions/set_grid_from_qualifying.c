/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004877e0.

#include "result.h"
#include "car.h"
#include "team.h"

extern int time_is_faster();

struct lap_time {
    int minutes;
    int seconds;
    int fraction;
};

void set_grid_from_qualifying(void)
{
    int this_car;
    int this_other_car;
    int the_car;
    int grid_size;
    int other_fraction_8;
    int other_car;
    int other_seconds_4;
    int the_other_minutes;
    int unread_9;
    struct lap_time car_times[39];

    other_car = 0;
    unread_9 = 0;
    grid_size = 0x27;
    this_car = 0;
    for (; other_car < 0x27; other_car++) {
        cars[other_car].grid_slot = 0x27;
    }
    for (other_car = 0; qualifying_times.count > other_car; other_car++) {
        the_car = qualifying_times.rows[other_car].car;
        cars[the_car].qualifying_minutes = qualifying_times.rows[other_car].minutes;
        cars[the_car].qualifying_seconds = qualifying_times.rows[other_car].seconds;
        cars[the_car].qualifying_fraction = qualifying_times.rows[other_car].fraction;
        cars[the_car].grid_slot = other_car;
    }
    return;
    for (; other_car < 0x27; other_car++) {
        the_car = other_car;
        if (time_is_faster(0, cars[the_car].best_minutes, cars[the_car].best_seconds, cars[the_car].best_fraction, 0, cars[other_car].qualifying_minutes, cars[other_car].qualifying_seconds, cars[other_car].qualifying_fraction) != 0) {
            cars[other_car].qualifying_minutes = cars[the_car].best_minutes;
            cars[other_car].qualifying_seconds = cars[the_car].best_seconds;
            cars[other_car].qualifying_fraction = cars[the_car].best_fraction;
            if (cars[other_car].lap == 1 && teams[cars[other_car].team].last_position >= 5) {
                cars[other_car].qualifying_seconds = cars[other_car].qualifying_seconds + 5;
                if (cars[other_car].qualifying_seconds >= 0x3c) {
                    cars[other_car].qualifying_seconds = 0;
                    cars[other_car].qualifying_minutes++;
                }
            }
        }
        cars[other_car].qualifying_minutes = 0x270f;
        cars[other_car].qualifying_seconds = 0x270f;
        cars[other_car].qualifying_fraction = 0x270f;
        cars[other_car].grid_slot = grid_size - 1;
    }
    for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
        car_times[this_other_car].minutes = cars[this_other_car].qualifying_minutes;
        car_times[this_other_car].seconds = cars[this_other_car].qualifying_seconds;
        car_times[this_other_car].fraction = cars[this_other_car].qualifying_fraction;
    }
    for (other_car = 0; other_car < 0x27; other_car++) {
        other_fraction_8 = 0x2710;
        other_seconds_4 = other_fraction_8;
        the_other_minutes = other_seconds_4;
        for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
            if (time_is_faster(0, car_times[this_other_car].minutes, car_times[this_other_car].seconds, car_times[this_other_car].fraction, 0, the_other_minutes, other_seconds_4, other_fraction_8) != 0) {
                this_car = this_other_car;
                the_other_minutes = car_times[this_other_car].minutes;
                other_seconds_4 = car_times[this_other_car].seconds;
                other_fraction_8 = car_times[this_other_car].fraction;
            }
        }
        cars[this_car].grid_slot = other_car;
        car_times[this_car].minutes = 0x2710;
        car_times[this_car].seconds = 0x2710;
        car_times[this_car].fraction = 0x2710;
    }
}
