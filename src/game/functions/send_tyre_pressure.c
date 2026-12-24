/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f100.

#include "network_state.h"
#include "chassis.h"
#include "message_type.h"

int send_packet();

void send_tyre_pressure(int team, int seat)
{
    int data[3];

    if (network.mode != 0) {
        data[0] = team;
        data[1] = seat;
        data[2] = *(short *)((char *)&chassis[team][0].tyre_pressure + seat * 144);
        send_packet(MSG_TYRE_PRESSURE, 0, TO_OTHERS, 0, data, 0xc);
    }
}
