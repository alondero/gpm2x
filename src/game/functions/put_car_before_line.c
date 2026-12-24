/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050c940.

#include "course.h"
#include "car.h"

extern short track_points;
void FUN_0049d630();

void put_car_before_line(int car, int distance)
{
    *(short *)(((int)&cars[car]) + 4) = track_points - distance;
    *(short *)(((int)&cars[car]) + 0x28) = 0;
    *(short *)(((int)&cars[car]) + 0x7a) = 0;
    *(short *)(((int)&cars[car]) + 6) = 8;
    *(short *)(((int)&cars[car]) + 0x1a) = -1;
    cars[car].x = course.points[*(short *)(((int)&cars[car]) + 4) >> 1].x - 4;
    *(short *)(((int)&cars[car]) + 2) = course.points[*(short *)(((int)&cars[car]) + 4) >> 1].y - 4;
    FUN_0049d630(car);
}
