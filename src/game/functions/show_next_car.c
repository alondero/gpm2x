/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a1d00.

#include "car.h"

extern short race_team;
extern short focus_car;
extern unsigned short race_flags;
extern short race_seat;
int team_car(int seat, int team);
int next_running_seat(unsigned int team, int seat);

void show_next_car(void)
{
    int this_second_car;
    int next_car;
    int third_car_2;
    int original_9;
    int the_first_car;
    int seat;

    seat = (int)race_seat;
    next_car = (int)focus_car;
    original_9 = (int)focus_car;
    focus_car = -1;
    seat = seat + 1;
    if (seat == 3) {
        seat = 0;
    }
    else if ((seat == 2) && ((race_flags & 8) == 0)) {
        third_car_2 = team_car(2, (int)race_team);
        the_first_car = team_car(0, (int)race_team);
        this_second_car = team_car(1, (int)race_team);
        if ((int)focus_car != the_first_car) {
            if (((int)focus_car != this_second_car) &&
                (((cars[the_first_car].status < STATUS_NOT_RUNNING) &&
                (cars[this_second_car].status < STATUS_NOT_RUNNING)) ||
                (8 <= cars[third_car_2].status))) {
                seat = 0;
            }
        }
    network_candidate_done:
        ;
    }
    seat = next_running_seat((int)race_team, seat);
    next_car = team_car(seat, (int)race_team);
    if (next_car == -1) {
        focus_car = (short)original_9;
    }
    else {
        focus_car = (short)next_car;
        race_seat = (short)seat;
    }
}
