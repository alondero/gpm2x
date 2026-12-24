/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a340.

#include "network_state.h"
#include "message_type.h"

void send_packet();

void send_save_choice(int target, int first, int second, int third)
{
    int data[3];

    if (network.mode != 0) {
        data[0] = first;
        data[1] = second;
        data[2] = third;
        send_packet(MSG_LOAD_NOTICE, 0, target, 0, data, 0xc);
    }
}
