/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00531520.

#include "car.h"
#include "message_type.h"

int write_car_setup_bytes();
void send_fast_packet(int type, int data, int size, int param_4);

void send_team_cars(int record)
{
    unsigned char *out_2;
    unsigned char the_buffer[152];
    int the_pos;
    int the_seat;

    out_2 = the_buffer;
    *out_2 = record;
    out_2++;
    for (the_seat = 0; the_seat < 3; the_seat++) {
        the_pos = (int)&cars[record * 3 + the_seat];
        out_2 = (unsigned char *)write_car_setup_bytes(the_pos, out_2);
    }
    send_fast_packet(MSG_TEAM_CARS, the_buffer, (int)out_2 - (int)the_buffer, 1);
}
