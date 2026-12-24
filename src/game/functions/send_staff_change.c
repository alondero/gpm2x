/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504890.

#include "network_state.h"
#include "message_type.h"

extern char unsaved_changes;
int send_packet();

void send_staff_change(int team, int department, int value_1, int races)
{
    char data[4];

    unsaved_changes = 1;
    if (network.mode != 0) {
        data[0] = team;
        data[1] = department;
        data[2] = value_1;
        data[3] = races;
        send_packet(MSG_SUPPLIER_OR_DRIVERS, 0, TO_OTHERS, 0, data, 4);
    }
}
