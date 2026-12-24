/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00533b50.

#include "network_state.h"
#include "message_type.h"

int send_packet();

void send_go_on()
{
    struct {
        int page;
        int value;
    } page_packet;

    if (network.mode != 0) {
        page_packet.page = PAGE_GO_ON;
        page_packet.value = 0;
        send_packet(MSG_SHOW_PAGE, 0, TO_OTHERS, 0, &page_packet.page, 8);
    }
}
