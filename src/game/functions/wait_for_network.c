/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00507f90.

#include "network_state.h"

extern int dde_waiting;
int set_cursor();
int wait_for_messages();

void wait_for_network(int timeout)
{
    int cursor;

    if (network.mode == 0x63 || network.mode == 1) {
        cursor = set_cursor(0x7f02);
        dde_waiting = 1;
        wait_for_messages(timeout);
        dde_waiting = 0;
        set_cursor(cursor & 0xffff);
    }
}
