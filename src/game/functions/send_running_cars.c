/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a9310.

#include "network_state.h"
#include "message_type.h"
#include "race_action.h"

extern char weather_now;
extern char target_weather;
extern short race_view_on;
extern unsigned short race_flags;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
unsigned int car_is_running(int car);
int send_car_action(int must_be_kept, int car, int action, unsigned int param_4, unsigned int param_5);

void send_running_cars(void)
{
    unsigned char *ptr;
    int this_car;
    struct {
        unsigned char count;
        unsigned char cars [39];
    } packet;

    ptr = packet.cars;
    if ((((network.mode != 0) && (network.player == 0)) && ((network.mode == 99 || (network.mode == 1)))
        ) && (race_view_on == 0)) {
        packet.count = 0;
        for (this_car = 0; this_car < 0x27; this_car = this_car + 1) {
            if (car_is_running(this_car) != 0) {
                *ptr = (unsigned char)this_car;
                ptr = ptr + 1;
                packet.count++;
            }
        }
        send_packet(MSG_RUNNING_CARS, 0, TO_GUESTS, 0, &packet.count, (int)ptr - (int)&packet.count);
    }
    if (((network.mode != 0) && (network.player == 0)) && ((race_flags & 8) == 0)) {
        send_car_action(1, 0, ACTION_WEATHER, (int)target_weather, (int)weather_now);
    }
}
