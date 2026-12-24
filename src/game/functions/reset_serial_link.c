/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00508030.

#include "network_state.h"
#include "network.h"

extern unsigned char has_baton;
extern int baton_wait_ticks;
extern unsigned char file_send_failures;
extern int packet_count;
extern int baton_hold_ticks;
extern int ticks_without_baton;
extern unsigned char unanswered_packets;

void reset_serial_link()
{
    baton_hold_ticks = 0xa;
    baton_wait_ticks = 0xa;
    ticks_without_baton = 0;
    packet_count = 0;
    file_send_failures = 0;
    unanswered_packets = 0;
    if (link_players[network.player].is_host == 1) {
        has_baton = 1;
    } else {
        has_baton = 0;
    }
}
