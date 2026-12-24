/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0048a090.

#include "speed.h"
#include "result.h"
#include "track.h"
#include "car.h"

extern short grid_slots[];
extern unsigned char session_type;
int put_car_in_pit(int car, int team);
int memset();

void put_car_in_garage(unsigned char car)
{
    int n;
    int stop;
    int driver;
    int team;
    unsigned int seat_index;
    int unread_k;
    int unread_j;
    int slot;

    unread_j = 0;
    unread_k = 0;
    team = (int)cars[(unsigned int)car].team;
    driver = (int)cars[(unsigned int)car].driver;
    seat_index = (unsigned int)cars[(unsigned int)car].seat;
    slot = 0x82;
    cars[(unsigned int)car].track_position = grid_slots[slot];
    slot = slot + 1;
    cars[(unsigned int)car].x = grid_slots[slot];
    slot = slot + 1;
    cars[(unsigned int)car].y = grid_slots[slot];
    slot = slot + 1;
    cars[(unsigned int)car].heading = grid_slots[slot];
    slot = slot + 1;
    cars[(unsigned int)car].lane_target = grid_slots[slot];
    slot = slot + 1;
    cars[(unsigned int)car].lane_offset =
        cars[(unsigned int)car].lane_target;
    cars[(unsigned int)car].state = CAR_IN_PIT;
    cars[(unsigned int)car].laps_since_pit = 0;
    for (stop = 0; stop < 4; stop = stop + 1) {
        if (session_track.pit_lap[stop] == 0) {
            cars[(unsigned int)car].pit_lap[stop] = 0xff;
        }
        else {
            cars[(unsigned int)car].pit_lap[stop] =
                session_track.pit_lap[stop];
        }
    }
    put_car_in_pit(car, 0);
    cars[(unsigned int)car].lap_fraction = 0;
    cars[(unsigned int)car].lap_seconds =
        cars[(unsigned int)car].lap_fraction;
    cars[(unsigned int)car].lap_minutes =
        cars[(unsigned int)car].lap_seconds;
    cars[(unsigned int)car].lap_hours =
        cars[(unsigned int)car].lap_minutes;
    cars[(unsigned int)car].race_fraction = 0;
    cars[(unsigned int)car].race_seconds =
        cars[(unsigned int)car].race_fraction;
    cars[(unsigned int)car].race_minutes =
        cars[(unsigned int)car].race_seconds;
    cars[(unsigned int)car].race_hours =
        cars[(unsigned int)car].race_minutes;
    race_times[(unsigned int)car].time[HOURS] = 0;
    race_times[(unsigned int)car].time[MINUTES] = 0;
    race_times[(unsigned int)car].time[SECONDS] = 0;
    race_times[(unsigned int)car].time[FRACTION] = 0;
    if ((session_type == 2) && (cars[(unsigned int)car].qualifying_minutes != 9999)
        ) {
        cars[(unsigned int)car].best_minutes =
            cars[(unsigned int)car].qualifying_minutes;
        cars[(unsigned int)car].best_seconds =
            cars[(unsigned int)car].qualifying_seconds;
        cars[(unsigned int)car].best_fraction =
            cars[(unsigned int)car].qualifying_fraction;
    }
    else {
        cars[(unsigned int)car].best_fraction = 9999;
        cars[(unsigned int)car].best_seconds =
            cars[(unsigned int)car].best_fraction;
        cars[(unsigned int)car].best_minutes =
            cars[(unsigned int)car].best_seconds;
        cars[(unsigned int)car].best_hours =
            cars[(unsigned int)car].best_minutes;
    }
    for (n = 0; n < 6; n = n + 1) {
        cars[(unsigned int)car].corner_speed[n] =
            corner_speeds[team][seat_index].speed[n];
        cars[(unsigned int)car].corner_speed_copy[n] =
            cars[(unsigned int)car].corner_speed[n];
        cars[(unsigned int)car].straight_speed[n] =
            straight_speeds[team][seat_index].speed[n];
        cars[(unsigned int)car].straight_speed_copy[n] =
            cars[(unsigned int)car].straight_speed[n];
    }
    cars[(unsigned int)car].position = (unsigned short)car;
    cars[(unsigned int)car].unread_010 = (unsigned short)car;
    cars[(unsigned int)car].unread_012 = 0xffff;
    cars[(unsigned int)car].unread_02c = 0;
    cars[(unsigned int)car].speed_class = 0;
    cars[(unsigned int)car].sample_count = 0;
    cars[(unsigned int)car].lane_marker = 0;
    cars[(unsigned int)car].unread_07c = 0;
    memset((void *)((int)cars[(unsigned int)car].lap_speed), 0, 0xdc);
    memset((void *)((int)cars[(unsigned int)car].lap_zone), 0, 0xdc);
}
