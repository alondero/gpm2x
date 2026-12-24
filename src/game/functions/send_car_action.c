/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005329d0.

#include "network_state.h"
#include "result.h"
#include "car.h"
#include "message_type.h"
#include "race_action.h"

extern int send_packet();

void send_car_action(int to_one, int car, int action, int value, int value_2)
{
    int this_type;
    int size;
    struct {
        int car;
        int action;
        int value;
        int value_2;
        int value_3;
        int value_4;
    } action_packet;
    char unused_1[8];

    this_type = MSG_CAR_ACTION;
    size = 0x10;
    action_packet.car = car;
    action_packet.action = action;
    action_packet.value = value;
    action_packet.value_2 = value_2;
    if (to_one != 0) {
        this_type = MSG_KEPT_CAR_ACTION;
    }
    switch (action) {
    case ACTION_SPEED_SAMPLE:
        action_packet.value = cars[car].sample_count;
        action_packet.value_2 = cars[car].best_speed[cars[car].sample_count];
        action_packet.value_3 = cars[car].lap_speed[cars[car].sample_count];
        action_packet.value_4 = cars[car].track_position;
        size = 0x18;
        break;
    case ACTION_ORDERS:
        action_packet.value = cars[car].orders;
        action_packet.value_2 = cars[car].pace;
        action_packet.value_3 = cars[car].fuel_mix;
        action_packet.value_4 = cars[car].tyre_use;
        size = 0x18;
        break;
    case ACTION_LAP_DONE:
        action_packet.value = cars[car].fuel_laps;
        action_packet.value_2 = cars[car].lap;
        action_packet.value_3 = cars[car].tyres[cars[car].tyre_set].condition;
        size = 0x14;
        break;
    case ACTION_PIT_LAPS:
        action_packet.value = cars[car].pit_lap[0];
        action_packet.value_2 = cars[car].pit_lap[1];
        action_packet.value_3 = cars[car].pit_lap[2];
        action_packet.value_4 = cars[car].pit_lap[3];
        size = 0x18;
        break;
    case ACTION_LAST_LAP:
        action_packet.value = cars[car].position;
        action_packet.value_2 = last_lap_times[car].time[MINUTES];
        action_packet.value_3 = last_lap_times[car].time[SECONDS];
        action_packet.value_4 = last_lap_times[car].time[FRACTION];
        size = 0x18;
        break;
    case ACTION_WATCH_LAP_TIMES:
    case ACTION_STOP_WATCHING:
        action_packet.value_2 = network.player;
        break;
    }
    if (action >= ACTION_TO_OTHERS) {
        send_packet(this_type, 0, TO_OTHERS, 0, (int)&action_packet.car, size);
    }
    if (action >= ACTION_FROM_HOST && network.player == 0) {
        send_packet(this_type, 0, TO_GUESTS, 0, (int)&action_packet.car, size);
    }
    else {
        if (action < ACTION_FROM_HOST) {
            send_packet(this_type, 0, TO_HOST, 0, (int)&action_packet.car, size);
        }
    }
}
