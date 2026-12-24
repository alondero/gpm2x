/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6660.

#include "network_state.h"
#include "message_type.h"

extern int pressed_key;
int move_tag_player();
int send_packet();

void tag_page_key()
{
    int data[3];

    if (network.player == 0) {
        move_tag_player(network.player, pressed_key);
    } else {
        data[0] = 3;
        data[1] = network.player;
        data[2] = pressed_key;
        send_packet(MSG_TAG_INPUT, 0, TO_HOST, 0, data, 0xc);
    }
}
