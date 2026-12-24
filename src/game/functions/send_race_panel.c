/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00531c30.

#include "network_state.h"
#include "lap.h"
#include "car.h"
#include "chassis.h"
#include "result.h"
#include "message_type.h"

extern char lap_positions[];
extern unsigned char player_focus_cars[];
extern char coverage_flags[];
extern char laps_to_run;
extern char car_incident[];
extern int send_packet();
extern int choose_race_drivers();
extern int memcpy();

void send_race_panel(int target, int page, int car_4)
{
    int the_data;
    int lap_4;
    int this_car_team;
    char *buffer_5;
    struct {
        unsigned char target;
        char car;
        char lap;
        char count;
        char bytes[796];
    } packet_2;
    int this_car;
    int this_other_car;
    int target_7;
    int car_seat;

    this_car_team = car_4 / 3;
    car_seat = car_4 % 3;
    for (target_7 = 0; network.players > target_7; target_7++) {
        packet_2.target = (char)target;
        this_car = player_focus_cars[target_7];
        if (target == target_7) {
            this_car = car_4;
        }
        switch (page) {
        case 0:
            packet_2.lap = laps_to_run;
            packet_2.count = 0x27;
            buffer_5 = (char *)packet_2.bytes;
            for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
                *buffer_5 = cars[this_other_car].status;
                buffer_5++;
                *buffer_5 = race_times[this_other_car].laps;
                buffer_5++;
                *buffer_5 = race_times[this_other_car].time[MINUTES];
                buffer_5++;
                *buffer_5 = race_times[this_other_car].time[SECONDS];
                buffer_5++;
                *buffer_5 = race_times[this_other_car].time[FRACTION] >> 8;
                buffer_5++;
                *buffer_5 = race_times[this_other_car].time[FRACTION];
                buffer_5++;
            }
            the_data = (int)&packet_2.target;
            lap_4 = buffer_5 - (int)&packet_2.target;
            break;
        case 1:
            packet_2.lap = laps_to_run;
            packet_2.count = 0x27;
            buffer_5 = (char *)packet_2.bytes;
            for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
                *buffer_5 = cars[this_other_car].status;
                buffer_5++;
                *buffer_5 = cars[this_other_car].state;
                buffer_5++;
                *buffer_5 = cars[this_other_car].lap;
                buffer_5++;
                *buffer_5 = car_incident[this_other_car];
                buffer_5++;
                *buffer_5 = race_times[this_other_car].time[MINUTES];
                buffer_5++;
                *buffer_5 = race_times[this_other_car].time[SECONDS];
                buffer_5++;
                *buffer_5 = race_times[this_other_car].time[FRACTION] >> 8;
                buffer_5++;
                *buffer_5 = race_times[this_other_car].time[FRACTION];
                buffer_5++;
            }
            the_data = (int)&packet_2.target;
            lap_4 = buffer_5 - (int)&packet_2.target;
            break;
        case 2:
            the_data = (int)&packet_2.target;
            lap_4 = 2;
            break;
        case 3:
            the_data = (int)&packet_2.target;
            buffer_5 = (char *)&packet_2.lap;
            for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
                *buffer_5 = cars[this_other_car].status;
                buffer_5++;
                *buffer_5 = cars[this_other_car].best_lap_number;
                buffer_5++;
                *buffer_5 = cars[this_other_car].lap;
                buffer_5++;
                *buffer_5 = cars[this_other_car].best_minutes;
                buffer_5++;
                *buffer_5 = cars[this_other_car].best_seconds;
                buffer_5++;
                *buffer_5 = cars[this_other_car].best_fraction >> 8;
                buffer_5++;
                *buffer_5 = cars[this_other_car].best_fraction;
                buffer_5++;
            }
            lap_4 = buffer_5 - (int)&packet_2.target;
            break;
        case 4:
        case 0xb:
            if (target == target_7) {
                this_car = car_4;
            }
            lap_4 = cars[this_car].lap * 0xc;
            packet_2.lap = cars[this_car].lap;
            memcpy((int)&packet_2.count, (int)(lap_times[this_car]), lap_4);
            the_data = (int)&packet_2.target;
            lap_4 += 3;
            break;
        case 5:
            lap_4 = cars[this_car].lap;
            packet_2.lap = cars[this_car].lap;
            memcpy((int)&packet_2.count, (int)(lap_positions + this_car * 0x5a), lap_4);
            the_data = (int)&packet_2.target;
            lap_4 += 3;
            break;
        case 6:
            the_data = (int)&packet_2.target;
            buffer_5 = (char *)&packet_2.lap;
            *buffer_5 = (char)this_car;
            buffer_5++;
            *buffer_5 = cars[this_car].status;
            buffer_5++;
            *buffer_5 = cars[this_car].fuel_laps;
            buffer_5++;
            *buffer_5 = cars[this_car].lap_target;
            buffer_5++;
            *buffer_5 = cars[this_car].lap;
            buffer_5++;
            *buffer_5 = cars[this_car].race_hours;
            buffer_5++;
            *buffer_5 = cars[this_car].race_minutes;
            buffer_5++;
            *buffer_5 = (unsigned char)cars[this_car].race_fraction >> 8;
            buffer_5++;
            *buffer_5 = cars[this_car].race_fraction;
            buffer_5++;
            *buffer_5 = cars[this_car].pit_lap[0];
            buffer_5++;
            *buffer_5 = cars[this_car].pit_lap[1];
            buffer_5++;
            *buffer_5 = cars[this_car].pit_lap[2];
            buffer_5++;
            *buffer_5 = cars[this_car].pit_lap[3];
            buffer_5++;
            *buffer_5 = car_incident[this_car];
            buffer_5++;
            memcpy(buffer_5, (int)(chassis[cars[this_car].team][cars[this_car].seat].condition), 0x28);
            buffer_5 += 40;
            lap_4 = buffer_5 - (int)&packet_2.target;
            break;
        case 8:
            the_data = (int)&packet_2.target;
            buffer_5 = (char *)&packet_2.lap;
            lap_4 = 0x4e;
            for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
                *buffer_5 = cars[this_other_car].state;
                buffer_5++;
                *buffer_5 = cars[this_other_car].position;
                buffer_5++;
            }
            break;
        case 7:
            the_data = (int)&packet_2.target;
            buffer_5 = (char *)&packet_2.lap;
            lap_4 = 0x75;
            for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
                *buffer_5 = cars[this_other_car].state;
                buffer_5++;
                *buffer_5 = cars[this_other_car].position;
                buffer_5++;
                *buffer_5 = cars[this_other_car].status;
                buffer_5++;
            }
            break;
        case 9:
            the_data = (int)&packet_2.target;
            memcpy((int)&packet_2.lap, (int)&fastest_pit_times, 0x30e);
            lap_4 = 0x310;
            break;
        case 0xa:
            choose_race_drivers();
            the_data = (int)coverage_flags;
            buffer_5 = (char *)&packet_2.lap;
            memcpy(buffer_5, (int)coverage_flags, 0x27);
            lap_4 = 0x29;
            packet_2.target = 0x78;
            break;
        }
        packet_2.car = (char)this_car;
        if (lap_4 < 2) {
            lap_4 = 2;
        }
        if (packet_2.target == 0x78) {
            send_packet(page + MSG_RACE_ORDER, 0, target, 0, the_data, lap_4);
            return;
        }
        else {
            send_packet(page + MSG_RACE_ORDER, 0, target_7, 0, the_data, lap_4);
        }
    }
}
