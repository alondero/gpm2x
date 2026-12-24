/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ab2b0.

#include "network_state.h"
#include "result.h"
#include "message_type.h"

extern char weather_now;
extern char lap_record_broken;
extern int send_packet();

struct sent_time {
    char driver;
    char team;
    char car;
    char qualified;
    char minutes;
    char seconds;
    short fraction;
};

void send_qualifying_times(void)
{
    int time_9;
    int i;
    struct finisher slowest_6;
    struct {
        char count;
        char weather;
        char kind;
        char lap_record_broken;
        char minutes;
        char seconds;
        short fraction;
        struct sent_time rows[40];
    } times_packet;

    time_9 = 0;
    if (network.mode != 0 && network.player == 0) {
        for (i = 0; qualifying_times.count > i; i++) {
            times_packet.rows[i].driver = qualifying_times.rows[i].driver;
            times_packet.rows[i].team = qualifying_times.rows[i].team;
            times_packet.rows[i].minutes = qualifying_times.rows[i].minutes;
            times_packet.rows[i].seconds = qualifying_times.rows[i].seconds;
            times_packet.rows[i].fraction = qualifying_times.rows[i].fraction;
            times_packet.rows[i].car = qualifying_times.rows[i].car;
            times_packet.rows[i].qualified = qualifying_times.rows[i].qualified;
        }
        time_9 = qualifying_times.rows[0].fraction + (qualifying_times.rows[0].minutes * 0x3c + qualifying_times.rows[0].seconds) * 0x3e8;
        time_9 = time_9 * 0x6b;
        time_9 = time_9 / 0x64;
        slowest_6.minutes = time_9 / 0xea60;
        slowest_6.seconds = time_9 / 0x3e8 - slowest_6.minutes * 0x3c;
        slowest_6.fraction = time_9 % 0x3e8;
        times_packet.count = (char)qualifying_times.count;
        times_packet.weather = weather_now;
        times_packet.lap_record_broken = lap_record_broken;
        times_packet.kind = 1;
        times_packet.minutes = (char)slowest_6.minutes;
        times_packet.seconds = (char)slowest_6.seconds;
        times_packet.fraction = slowest_6.fraction;
        send_packet(MSG_QUALIFYING_TIMES, 0, TO_OTHERS, 0, (int)&times_packet, (qualifying_times.count + 1) * 8);
    }
}
