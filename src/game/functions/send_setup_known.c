/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046efc0.

#include "network_state.h"
#include "team.h"
#include "message_type.h"

extern int unused_0;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_setup_known(unsigned int team, unsigned int seat)
{
    unsigned char the_packet[10];
    int j;

    if (((network.mode != 0) && (network.player == 0)) && (teams[team].control == 1))
    {
        the_packet[0] = (unsigned char)team;
        the_packet[1] = (unsigned char)seat;
        for (j = 0; j < 6; j = j + 1) {
            the_packet[j + 2] = teams[team].setup_is_known[j][seat];
        }
        send_packet(MSG_SETUP_KNOWN, 0, team, 0, the_packet, 10);
    }
}
