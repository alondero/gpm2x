/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f080.

#include "network_state.h"
#include "chassis.h"
#include "message_type.h"

int send_packet();

void send_wing_angles(int team, int seat)
{
    char data[4];

    if (network.mode != 0) {
        data[0] = team;
        data[1] = seat;
        data[2] = *((char *)&chassis[team][0].front_wing + seat * 144);
        data[3] = *((char *)&chassis[team][0].rear_wing + seat * 144);
        send_packet(MSG_WING_ANGLES, 0, TO_OTHERS, 0, data, 4);
    }
}
