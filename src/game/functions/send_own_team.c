/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005040e0.

#include "packet.h"
#include "network_state.h"
#include "message_type.h"

void send_own_team_to_master();

void send_own_team()
{
    struct packet_header packet;

    if (network.mode != 0) {
        if (network.player == 0) {
            packet.type = MSG_TEAM_BEFORE_RACE;
            packet.player = 0;
            network.packet_handler(&packet, 0);
        } else {
            send_own_team_to_master();
        }
    }
}
