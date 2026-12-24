/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00523930.

#include "course.h"
#include "track.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern unsigned char session_type;
int car_in_place(int place);

void set_car_speed(int car)
{
    unsigned int the_gear;
    struct chassis *car_chassis;
    int this_target;
    int the_speed;

    car_chassis = &chassis[cars[car].team][(unsigned int)cars[car].seat];
    this_target = (int)course.points[(int)cars[car].track_position >> 1].speed;
    if (cars[car].braking == 1) {
        this_target = this_target - cars[car].brake_slowdown;
    }
    if (((session_type == 5) && (cars[car].laps_since_pit <= 1)) &&
        (cars[car].track_position < course.point_count >> 1)) {
        cars[car].revs =
            cars[car].revs +
            cars[car_in_place(0)].acceleration * 4;
        this_target = (int)course.points[0].speed;
    }
    cars[car].revs =
        cars[car].revs +
        (int)cars[car].acceleration;
    if (teams[cars[car].team].control == 1) {
        switch (car_chassis->gears) {
        case 6:
            cars[car].revs =
                cars[car].revs -
                ((int)cars[car].acceleration >> 2);
            break;
        case 5:
            cars[car].revs =
                cars[car].revs -
                ((int)cars[car].acceleration >> 1);
            break;
        case 4:
            cars[car].revs =
                cars[car].revs -
                ((((int)cars[car].acceleration >> 2) >> 2) + ((int)cars[car].acceleration >> 1));
            if (current_track.wing_angle == 0) {
                cars[car].revs =
                    cars[car].revs -
                    ((int)cars[car].acceleration >> 2);
            }
            break;
        }
    }
    if (14000 < cars[car].revs) {
        if (cars[car].gear <
            cars[car].top_gear) {
            cars[car].gear++;
            cars[car].revs = 8000;
            if (teams[cars[car].team].control == 1) {
                if (current_track.wing_angle == 0) {
                    if (car_chassis->gears == 5) {
                        cars[car].revs = 2000;
                    }
                    else if (car_chassis->gears == 4) {
                        cars[car].revs = 1000;
                    }
                }
                else if (car_chassis->gears == 4) {
                    cars[car].revs = 4000;
                }
            }
        }
        else if (16000 < cars[car].revs) {
            cars[car].revs = 16000;
        }
    }
    the_gear = (unsigned int)cars[car].gear;
    the_speed = cars[car].gear_speeds[the_gear].slowest +
        (unsigned int)((cars[car].gear_speeds[the_gear].fastest -
        cars[car].gear_speeds[the_gear].slowest) *
        cars[car].revs) / 16000;
    if (this_target < the_speed) {
        if (cars[car].gear_speeds[the_gear].slowest < this_target) {
            if (700 < the_speed) {
                the_speed = the_speed - 700;
            }
            while ((the_speed < cars[car].gear_speeds[the_gear].slowest) &&
                (0 < (int)the_gear)) {
                the_gear = the_gear - 1;
            }
            cars[car].gear = (unsigned char)the_gear;
            cars[car].revs =
                ((the_speed - cars[car].gear_speeds[the_gear].slowest) * 16000) /
                (cars[car].gear_speeds[the_gear].fastest -
                cars[car].gear_speeds[the_gear].slowest);
        }
        else {
            while ((this_target < cars[car].gear_speeds[the_gear].slowest) &&
                (0 < (int)the_gear)) {
                the_gear = the_gear - 1;
            }
            cars[car].gear = (unsigned char)the_gear;
            if (cars[car].revs == 0) {
                cars[car].revs = 1;
            }
            else {
                cars[car].revs =
                    ((this_target - cars[car].gear_speeds[the_gear].slowest) * 16000) /
                    (cars[car].gear_speeds[the_gear].fastest -
                    cars[car].gear_speeds[the_gear].slowest);
            }
            if (cars[car].revs < 1000) {
                cars[car].revs = 1000;
            }
        }
    }
    the_speed = cars[car].gear_speeds[the_gear].slowest +
        (unsigned int)((cars[car].gear_speeds[the_gear].fastest -
        cars[car].gear_speeds[the_gear].slowest) *
        cars[car].revs) / 16000;
    cars[car].speed = (short)the_speed;
}
