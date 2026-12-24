/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00489dd0.

#include "transport.h"
#include "car.h"

extern unsigned short focus_car;
extern unsigned char session_type;
extern unsigned short race_flags;
extern unsigned short cars_on_track;
int put_car_in_garage(unsigned char car);
int team_car(int seat, int team);

void start_car_on_track(int seat, int team)
{
    int the_original;
    int unused_1;
    int this_result;
    int unused_c;

    unused_1 = 0;
    unused_c = 0;
    the_original = (short)focus_car;
    if (team == 0x10) {
        return;
    }
    focus_car = 0xffff;
    this_result = team_car(seat, team);
    focus_car = (short)the_original;
    if (this_result == -1) {
        seat = 2;
        focus_car = 0xffff;
        this_result = team_car(seat, team);
        focus_car = (short)the_original;
        if (this_result == -1) {
            return;
        }
    }
    ++cars_on_track;
    if ((cars[this_result].state == CAR_FINISHED) || ((race_flags & 8) != 0)) {
        put_car_in_garage(this_result);
    }
    if (session_type == 1) {
        cars[this_result].pit_lap[0] = 0x12;
        cars[this_result].pit_lap[1] = 0xff;
        cars[this_result].pit_lap[2] = 0xff;
        cars[this_result].pit_lap[3] = 0xff;
        cars[this_result].lap_target = 0x3c;
    }
    else {
        cars[this_result].pit_lap[0] = 3;
        cars[this_result].pit_lap[1] = 6;
        cars[this_result].pit_lap[2] = 9;
        cars[this_result].lap_target = 0xc;
    }
    cars[this_result].flags =
        (unsigned short)((int)cars[this_result].flags & -0x11);
    cars[this_result].state = CAR_IN_PIT;
    ++team_transport[team].cars_sent_out;
}
