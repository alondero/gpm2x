/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049bad0.

#include "car.h"

extern short car_count;

void line_up_cars(int car)
{
    int the_car;

    the_car = 0;
    goto test;
loop:
    cars[the_car].unread_010 = 0;
    the_car = the_car + 1;
test:
    if (the_car < car_count) goto loop;
    cars[the_car].state = CAR_OUT;
    cars[car].heading = 0xc;
    cars[car].x = car * 0xc + 0x14;
    cars[car].y = 0x186;
}
