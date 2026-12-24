/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044c7c0.

#include "message_type.h"

void send_packet();

void FUN_0044c7c0(int param_1)
{
    int data;

    if (param_1 == 0) {
        send_packet(MSG_HOST_RESTARTS, 0, TO_OTHERS, 0, &data, 1);
    }
}
