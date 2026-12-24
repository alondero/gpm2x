/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
#include "network_state.h"
#include "message_type.h"

int send_packet();

void send_wait_for_player(int value)
{
    struct {
        int page;
        int player;
    } page_packet;

    if (network.mode != 0) {
        page_packet.page = PAGE_WAIT_FOR_PLAYER;
        page_packet.player = value;
        send_packet(MSG_SHOW_PAGE, 0, TO_EVERYONE, 0, &page_packet.page, 8);
    }
}
