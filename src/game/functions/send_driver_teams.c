/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042b430.

#include "network_state.h"
#include "driver.h"
#include "message_type.h"

unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_driver_teams(void)
{
    struct {
        unsigned char team;
        unsigned char change;
        unsigned char unread;
        unsigned char seats[81];
    } seats_packet;
    int index;
    unsigned char *cursor_2;

    if (network.mode != 0) {
        cursor_2 = seats_packet.seats;
        seats_packet.team = 0;
        seats_packet.change = 6;
        seats_packet.unread = 0;
        for (index = 0; index < 0x4e; index = index + 1) {
            *cursor_2 = drivers[index].team << 2 | drivers[index].seat;
            cursor_2 = cursor_2 + 1;
        }
        send_packet(MSG_SUPPLIER_OR_DRIVERS, 0, TO_OTHERS, 0, &seats_packet.team, 0x53);
    }
}
