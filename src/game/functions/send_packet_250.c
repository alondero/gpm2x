/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050ad70.

#include "message_type.h"

extern int player_team;
int send_packet();

void send_packet_250()
{
    send_packet(MSG_START_TIMER, 0, TO_GUESTS, 0, &player_team, 2);
}
