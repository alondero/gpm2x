/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00513270.

#include "network_state.h"

extern int sending_all_pit_stops;
int first_running_seat();
void send_pit_stops();
void show_pit_stops();

void send_all_pit_stops()
{
    int i;

    if (network.mode != 0) {
        if (network.player == 0) {
            sending_all_pit_stops = 1;
            for (i = 0; network.players > i; i++) {
                send_pit_stops(i, first_running_seat(i), 1);
            }
            sending_all_pit_stops = 0;
        }
    } else {
        show_pit_stops(0, 0, 1);
    }
}
