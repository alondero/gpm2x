/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046d070.

#include "network_state.h"
#include "message_type.h"
#include "race_action.h"

int pack_car_setup();
int send_packet();

void send_car_setup(int target, int team, int seat)
{
    char data[128];
    int the_data;

    the_data = (int)data;
    if (network.mode != 0) {
        *(int *)&data[0] = 0;
        *(int *)&data[4] = ACTION_CAR_SETUP;
        *(int *)&data[8] = team;
        *(int *)&data[12] = seat;
        the_data = pack_car_setup(&data[16], team, seat);
    }
    send_packet(MSG_CAR_ACTION, 0, target, 0, data, 0x80);
}
