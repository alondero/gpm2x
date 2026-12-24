/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00520e70.

#include "network_state.h"
#include "coverage.h"
#include "message_type.h"

extern int coverage_queue_length[];
void send_packet();

void send_tv_events(void)
{
    int *out_2;
    int the_buffer[250];
    int the_counter;

    out_2 = the_buffer;
    if (network.mode != 0 && network.player == 0) {
        *out_2 = coverage_queue_length[0];
        out_2 += 1;
        for (the_counter = 0; the_counter < coverage_queue_length[0]; the_counter++) {
            *out_2 = tv_events[the_counter].kind;
            out_2 += 1;
            *out_2 = tv_events[the_counter].car;
            out_2 += 1;
            *out_2 = tv_events[the_counter].other_car;
            out_2 += 1;
        }
        send_packet(MSG_TV_EVENTS, 0, TO_GUESTS, 0, the_buffer, (out_2 - the_buffer) * sizeof(int));
    }
}
