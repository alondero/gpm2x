/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cbb90.

#include "network_state.h"
#include "team.h"
#include "message_type.h"

unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_event(unsigned char type, unsigned char team, unsigned char value_2, int first_value, ...)
{
    unsigned char the_counter;
    int *cursor_4;
    int the_value;
    struct {
        unsigned char type;
        unsigned char team;
        unsigned char value;
        int values[10];
    } event_packet;

    the_counter = 0;
    if ((teams[(unsigned int)team].control != 1) || (team == 0)) {
    }
    else {
        event_packet.type = type;
        event_packet.team = team;
        event_packet.value = value_2;
        cursor_4 = &first_value;
        do {
            cursor_4 = cursor_4 + 1;
            the_value = cursor_4[-1];
            event_packet.values[the_counter] = the_value;
            the_counter++;
        } while (the_value != -1 && (unsigned int)the_counter < 10);
        cursor_4 = 0;
        if (network.mode != 0) {
            send_packet(MSG_EVENT, 0, team, 0, &event_packet.type, 0x2c);
        }
    }
}
