/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00526e60.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "team.h"
#include "message_type.h"

extern short focus_car;
int team_car(int seat, int team);
int wait_for_network(unsigned int timeout);
int send_fast_packet(unsigned int type, void *data, size_t size, int param_4);
int next_running_seat_after(unsigned int team, int seat);

void choose_race_drivers(void)
{
    unsigned char data [44];
    unsigned char *this_data;
    int car;
    int team;
    int c;
    int car_2;
    int other_seat;

    car_2 = (int)focus_car;
    if ((network.mode != 0) && (network.player != 0)) {
    }
    else {
        for (team = 0; team < 0xd; team = team + 1) {
            other_seat = 2;
            for (c = 0; c < 3; c = c + 1) {
                other_seat = next_running_seat_after(team, other_seat);
                if (other_seat == 2) {
                    car = -1;
                }
                else {
                    focus_car = -1;
                    car = team_car(other_seat, team);
                    if ((c != 0) && (teams[team].race_driver[0] == car)) {
                        car = -1;
                    }
                }
                teams[team].race_driver[c] = (unsigned char)car;
            }
        }
        if ((network.mode != 0) && (network.player == 0)) {
            this_data = data;
            for (team = 0; team < 0xe; team = team + 1) {
                *this_data = teams[team].race_driver[0];
                this_data = this_data + 1;
                *this_data = teams[team].race_driver[1];
                this_data = this_data + 1;
                *this_data = teams[team].race_driver[2];
                this_data = this_data + 1;
            }
            send_fast_packet(MSG_RACE_DRIVERS, data, 0x2a, 0);
            wait_for_network(0x5dc);
        }
        focus_car = (short)car_2;
    }
}
