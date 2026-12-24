/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537620.

#include "network_state.h"
#include "packet.h"
#include "message_type.h"

extern int poked_packet;
extern int dde_conversation;
extern int can_send_string;
int __stdcall DdeGetData(int, int, int, int);
int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
int allocate();
void wait_for_network();
void send_dde_packet();
void release();
void link_event();

void receive_dde_packet(int data)
{
    char *the_ptr;
    int size_n;
    int this_type;
    int the_zero2;
    struct packet_header *the_scan;
    int this_zero;
    int the_service;

    size_n = DdeGetData(data, 0, 0, 0);
    if (allocate(&the_ptr, size_n) == 0) {
        DdeGetData(data, the_ptr, size_n, 0);
        this_type = *the_ptr;
        if (network.player != this_type) {
            the_scan = (struct packet_header *)(the_ptr + 1);
            if (the_scan->type != MSG_CONTRACT_AND_DRIVER && the_scan->type != MSG_SUPPLIER_OR_DRIVERS) {
            } else {
                wait_for_network(0x5dc);
            }
            send_dde_packet(*the_ptr, the_ptr, size_n);
            release(&the_ptr);
            goto done;
        }
        poked_packet = 0;
        this_type = 1;
        link_event(this_type + the_ptr, this_type + the_ptr + 0x12);
        release(&the_ptr);
    }
    if (network.player != 0 && poked_packet == 0) {
        the_service = network.player;
        this_zero = 0;
        the_zero2 = 0;
        DdeClientTransaction((int)&the_service, 4, dde_conversation, can_send_string, 1, 0x4090, -1, 0);
    }
done:
    ;
}
