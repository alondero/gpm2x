/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049b730.

#include "car.h"

extern int unused_0;
extern int unused_1;
extern short car_ahead;
extern short car_count;
extern int points_are_close();

char find_car_in_front(int car, int other_x, int other_y)
{
    int reach;
    int the_car;

    reach = 3;
    if (cars[car].state == CAR_WRECKED || cars[car].state == CAR_OFF_TRACK) {
        return 0;
    }
    switch (cars[car].heading) {
    case 2:
        other_x -= reach;
    case 0:
    case 1:
    case 0xf:
        other_y += reach;
        break;
    case 6:
        other_x -= reach;
    case 7:
    case 8:
    case 9:
        other_y -= reach;
        break;
    case 0xa:
        other_y -= reach;
    case 3:
    case 4:
    case 5:
        other_x -= reach;
        break;
    case 0xe:
        other_y += reach;
    case 0xb:
    case 0xc:
    case 0xd:
        other_x += reach;
        break;
    }
    if (other_x < 0) {
        other_x = 0;
    }
    if (other_y < 0) {
        other_y = 0;
    }
    if (other_x > 0x27e) {
        other_x = 0x27e;
    }
    if (other_y > 0x1b7) {
        other_y = 0x1b7;
    }
    for (the_car = 0; car_count > the_car; the_car++) {
        if (cars[the_car].status >= STATUS_NOT_RUNNING) {
            continue;
        }
        if (cars[the_car].state == CAR_STARTING) {
            continue;
        }
        if (cars[the_car].state == CAR_FINISHED) {
            continue;
        }
        if (cars[the_car].state == CAR_OUT) {
            continue;
        }
        if (cars[the_car].state == CAR_IN_GARAGE) {
            continue;
        }
        if (cars[the_car].state == CAR_IN_PIT) {
            continue;
        }
        if (cars[the_car].state == CAR_ON_GRID) {
            continue;
        }
        if (cars[the_car].state == CAR_NOT_IN_SESSION) {
            continue;
        }
        if (car == the_car) {
            continue;
        }
        if (cars[the_car].hidden != 0) {
            continue;
        }
        if (points_are_close(cars[the_car].x, cars[the_car].y, other_x, other_y, 5) == 1) {
            car_ahead = the_car;
            return 1;
        }
    }
    return 0;
}
