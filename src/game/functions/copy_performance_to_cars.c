/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005235a0.

#include "network_state.h"
#include "car.h"
#include "chassis.h"

extern unsigned short race_flags;

void copy_performance_to_cars(void)
{
    int gear_ratios_a[7];
    struct chassis *the_car_chassis;
    int other_car;
    int this_gear;
    int the_other_gear;
    int speed_above;

    other_car = 0;
    if ((network.mode != 0) && (network.player != 0) && ((race_flags & 8) == 0)) {
        goto function_end;
    }
    {
        for (; other_car < 0x27; other_car = other_car + 1) {
            the_car_chassis = &chassis[cars[other_car].team][(unsigned int)cars[other_car].seat];
            cars[other_car].brake_slowdown =
                (unsigned short)the_car_chassis->corner_penalty;
            cars[other_car].base_brake_slowdown =
                (unsigned short)the_car_chassis->corner_penalty;
            cars[other_car].acceleration =
                (unsigned short)the_car_chassis->acceleration;
            cars[other_car].top_gear = (unsigned char)the_car_chassis->gears - 1;
            this_gear = (unsigned int)cars[other_car].top_gear;
            if (6 < this_gear) {
                this_gear = 4;
            }
            cars[other_car].speed = 0;
            cars[other_car].gear = 0;
            cars[other_car].revs = 0;
            gear_ratios_a[0] = 0;
            for (the_other_gear = 1; the_other_gear <= (int)this_gear; the_other_gear = the_other_gear + 1) {
                gear_ratios_a[the_other_gear] = (int)the_car_chassis->gear_ratio[the_other_gear];
            }
            speed_above = the_car_chassis->top_speed - 7000;
            for (the_other_gear = 1; the_other_gear <= (int)this_gear; the_other_gear = the_other_gear + 1) {
                cars[other_car].gear_speeds[the_other_gear].fastest =
                    (gear_ratios_a[the_other_gear] * speed_above) / gear_ratios_a[this_gear] + 7000;
                if (cars[other_car].gear_speeds[the_other_gear].fastest < 2000) {
                    cars[other_car].gear_speeds[the_other_gear].slowest = 100;
                }
                else {
                    cars[other_car].gear_speeds[the_other_gear].slowest =
                        cars[other_car].gear_speeds[the_other_gear].fastest - 2000;
                }
            }
            cars[other_car].gear_speeds[this_gear].fastest =
                (int)the_car_chassis->top_speed;
            cars[other_car].gear_speeds[0].fastest = 7000;
            cars[other_car].gear_speeds[0].slowest = 0;
        }
    }
function_end:
    ;
}
