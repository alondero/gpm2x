/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005022a0.

#include "message_type.h"

void send_packet();

void send_three_numbers(int first, int second, int third)
{
    int data[3];

    data[0] = first;
    data[1] = second;
    data[2] = third;
    send_packet(MSG_DRIVER_ATTRIBUTE, 0, TO_HOST, 0, data, 0xc);
}
