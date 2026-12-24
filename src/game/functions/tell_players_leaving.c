/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504ca0.

#include "network_state.h"
#include "message_type.h"

extern int menus_are_on[];
extern int link_is_blocked;
int close_chat_window();
int send_packet();

int tell_players_leaving()
{
    close_chat_window();
    if (network.mode != 0) {
        send_packet(MSG_PLAYER_LEFT, 0, TO_OTHERS, 0, menus_are_on, 1);
    }
    link_is_blocked = 0;
    return 1;
}
