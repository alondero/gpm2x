/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00486220.

#include "network_state.h"
#include "testing.h"
#include "transport.h"
#include "result.h"
#include "staff.h"
#include "car.h"
#include "team.h"

extern short race_team;
extern short leader_lap;
extern char lap_positions[];
extern short running_seat;
extern char car_incident[];
extern short running_team;
extern char pit_is_busy[];
extern char teams_to_run[];
extern short first_running_team;
extern short teams_to_run_count;
extern short laps_to_run;
extern short teams_run;
extern unsigned char car_setup_kept;
extern short car_count;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short player_team;
extern int held_up_car;
extern int held_up_ticks;
extern int find_mechanic();
extern int clear_session();
extern int take_grid_positions();
extern int fit_weather_tyres();
extern int clear_split_times();
extern int put_car_in_garage();
extern int mechanics_capacity();
extern int clear_driver_messages();

void prepare_session(void)
{
    int this_car;
    int ability;
    int position_2;
    int this_position;
    int count;
    int unread_2[14];
    int k;
    int the_count;
    int the_mechanic;

    this_position = 0;
    clear_session();
    clear_split_times();
    for (this_car = 0; this_car < 0xd; this_car++) {
        unread_2[this_car] = teams[this_car].position;
    }
    if ((race_flags & 8) != 0) {
        for (this_car = 0; this_car < 3; this_car++) {
            teams_to_run[this_car] = test_results[this_car + 1].team;
        }
        running_team = *(unsigned char *)teams_to_run;
        first_running_team = running_team;
    }
    else {
        count = 0;
        for (this_car = 0; this_car < 0xd; this_car++) {
            if (teams[this_car].control == 0) {
                teams_to_run[count] = (char)this_car;
                count++;
            }
        }
    }
    running_team = *(unsigned char *)teams_to_run;
    first_running_team = running_team;
    running_seat = 0;
    teams_run = 0;
    if ((race_flags & 8) != 0) {
        race_team = player_team;
        teams_to_run_count = 3;
    }
    else {
        if (network.mode != 0) {
            race_team = network.player;
        }
        else {
            race_team = 0;
        }
        player_team = race_team;
        teams_to_run_count = count;
    }
    for (this_car = 0; this_car < 0x10; this_car++) {
        pit_is_busy[this_car] = 0;
    }
    if ((session_type != 5 && session_type != 4) || (race_flags & 8) != 0) {
        for (this_car = 0; this_car < 0x27; this_car++) {
            if (cars[this_car].status < STATUS_NOT_RUNNING) {
                cars[this_car].position = this_position;
                this_position++;
            }
            cars[this_car].pit_wish = 0;
            cars[this_car].incident_point = 0;
            cars[this_car].unread_076 = 0;
            cars[this_car].pit_request = 0;
            cars[this_car].sample_count = 0;
            cars[this_car].best_lap_is_new = 0;
            put_car_in_garage(this_car);
            cars[this_car].state = CAR_IN_GARAGE;
            cars[this_car].flags = cars[this_car].flags & -0x20;
            cars[this_car].lap_limit = 0xc;
            cars[this_car].laps_left = 0xc;
            cars[this_car].lap_target = 0xc;
            if (session_type == 1) {
                cars[this_car].lap_target = 0x3c;
                cars[this_car].laps_left = 0x3c;
                cars[this_car].lap_limit = 0x3c;
            }
            cars[this_car].unread_02a = 0;
            cars[this_car].lap = 0;
            cars[this_car].laps_since_pit = 0;
            cars[this_car].speed_step = 0;
            cars[this_car].lane_marker = 0x73;
            cars[this_car].braking = 1;
            cars[this_car].speed_class = 4;
            cars[this_car].stop_counter = 0;
            cars[this_car].pit_request = 0;
            cars[this_car].pit_lap[0] = 5;
            cars[this_car].pit_lap[1] = 0xff;
            cars[this_car].pit_lap[2] = 0xff;
            cars[this_car].pit_lap[3] = 0xff;
            if (teams[cars[this_car].team].control == 0) {
                cars[this_car].lap_target = 5;
                cars[this_car].fuel_laps = 7;
                fit_weather_tyres(this_car);
            }
        }
    }
    else {
        position_2 = 0x27;
        the_count = 0;
        for (this_car = 0; this_car < 0x27; this_car++) {
            if (cars[this_car].status < STATUS_NOT_RUNNING && cars[this_car].grid_slot < 0x1a) {
                the_count++;
                cars[this_car].position = cars[this_car].grid_slot;
                cars[this_car].unread_02a = 0;
                cars[this_car].flags = cars[this_car].flags & 0x220;
                cars[this_car].lap = 0;
                cars[this_car].laps_since_pit = 0;
                cars[this_car].speed_step = 0;
                cars[this_car].lane_marker = 0x73;
                cars[this_car].braking = 1;
                cars[this_car].speed_class = 4;
                cars[this_car].state = CAR_STARTING;
                cars[this_car].previous_state = 0;
                cars[this_car].stop_counter = 0;
                cars[this_car].pit_request = 0;
                cars[this_car].best_minutes = 0x270f;
                cars[this_car].best_seconds = 0x270f;
                cars[this_car].best_fraction = 0x270f;
            }
            else {
                cars[this_car].state = CAR_NOT_IN_SESSION;
                cars[this_car].position = position_2;
            }
        }
    }
    if (car_setup_kept == 0) {
        for (this_car = 0; this_car < 0x27; this_car++) {
            cars[this_car].pace = 0x17;
            cars[this_car].fuel_mix = 0x17;
            cars[this_car].tyre_use = 0x17;
            cars[this_car].orders = 0;
        }
    }
    clear_driver_messages();
    car_count = 0x27;
    if ((race_flags & 8) != 0) {
        cars[2].seat = 2;
        car_count = 0xc;
        for (this_car = 0xd; this_car < 0x27; this_car++) {
            cars[this_car].team = 0xffff;
            cars[this_car].driver = 0xffff;
        }
        laps_to_run = 0x5a;
        for (this_car = 0; this_car < 0x27; this_car++) {
            cars[this_car].lap_limit = *(char *)&laps_to_run;
            cars[this_car].laps_left = laps_to_run;
            cars[this_car].lap_target = laps_to_run;
            cars[this_car].fuel_laps = 0x14;
        }
    }
    for (this_car = 0; this_car < 0xd; this_car++) {
        if (team_transport[this_car].available[2] > 0 && (race_flags & 8) == 0) {
            the_mechanic = find_mechanic(this_car);
            if (the_mechanic < 0 || the_mechanic >= 0x20) {
                the_mechanic = 0;
            }
            ability = mechanics[the_mechanic].ability * 0x32;
            for (k = 1; k < 6; k++) {
                ability += team_transport[this_car].staff[2][k] * (k + 1) * 0x14;
            }
            teams[this_car].mechanics.available = ability >> 2;
        }
        else {
            teams[this_car].mechanics.available = mechanics_capacity(find_mechanic(this_car)) >> 2;
        }
    }
    leader_lap = 0;
    if (session_type == 2) {
        for (this_car = 0; this_car < 0x27; this_car++) {
            for (k = 0; k < 0x5a; k++) {
                lap_positions[k + this_car * 0x5a] = 0x63;
            }
            car_incident[this_car] = 0;
            race_times[this_car].driver = cars[this_car].driver;
            race_times[this_car].team = cars[this_car].team;
            race_times[this_car].laps = 0;
            race_times[this_car].time[HOURS] = 0;
            race_times[this_car].time[MINUTES] = 0;
            race_times[this_car].time[SECONDS] = 0;
            race_times[this_car].time[FRACTION] = 0;
            last_lap_times[this_car].driver = 0;
            last_lap_times[this_car].team = 0;
            last_lap_times[this_car].laps = 0;
            last_lap_times[this_car].time[HOURS] = 0;
            last_lap_times[this_car].time[MINUTES] = 0;
            last_lap_times[this_car].time[SECONDS] = 0;
            last_lap_times[this_car].time[FRACTION] = 0;
            cars[this_car].hidden = 0;
            cars[this_car].stop_time = 0;
            cars[this_car].unread_5a6 = 0;
        }
    }
    take_grid_positions();
    held_up_car = 0x63;
    held_up_ticks = 0;
}
