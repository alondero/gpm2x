/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6240.

#include "popup.h"
#include "message_type.h"

extern int tag_player_it;
void send_packet();
int memcpy();

void send_tag_players()
{
    char data[64];

    *(int *)&data[0] = 2;
    *(int *)&data[4] = tag_player_it;
    memcpy(&data[8], &tag_players[0], 0x30);
    send_packet(MSG_TAG_PLAYERS, 0, TO_EVERYONE, 0, data, 0x40);
}
