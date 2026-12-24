/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051f4e0.

#include "course.h"
#include "car.h"

void put_car_in_pit(int car, int team)
{
    cars[car].x =
        course.pit_points[course.pit_places[team]].x - 4;
    cars[car].pit_x =
        cars[car].x;
    cars[car].y =
        course.pit_points[course.pit_places[team]].y - 4;
    cars[car].pit_y =
        cars[car].y;
    cars[car].heading =
        course.pit_points[course.pit_places[team]].heading;
    cars[car].unread_02c = 0;
    cars[car].pit_position = course.pit_places[team] + 1;
    cars[car].pit_progress =
        (short)((cars[car].pit_position * 0xbe) / course.pit_point_count);
}
