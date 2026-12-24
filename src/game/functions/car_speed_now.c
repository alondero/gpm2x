/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00494890.

#include "course.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern unsigned int car_is_stalled_on_grid;
extern unsigned int stalled_grid_car;
extern char car_has_stalled[];
extern unsigned char session_type;
int rand();

int car_speed_now(int car)
{
    int speed_2;
    int team;
    int the_car;
    struct chassis *car_chassis_j;
    int cars_ahead;

    team = (int)cars[car].team;
    car_chassis_j = &chassis[team][(unsigned int)cars[car].seat];
    if (session_type == 5) {
        if ((cars[car].lap < 1) &&
            (5 < cars[car].position)) {
            if (4000 < cars[car].speed) {
                cars[car].speed = 4000;
                return (int)cars[car].speed;
            }
        }
        else if ((cars[car].lap == 1) &&
            ((int)cars[car].track_position <
            cars[car].position * 0x32 + 700)) {
            cars[car].speed =
                10000 - cars[car].position * 100;
            return (int)cars[car].speed;
        }
    }
    else if (session_type == 4) {
        if ((cars[car].laps_since_pit == 0) ||
            (cars[car].track_position < 700)) {
            speed_2 = 10000 - cars[car].position * 300;
        }
        else {
            speed_2 = 7000;
        }
        if ((0 < cars[car].grid_slot) &&
            ((cars[car].laps_since_pit == 0 ||
            (cars[car].track_position < 1000)))) {
            cars_ahead = 1;
            if ((car_is_stalled_on_grid != 0) &&
                (cars[car].grid_slot - 1 ==
                (int)cars[stalled_grid_car].grid_slot)) {
                cars_ahead = 2;
            }
            if (!(0 < (int)cars[car].grid_slot - cars_ahead)) {
            }
            else {
                for (the_car = 0; the_car < 0x26; the_car = the_car + 1) {
                    if ((int)cars[car].grid_slot - cars_ahead ==
                        (int)cars[the_car].grid_slot) break;
                }
                if (8 < cars[the_car].status) {
                    cars_ahead = cars_ahead + 1;
                    if (!(0 < (int)cars[car].grid_slot - cars_ahead)) goto LAB_00494e88;
                    for (the_car = 0; the_car < 0x26; the_car = the_car + 1) {
                        if ((int)cars[car].grid_slot - cars_ahead ==
                            (int)cars[the_car].grid_slot) break;
                    }
                }
                if ((car_has_stalled[the_car] == 0) && (the_car < 0x26)) {
                    if (cars[the_car].laps_since_pit ==
                        cars[car].laps_since_pit) {
                        if ((int)cars[the_car].track_position <=
                            cars[car].track_position + 0x30) {
                            speed_2 = 0;
                        }
                    }
                    else if (cars[the_car].laps_since_pit <
                        cars[car].laps_since_pit) {
                        speed_2 = 0;
                    }
                    else if ((int)cars[the_car].track_position + course.point_count * 2 <=
                        cars[car].track_position + 0x30) {
                        speed_2 = 0;
                    }
                }
            }
        }
    LAB_00494e88:
        cars[car].speed = speed_2;
        return (int)cars[car].speed;
    }
    speed_2 = (int)cars[car].speed;
    if ((cars[car].gear == 0) &&
        ((car_chassis_j->driver_aids & 2) != 0)) {
        speed_2 += (int)((unsigned int)teams[team].line_progress[1] * 100 + 500);
    }
    speed_2 += cars[car].score;
    if ((session_type == 5) && (cars[car].laps_since_pit < 1)) {
        speed_2 -= 0x514;
    }
    if ((session_type == 5) && (cars[car].laps_since_pit == 1)) {
        speed_2 -= 800;
    }
    if (((session_type == 5) && (cars[car].laps_since_pit == 2)) &&
        (2 < cars[car].lap)) {
        speed_2 -= 400;
    }
    if (cars[car].braking == 1) {
        switch(drivers[cars[car].driver].quickness) {
        case 0:
            speed_2 -= 1000;
            break;
        case 1:
            speed_2 -= 500;
            break;
        case 2:
            speed_2 -= 200;
            break;
        case 3:
            speed_2 -= 100;
            break;
        default:
            break;
        }
    }
    if ((1 < cars[car].lap) &&
        ((cars[car].lane_marker == 0x71 ||
        (cars[car].lane_marker == 0x72)))) {
        speed_2 += drivers[cars[car].driver].overtaking * 100;
    }
    if ((drivers[cars[car].driver].morale == 0) &&
        (1 < cars[car].lap)) {
        speed_2 -= 500;
    }
    if (cars[car].orders == 4) {
        speed_2 += 500;
        if ((((rand() * 1000) / 0x7fff) == 0) && (cars[car].pit_wish < 2)) {
            cars[car].pit_wish = 2;
        }
    }
    if (speed_2 < 3000) {
        speed_2 = 4000;
    }
    return speed_2;
}
