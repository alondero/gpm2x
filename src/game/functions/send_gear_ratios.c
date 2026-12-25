/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f160.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "chassis.h"
#include "message_type.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags, ...);

void send_gear_ratios(int team, int seat)
{
    struct {
        unsigned char team;
        unsigned char seat;
        unsigned char gears;
        unsigned char ratios[7];
    } packet_2;
    unsigned char this_counter;

    if (network.mode != 0) {
        packet_2.team = (unsigned char)team;
        packet_2.seat = (unsigned char)seat;
        packet_2.gears = chassis[team][seat].gears;
        for (this_counter = 0; this_counter < 7; this_counter++) {
            packet_2.ratios[this_counter] = chassis[team][seat].gear_ratio[this_counter];
        }
        send_packet(MSG_GEAR_RATIOS, 0, TO_OTHERS, 0, &packet_2.team, 10);
    }
}
