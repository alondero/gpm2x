/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050c2f0.

#include "speed.h"
#include "car.h"

extern short car_count;
void work_out_performance();
void work_out_car_score();

void load_car_speeds(void)
{
    int seat_index;
    int the_car;
    int the_team;
    int i;

    the_car = 0;
    work_out_performance(1);
    for (; car_count > the_car; the_car++) {
        work_out_car_score(the_car);
        the_team = cars[the_car].team;
        seat_index = cars[the_car].seat;
        for (i = 0; i < 6; i++) {
            cars[the_car].corner_speed[i] =
                corner_speeds[the_team][seat_index].speed[i];
            cars[the_car].straight_speed[i] =
                straight_speeds[the_team][seat_index].speed[i];
        }
    }
}
