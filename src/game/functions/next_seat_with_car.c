/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f9db0.

#include "car.h"
#include "chassis.h"
#include "driver.h"

extern int test_team;
extern short player_team;
int find_driver(unsigned int team, unsigned int seat);

int next_seat_with_car(int seat)
{
    int this_loop;
    int seat_index;
    int the_driver_number;

    this_loop = 0;
    for (this_loop = 1; this_loop < 4; this_loop++) {
        seat_index = this_loop + seat;
        if (2 < seat_index) {
            seat_index = seat_index - 3;
        }
        the_driver_number = find_driver((int)player_team, seat_index);
        if (the_driver_number == 0) goto loop_end;
        if (((drivers[the_driver_number - 1].absence_races == 0) &&
            (chassis[player_team][seat_index].season_built >= 0)) &&
            (chassis[player_team][seat_index].engine_fitted != 0)) {
            cars[test_team * 3 + seat_index].status = STATUS_PRACTICE;
            cars[test_team * 3 + seat_index].state = CAR_RUNNING;
            return seat_index;
        }
    loop_end:
        ;
    }
    return -1;
}
