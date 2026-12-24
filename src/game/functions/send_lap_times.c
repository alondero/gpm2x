/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052e2d0.

#include "network_state.h"
#include "lap.h"
#include "car.h"
#include "message_type.h"

extern unsigned char lap_time_watchers;
extern unsigned char session_type;
int car_in_place(int place);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_lap_times(void)
{
    struct lap_time *the_lap;
    int car;
    struct {
        unsigned char count;
        unsigned char values[351];
    } laps_packet_4;
    unsigned char *packet_end;
    int the_place;

    packet_end = laps_packet_4.values;
    if (((network.mode != 0) && (network.player == 0)) && (session_type == 5)) {
        laps_packet_4.count = 0;
        for (the_place = 0; the_place < 0x1a; the_place = the_place + 1) {
            car = car_in_place(the_place);
            if (cars[car].position == the_place) {
                the_lap = &race_time_at_lap[car][cars[car].lap - 1];
                *packet_end = (unsigned char)car;
                packet_end = packet_end + 1;
                *packet_end = cars[car].laps_since_pit;
                packet_end = packet_end + 1;
                *packet_end = cars[car].lap;
                packet_end = packet_end + 1;
                if ((the_lap->minutes == the_lap->seconds) && ((the_lap->minutes == 0 && (1 < cars[car].lap))))
                {
                    *packet_end = 0x85;
                    packet_end = packet_end + 1;
                }
                else {
                    *packet_end = cars[car].state;
                    packet_end = packet_end + 1;
                }
                *packet_end = the_lap->hours;
                packet_end = packet_end + 1;
                *packet_end = the_lap->minutes;
                packet_end = packet_end + 1;
                *packet_end = the_lap->seconds;
                packet_end = packet_end + 1;
                *packet_end = the_lap->fraction;
                packet_end = packet_end + 1;
                *packet_end = (char)(the_lap->fraction >> 8);
                packet_end = packet_end + 1;
                laps_packet_4.count++;
            }
            else {
                goto first_scan_done;
            }
        }
    first_scan_done:
        for (the_place = 1; network.players > the_place; the_place = the_place + 1) {
            if ((((unsigned int)lap_time_watchers) & (1 << *(&the_place))) != 0) {
                send_packet(MSG_LAP_TIMES, 0, the_place, 0, &laps_packet_4.count, (int)packet_end - (int)&laps_packet_4.count);
            }
        }
    }
}
