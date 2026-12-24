/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00531890.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "car.h"
#include "message_type.h"

unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int send_fast_packet(unsigned int type, void *data, size_t size, int param_4);
int car_is_running(int car);

void send_car_places(int kind, unsigned int target)
{
    unsigned char *out;
    unsigned int loop;
    struct {
        char count;
        char type;
        unsigned char payload[154];
    } this_packet;

    out = this_packet.payload;
    this_packet.count = 0;
    if (kind == 2) {
        this_packet.type = 1;
    }
    else {
        this_packet.type = (unsigned char)kind;
    }
    for (loop = 0; (int)loop < 0x27; loop = loop + 1) {
        if ((((car_is_running(loop) != 0) &&
            (cars[loop].hidden == 0)) ||
            (loop == 0)) || (loop == 0x10)) {
            *out = (unsigned char)cars[loop].heading | (unsigned char)((loop & 0xf) << 4);
            out = out + 1;
            *out = (unsigned char)((int)cars[loop].x / 3);
            out = out + 1;
            *out = (unsigned char)((int)cars[loop].y / 2);
            out = out + 1;
            if ((car_is_running(loop) != 0) &&
                (cars[loop].hidden == 0)) {
                *out = cars[loop].state;
                out = out + 1;
            }
            else {
                *out = 0x8d;
                out = out + 1;
            }
            this_packet.count++;
        }
    }
    if ((network.mode == 99) || (network.mode == 1)) {
        send_fast_packet(MSG_CAR_PLACES, &this_packet.count, (int)out - (int)&this_packet.count, 1);
    }
    else if (kind == 2) {
        send_packet(MSG_KEPT_CAR_PLACES, 0, target, 0, &this_packet.count, (int)out - (int)&this_packet.count);
    }
    else {
        send_packet(MSG_CAR_PLACES, 0, target, 0, &this_packet.count, (int)out - (int)&this_packet.count);
    }
}
