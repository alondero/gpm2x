/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00508fc0.

#include "network_state.h"
#include "message_type.h"

extern char link_packet[];
int memcpy();
int write_link_packet();
int send_packet();

void send_fast_packet(int type, int data, int size, int to_all)
{
    if (network.mode == 0x63 || network.mode == 1) {
        link_packet[0] = type;
        memcpy(&link_packet[1], data, size);
        if (to_all != 0) {
            write_link_packet(6, size + 1);
        } else {
            write_link_packet(5, size + 1);
        }
    } else {
        send_packet(type, 0, TO_OTHERS, 0, data, size);
    }
}
