/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a5140.

#include "network_state.h"
#include "message_type.h"

extern int active_control;
int show_transport_page();
int send_packet();

void banned_teams_page_action()
{
    int data;

    if (network.mode != 0 && network.player == 0) {
        data = PAGE_TRANSPORT;
        send_packet(MSG_SHOW_PAGE, 0, TO_OTHERS, 0, &data, 4);
    }
    if (active_control != 0) {
        show_transport_page();
    }
}
