/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050bbd0.

#include "car.h"

extern short focus_car;
int team_car();

int next_running_seat(int mode, int start)
{
    int seat_index;
    int other_car;
    int i;
    int this_car;

    i = 0;
    this_car = focus_car;
    focus_car = 0xffff;
    for (; i < 3; i++) {
        seat_index = i + start;
        if (seat_index > 2) {
            seat_index -= 3;
        }
        other_car = team_car(seat_index, mode);
        if (focus_car != other_car && cars[other_car].status < STATUS_NOT_RUNNING) {
            focus_car = this_car;
            return seat_index;
        }
    }
    focus_car = this_car;
    return start;
}
