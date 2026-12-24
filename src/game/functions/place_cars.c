/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00488930.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset
#include "place.h"
#include "network_state.h"
#include "result.h"
#include "course.h"
#include "transport.h"
#include "track.h"
#include "car.h"
#include "chassis.h"

extern unsigned int prefers_two_cars_page;
extern unsigned short view_follows_focus;
extern unsigned short view_car;
extern unsigned short announced_fastest_car;
extern unsigned char car_incident[];
extern unsigned char pit_is_busy[];
extern unsigned char grid_is_set;
extern unsigned short track_step_length;
extern unsigned short start_line_width;
extern short car_count;
extern unsigned char said_past_half_distance[];
extern short grid_from_file;
extern unsigned char picking_car_on_track;
extern short track_points;
extern unsigned char session_type;
extern short track_path[];
extern short track_path_y[];
extern unsigned short cars_on_track;
extern unsigned int time_per_point;
extern unsigned short unread_race_number_2;
extern unsigned short unread_race_number_3;
extern unsigned short lap_record_broken;
extern unsigned short unread_race_number_4;
extern unsigned short unread_race_number_5;
extern unsigned int fastest_lap_hundredths;
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);
int find_driver(unsigned int team, unsigned int seat);
int draw_track_map(int show);
unsigned int car_cannot_start(int car);
int clear_split_times(void);
int load_race_track(void);
int limit_fuel(int car);
struct map_point point_beside_car(int car, int offset);
int reset_tyre_pressure(int car);
int choose_race_drivers(void);
int memset();

void place_cars(int keep_qualifying)
{
    int car;
    struct map_point beside;
    unsigned int total_time_6;
    int the_inner;
    int initial_seed;

    car = 0;
    initial_seed = (int)car_count;
    load_race_track();
    track_step_length = (unsigned short)(((unsigned int)session_track.lap_length * 100) / (unsigned int)(int)track_path[0]);
    total_time_6 = (unsigned int)session_track.fastest_lap_minutes * 60000;
    total_time_6 += (unsigned int)session_track.fastest_lap_seconds * 1000 + 5000;
    total_time_6 += (unsigned int)session_track.fastest_lap_fraction;
    total_time_6 = total_time_6 / (unsigned int)(int)track_path[0];
    time_per_point = total_time_6;
    for (car = 0; (int)car < 0x10; car = car + 1) {
        pit_is_busy[car] = 0;
    }
    fastest_lap_hundredths = (unsigned int)session_track.fastest_lap_minutes * 6000 + (unsigned int)session_track.fastest_lap_seconds * 100 + session_track.fastest_lap_fraction / 10;
    view_follows_focus = 1;
    if ((network.mode != 0) && (network.player != 0)) {
        view_car = network.player * 3;
    }
    else {
        view_car = 0;
    }
    lap_record_broken = 0;
    cars_on_track = 0;
    prefers_two_cars_page = 0;
    picking_car_on_track = 0;
    grid_is_set = 0;
    clear_split_times();
    if (session_type != 5) {
        for (car = 0; (int)car < 0xd; car = car + 1) {
            team_transport[car].cars_sent_out = 0;
        }
    }
    fastest_pit_times.count = 0;
    for (car = 0; car < 0x27; car = car + 1) {
        cars[car].team = (short)((int)car / 3);
        cars[car].seat = (char)((int)car % 3);
        cars[car].driver =
            find_driver((int)cars[car].team,
            cars[car].seat) - 1;
        cars[car].unread_02a = 0;
        cars[car].flags =
            cars[car].flags & 0x220;
        cars[car].lap = 0;
        cars[car].hidden = 0;
        cars[car].speed_step = 0;
        cars[car].lane_marker = 0x73;
        cars[car].braking = 1;
        cars[car].speed_class = 4;
        cars[car].weight =
            chassis[cars[car].team][(unsigned int)cars[car].seat].weight;
        cars[car].incident_point = 0;
        cars[car].pit_wish = 0;
        car_incident[car] = 0;
        cars[car].stop_counter = 0;
        cars[car].pit_request = 0;
        cars[car].fuel_laps = 5;
        cars[car].fuel_to_add = 0;
        limit_fuel(car);
        if (keep_qualifying != 1) {
            cars[car].qualifying_minutes = 9999;
            cars[car].qualifying_seconds = 9999;
            cars[car].qualifying_fraction = 9999;
            cars[car].grid_slot = 0;
        }
        if (grid_from_file == 0) {
            cars[car].track_position = track_points - (car * 10 + 2);
            cars[car].x =
                track_path[cars[car].track_position] - 4;
            cars[car].y =
                track_path_y[cars[car].track_position] - 4;
            cars[car].heading =
                course.points[(int)cars[car].track_position >> 1].heading;
            if ((car & 1) != 0) {
                cars[car].lane_offset = 4;
                cars[car].lane_target = 4;
            }
            else {
                cars[car].lane_offset = 0xfffc;
                cars[car].lane_target = 0xfffc;
            }
            beside = point_beside_car(car, (int)cars[car].lane_target);
            cars[car].x = beside.x;
            cars[car].y = beside.y;
        }
        cars[car].pace = 0x17;
        cars[car].fuel_mix = 0x17;
        cars[car].tyre_use = 0x17;
        if (keep_qualifying != 1) {
            cars[car].best_fraction = 9999;
            cars[car].best_seconds =
                cars[car].best_fraction;
            cars[car].best_minutes =
                cars[car].best_seconds;
        }
        memset((void *)((int)cars[car].best_zone), 0, 0xdc);
        memset((void *)((int)cars[car].best_speed), 0, 0xdc);
        if (keep_qualifying != 1) {
            for (the_inner = 1; the_inner < 8; the_inner = the_inner + 1) {
                cars[car].tyres[the_inner].compound = 0;
            }
            cars[car].tyres[0].compound = 9;
            cars[car].tyres[0].condition = 100;
            cars[car].tyres[0].laps = 0;
            cars[car].tyre_set = 0;
            cars[car].fuel_to_add = 0;
            reset_tyre_pressure(car);
            if ((((team_transport[cars[car].team].flags
                & 1) != 0) ||
                (team_transport[cars[car].team].taken[3] <=
                (short)(unsigned short)cars[car].seat) ||
                (team_transport[cars[car].team].taken[4] <=
                (short)(unsigned short)cars[car].seat) ||
                (car_cannot_start(car) == 0))) {
                cars[car].state = CAR_NOT_IN_SESSION;
                cars[car].status = STATUS_CANNOT_START;
                goto LAB_00488afd;
            }
            cars[car].status = STATUS_ENTERED;
        }
    LAB_00488afd:
        cars[car].reported_minutes = 9999;
        cars[car].reported_seconds = 9999;
        cars[car].reported_fraction = 9999;
        cars[car].provisional_grid_slot = 9999;
        memset((void *)((int)cars[car].told_beaten_by), 0, 0x4e);
    }
    for (car = 0; (int)car < 0x1e; car = car + 1) {
        qualifying_times.rows[car].qualified = 0;
    }
    load_page_picture("racepan.pcx", 0, 0, 0x280, 0x1cc, 0x14);
    start_line_width = track_points / 0xdc / 2;
    choose_race_drivers();
    announced_fastest_car = 0xffff;
    unread_race_number_5 = 0;
    unread_race_number_4 = 0;
    unread_race_number_2 = 0;
    unread_race_number_3 = 0;
    for (car = 0; (int)car < 0x32; car = car + 1) {
        said_past_half_distance[car] = 0;
    }
    draw_track_map(0);
}
