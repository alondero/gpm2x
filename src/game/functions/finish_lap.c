/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004972e0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef rand
#undef sprintf
#undef strcpy
#include "track.h"
#include "coverage.h"
#include "testing.h"
#include "rules.h"
#include "result.h"
#include "lap.h"
#include "network_state.h"
#include "driver.h"
#include "car.h"
#include "text.h"
#include "team.h"
#include "message_type.h"
#include "race_action.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern short track_number;
extern short focus_car;
extern short first_finisher;
extern char car_incident[];
extern int main_window;
extern short track_points;
extern char lap_positions[];
extern short race_view_on;
extern short cars_on_track;
extern int app_instance;
extern short lap_record_broken;
extern int coverage_queue_length;
extern short two_cars_view_on;
extern short player_team;
extern unsigned char session_type;
extern short cars_finished;
extern short DAT_0069cf0e;
extern short leader_lap;
extern char text_buffer[];
extern short race_index;
extern unsigned short race_flags;
unsigned char * driver_name(int driver);
int setup_becomes_known(int team, int seat);
int update_race_panel(unsigned int mask, unsigned int now);
int compound_for_weather();
int work_out_car_score(int car);
int record_split_time(int car, int split);
int wear_car(int car);
int car_in_place(int place);
int refresh_windows(void);
int keep_best_lap(int car, ...);
char car_is_in_pits(int car);
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
unsigned int time_is_faster(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
int redraw_window(int window);
int find_window(int kind);
int finish_test_run(int was_completed);
void fit_new_tyres(int car, int compound, int wear_in);
int report_car_incident(int car, unsigned int other_car, unsigned int incident, int component);
int plan_incident(int car, unsigned char incident);
int add_race_time(int times, int car, int race_hours, int race_minutes, int race_seconds, int race_fraction, int lap);
int car_number(int car);
int add_two_cars_message(unsigned int message, unsigned int car, unsigned int other_car);
int report_incident(unsigned int incident, int car, int other_car);
int show_network_message(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags);
int send_race_text(unsigned char kind, unsigned int target, unsigned int unused_window, char *first, char *second, unsigned char extra);
int send_race_action(unsigned int must_be_kept, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);
int rand();
int sprintf();
int strcpy();

char finish_lap(int car)
{
    int j;
    int this_car;
    char this_text[100];
    int this_other_car;
    char text_d[100];
    struct lap_time *lap;
    char text_4[100];
    struct lap_time *the_lap;
    int k;

    the_lap = &lap_times[car][(unsigned int)cars[car].lap];
    lap = &race_time_at_lap[car][(unsigned int)cars[car].lap];
    if (((cars[car].lap_minutes < 1) &&
        (0 < cars[car].lap)) &&
        (cars[car].lap_seconds < 0x1e)) {
        return 0;
    }
    cars[car].lap++;
    cars[car].laps_since_pit++;
    cars[car].laps_left--;
    if (cars[car].laps_since_pit == 1) {
        setup_becomes_known((int)cars[car].team,
            cars[car].seat);
    }
    wear_car(car);
    work_out_car_score(car);
    keep_best_lap(car, 1);
    if ((session_type == 5) &&
        (teams[cars[car].team].control == 1)) {
        this_other_car = (rand() * 10) / 0x7fff;
        if (this_other_car == 0) {
            if (cars[car].position < 0x10) {
                play_commentary(0x33, 0, 3, (int)drivers[cars[car].driver].id, (int)cars[car].position, 0
                    , 0);
            }
        }
        else if (this_other_car == 1) {
            if (cars[car].position < 0x10) {
                if (((int)cars[car].position) <
                    cars[car].grid_slot) {
                    play_commentary(0x33, 0, 9, (int)drivers[cars[car].driver].id,
                        (int)cars[car].position, 0, 0);
                }
                if (cars[car].grid_slot <
                    ((int)cars[car].position)) {
                    play_commentary(0x33, 0, 10,
                        (int)drivers[cars[car].driver].id,
                        (int)cars[car].position, 0, 0);
                }
            }
        }
        else if (((this_other_car == 2) && (0x19 < cars[car].lap)) &&
            (cars[car].position < 3)) {
            play_commentary(0x33, 0, 0x13,
                teams[cars[car].team].name, 0, 0,
                0);
        }
        else if (this_other_car == 3) {
            this_car = (unsigned int)current_track.laps - (cars[car].lap - 1);
            if ((1 < this_car) && (this_car < 0x14)) {
                play_commentary(0x33, 0, 0x16,
                    (int)drivers[cars[car].driver].id, 0, 0,
                    this_car);
            }
        }
        else if (this_other_car == 4) {
            if ((0x28 < cars[car].lap) &&
                (1 < cars[car].position)) {
                play_commentary(0x33, 0, 0x29,
                    (int)drivers[cars[car].driver].id, 0, 0, 0);
            }
        }
        else if ((((this_other_car == 5) && (9 < cars[car].lap)) &&
            (cars[car].lap < 0xf)) &&
            (cars[car].position < 6)) {
            play_commentary(0x3e, 0, 4, (int)drivers[cars[car].driver].id,
                0, 0, 0);
        }
    }
    else if ((session_type == 5) && ((rand() * 100) / 0x7fff == 0)) {
        if ((rand() * 3) / 0x7fff == 0) {
            play_commentary(0x33, 0, 0x28,
                (int)drivers[cars[car].driver].id,
                teams[cars[car].team].name, 0, 0)
                ;
        }
        else {
            play_commentary(0x33, 0, 0x1e,
                (int)drivers[cars[car].driver].id,
                (int)cars[car].position, 0, 0);
        }
    }
    if ((short)leader_lap < (short)(unsigned short)cars[car].lap) {
        leader_lap = (unsigned short)cars[car].lap;
        if (((network.mode != 0) && (network.player == 0)) && (session_type == 5)) {
            send_race_action(1, 0, ACTION_LEADER_LAP, leader_lap, 0);
            update_race_panel(1, 1);
        }
        if (session_type == 5) {
            this_other_car = car_in_place(cars[car].position + 1);
            this_car = car_in_place(cars[car].position + 2);
            if (((car_is_in_pits(car) == 0) && (car_is_in_pits(this_car) == 0)) &&
                (car_is_in_pits(this_other_car) == 0)) {
                if (cars[car].lap < 1) {
                    play_commentary(0x41, 0, 1, (int)drivers[cars[car].driver].id, 0, 0, 0);
                }
                else {
                    if (((rand() * 2) / 0x7fff == 0) &&
                        (2 < cars[car].lap)) {
                        if ((rand() * 2) / 0x7fff == 0) {
                            play_commentary(0x33, 0, 0xb,
                                (int)drivers[cars[car].driver].id,
                                (int)drivers[cars[this_other_car].driver].id,
                                (int)drivers[cars[this_car].driver].id,
                                cars[car].lap - 1);
                        }
                        else {
                            if ((rand() * 2) / 0x7fff == 0) {
                                play_commentary(0x33, 0, 0x20,
                                    teams[cars[car].team].name,
                                    (int)track_number, 0,
                                    cars[car].lap - 1);
                            }
                            else if (cars[car].lap < 0x28) {
                                play_commentary(0x33, 0, 0x25, 0, 0, 0,
                                    (int)cars[car].lap_target -
                                    (unsigned int)cars[car].lap);
                            }
                        }
                    }
                    else {
                        if (((rand() * 2) / 0x7fff == 0) &&
                            (2 < cars[car].laps_since_pit)) {
                            play_commentary(0x33, 0, 5, teams[cars[car].team].name,
                                teams[cars[this_other_car].team].name,
                                teams[cars[this_car].team].name,
                                cars[car].lap - 1);
                        }
                        else if (1 < cars[car].lap) {
                            play_commentary(0x33, 0, 0x10,
                                (int)drivers[cars[car].driver].id,
                                (int)current_track.country, cars[car].lap - 1,
                                0);
                        }
                    }
                }
            }
        }
        if ((leader_lap == 3) && (session_type == 5)) {
            for (this_car = 0; this_car < 0x27; this_car = this_car + 1) {
                if (cars[this_car].status >= STATUS_NOT_RUNNING) {
                    continue;
                }
                if (cars[this_car].state == CAR_FINISHED) {
                    continue;
                }
                if (cars[this_car].state == CAR_OUT) {
                    continue;
                }
                if (cars[this_car].state == CAR_IN_GARAGE) {
                    continue;
                }
                if (cars[this_car].state == CAR_IN_PIT) {
                    continue;
                }
                if (cars[this_car].state == CAR_ON_GRID) {
                    continue;
                }
                if (cars[this_car].state == CAR_NOT_IN_SESSION) {
                    continue;
                }
                this_other_car = drivers[cars[this_car].driver].experience * 0x14 +
                    0xb;
                if ((rand() * this_other_car) / 0x7fff == 0) {
                    cars[this_car].pit_request = 3;
                    report_incident(9, this_car, 0xffffffff);
                    sprintf(this_text, load_text(0x2309),
                        driver_name((int)cars[this_car].driver));
                    if (network.mode != 0) {
                        send_race_text(1, TO_EVERYONE, main_window, this_text, load_text(0x2308), 0);
                    }
                    else {
                        if (race_view_on != 0) {
                            show_network_message(main_window, this_text, load_text(0x2308), 0);
                        }
                    }
                    play_commentary(0x3f, 0, 1, (int)drivers[cars[this_car].driver].id, 0, 0, 0);
                }
            }
        }
    }
    last_lap_times[car].driver =
        cars[car].driver;
    last_lap_times[car].team =
        cars[car].team;
    last_lap_times[car].laps =
        (unsigned short)cars[car].lap;
    last_lap_times[car].time[HOURS] =
        cars[car].lap_hours;
    last_lap_times[car].time[MINUTES] =
        cars[car].lap_minutes;
    last_lap_times[car].time[SECONDS] =
        cars[car].lap_seconds;
    last_lap_times[car].time[FRACTION] =
        cars[car].lap_fraction;
    race_times[car].driver =
        cars[car].driver;
    race_times[car].team =
        cars[car].team;
    race_times[car].laps =
        (unsigned short)cars[car].lap;
    if (((network.mode != 0) && (network.player == 0)) &&
        (teams[cars[car].team].control == 1)) {
        send_race_action(0, car, ACTION_LAST_LAP, 0, 0);
    }
    if (1 < cars[car].lap) {
        race_times[car].time[FRACTION] =
            race_times[car].time[FRACTION] +
            cars[car].lap_fraction;
        while (race_times[car].time[FRACTION] >= 1000) {
            race_times[car].time[FRACTION] -= 1000;
            race_times[car].time[SECONDS]++;
        }
        race_times[car].time[SECONDS] =
            race_times[car].time[SECONDS] +
            cars[car].lap_seconds;
        while (race_times[car].time[SECONDS] >= 0x3c) {
            race_times[car].time[SECONDS] -= 0x3c;
            race_times[car].time[MINUTES]++;
        }
        race_times[car].time[MINUTES] =
            race_times[car].time[MINUTES] +
            cars[car].lap_minutes;
        while (race_times[car].time[MINUTES] >= 0x3c) {
            race_times[car].time[MINUTES] -= 0x3c;
            race_times[car].time[HOURS]++;
        }
        cars[car].race_hours =
            race_times[car].time[HOURS];
        cars[car].race_minutes =
            race_times[car].time[MINUTES];
        cars[car].race_seconds =
            race_times[car].time[SECONDS];
        cars[car].race_fraction =
            race_times[car].time[FRACTION];
        lap_positions[car * 0x5a + (unsigned int)cars[car].lap - 1] =
            cars[car].position;
    }
    record_split_time(car, 0);
    lap->hours = cars[car].race_hours;
    lap->minutes = cars[car].race_minutes;
    lap->seconds = cars[car].race_seconds;
    lap->fraction = cars[car].race_fraction;
    the_lap->minutes = cars[car].lap_minutes;
    the_lap->seconds = cars[car].lap_seconds;
    the_lap->fraction = cars[car].lap_fraction;
    if ((cars[car].laps_since_pit <= 0) ||
        (cars[car].lap <= 1)) {
        the_lap->is_clean = 0;
        goto lap_valid_done;
    }
    the_lap->is_clean = 1;
lap_valid_done:
    if (((teams[cars[car].team].control == 1) &&
        (3 < cars[car].lap)) &&
        (0x2f < cars[car].pit_wish)) {
        report_car_incident(car, car_number(car), 0x70, 0);
    }
    if ((((session_type == 5) && (cars[car].laps_since_pit >= 1)) ||
        ((session_type != 5 && (cars[car].laps_since_pit >= 1)))) &&
        (cars[car].state != CAR_IN_PIT_LANE)) {
        if ((race_view_on == 0) && (two_cars_view_on == 0)) {
            cars[car].state = CAR_IN_GARAGE;
            if ((race_flags & 8) != 0) {
                for (j = 0; j < (int)(unsigned int)teams[player_team].test_laps;
                    j = j + 1) {
                    cars[car].tyres[(unsigned int)cars[car].tyre_set].condition = 100;
                    cars[car].fuel_laps = 10;
                    cars[car].stability = 100;
                    wear_car(car);
                }
            }
            else {
                wear_car(car);
                wear_car(car);
            }
            fit_new_tyres(car, compound_for_weather(), 0);
        }
        if ((time_is_faster(0, (int)cars[car].lap_minutes,
            (int)cars[car].lap_seconds,
            (int)cars[car].lap_fraction, 0,
            (int)cars[car].best_minutes,
            (int)cars[car].best_seconds,
            (int)cars[car].best_fraction) == 1) &&
            (0 < cars[car].lap_minutes)) {
            cars[car].best_minutes =
                cars[car].lap_minutes;
            cars[car].best_seconds =
                cars[car].lap_seconds;
            cars[car].best_fraction =
                cars[car].lap_fraction;
            cars[car].best_lap_number =
                (char)((unsigned int)cars[car].lap - 1);
            if ((race_view_on == 0) && (two_cars_view_on == 0)) {
                cars[car].best_lap_number =
                    (char)((unsigned int)cars[car].best_lap_number +
                    rand() * 2 / 0x7fff);
            }
            if ((race_flags & 8) != 0) {
                for (k = 0; k < 4; k = k + 1) {
                    if ((unsigned int)test_results[k].team ==
                        (int)cars[car].team) {
                        break;
                    }
                }
                if (time_is_faster(0, (int)cars[car].lap_minutes,
                    (int)cars[car].lap_seconds,
                    (int)cars[car].lap_fraction, 0,
                    test_results[k].minutes,
                    test_results[k].seconds,
                    test_results[k].fraction) == 1) {
                    test_results[k].driver = cars[car].driver;
                    test_results[k].minutes =
                        cars[car].lap_minutes;
                    test_results[k].seconds =
                        cars[car].lap_seconds;
                    test_results[k].fraction =
                        cars[car].lap_fraction;
                }
            }
            cars[car].best_lap_is_new = 1;
            cars[car].flags =
                (unsigned short)((int)cars[car].flags | 0x20);
            report_car_incident(car, car, 0x6f, 0);
            if (((rand() * 0x17) / 0x7fff == 0) && (7 < cars[car].lap)
                ) {
                play_commentary(0x33, 0, 0x24,
                    (int)drivers[cars[car].driver].id, 0, 0, 0);
            }
            if (session_type == 2) {
                if (3 < cars[car].lap) {
                    play_commentary(0x49, 0, 3, (int)drivers[cars[car].driver].id, 0, 0, 0);
                }
                else {
                    if ((rand() * 3) / 0x7fff == 0) {
                        play_commentary(0x49, 0, 2, (int)drivers[cars[car].driver].id, 0, 0, 0);
                    }
                }
                add_race_time(&qualifying_times, car, 0,
                    (int)cars[car].lap_minutes,
                    (int)cars[car].lap_seconds,
                    (int)cars[car].lap_fraction, 0);
                redraw_window(find_window(5));
                redraw_window(find_window(6));
            }
        }
        if ((((session_type == 5) && (cars[car].laps_since_pit >= 1)) &&
            (0 < cars[car].lap_minutes)) &&
            (time_is_faster(0, (int)last_lap_times[car].time[MINUTES],
            (int)last_lap_times[car].time[SECONDS],
            (int)last_lap_times[car].time[FRACTION], 0, (int)session_track.lap_record_minutes,
            (int)session_track.lap_record_seconds, (int)session_track.lap_record_fraction) != 0)) {
            if (two_cars_view_on != 0) {
                play_commentary(0x33, 0, 1, (int)drivers[cars[car].driver].id, (int)current_track.country, 0, 0);
            }
            else {
                play_commentary(0x33, 1, 1, (int)drivers[cars[car].driver].id, (int)current_track.country, 0, 0);
            }
            report_incident(8, car, 0xffffffff);
            if (session_track.lap_record_minutes == 9999) {
                sprintf(text_4, load_text(0x3b98), driver_name((int)cars[car].driver),
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            else {
                sprintf(text_4, load_text(0x23ac), driver_name((int)cars[car].driver),
                    (int)session_track.lap_record_minutes, (int)session_track.lap_record_seconds, (int)session_track.lap_record_fraction,
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            if (network.mode != 0) {
                send_race_text(1, TO_EVERYONE, main_window, text_4, load_text(0x23ad), 0);
            }
            else {
                if (race_view_on != 0) {
                    show_network_message(main_window, text_4, load_text(0x23ad), 0);
                }
            }
            current_track.lap_record_minutes = cars[car].best_minutes;
            current_track.lap_record_seconds = cars[car].best_seconds;
            current_track.lap_record_fraction = cars[car].best_fraction;
            strcpy(current_track.lap_record_driver, (char *)driver_name((int)cars[car].driver));
            session_track.lap_record_minutes = cars[car].best_minutes;
            session_track.lap_record_seconds = cars[car].best_seconds;
            session_track.lap_record_fraction = cars[car].best_fraction;
            strcpy(session_track.lap_record_driver, (char *)driver_name((int)cars[car].driver));
            tracks[rules.season_tracks[race_index]].lap_record_minutes =
                cars[car].best_minutes;
            tracks[rules.season_tracks[race_index]].lap_record_seconds =
                cars[car].best_seconds;
            tracks[rules.season_tracks[race_index]].lap_record_fraction =
                cars[car].best_fraction;
            strcpy(tracks[rules.season_tracks[race_index]].lap_record_driver, (char *)driver_name((int)cars[car].driver));
        }
        else if (((session_type == 2) &&
            (((cars[car].laps_since_pit >= 1 && (race_view_on != 0)) ||
            ((cars[car].laps_since_pit >= 1 && (race_view_on == 0))))))
            && (time_is_faster(0, (int)cars[car].best_minutes,
            (int)cars[car].best_seconds,
            (int)cars[car].best_fraction, 0,
            (int)session_track.qualifying_record_minutes, (int)session_track.qualifying_record_seconds, (int)session_track.qualifying_record_fraction) != 0)) {
            report_incident(0x11, car, 0xffffffff);
            if (session_track.qualifying_record_minutes == 9999) {
                sprintf(text_d, load_text(0x3b97), driver_name((int)cars[car].driver),
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            else {
                sprintf(text_d, load_text(0x3b03), driver_name((int)cars[car].driver),
                    (int)session_track.qualifying_record_minutes, (int)session_track.qualifying_record_seconds, (int)session_track.qualifying_record_fraction,
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            lap_record_broken = 1;
            if (network.mode != 0) {
                send_race_text(1, TO_EVERYONE, main_window, text_d, load_text(0x23ad), 0);
            }
            else {
                if (race_view_on != 0) {
                    play_commentary(0x49, 0, 0xb,
                        (int)drivers[cars[car].driver].id, 0, 0, 0
                        );
                    show_network_message(main_window, text_d, load_text(0x23ad), 0);
                }
            }
            current_track.qualifying_record_minutes = cars[car].best_minutes;
            current_track.qualifying_record_seconds = cars[car].best_seconds;
            current_track.qualifying_record_fraction = cars[car].best_fraction;
            strcpy(current_track.qualifying_record_driver, (char *)driver_name((int)cars[car].driver));
            session_track.qualifying_record_minutes = cars[car].best_minutes;
            session_track.qualifying_record_seconds = cars[car].best_seconds;
            session_track.qualifying_record_fraction = cars[car].best_fraction;
            strcpy(session_track.qualifying_record_driver, (char *)driver_name((int)cars[car].driver));
            tracks[rules.season_tracks[race_index]].qualifying_record_minutes =
                cars[car].best_minutes;
            tracks[rules.season_tracks[race_index]].qualifying_record_seconds =
                cars[car].best_seconds;
            tracks[rules.season_tracks[race_index]].qualifying_record_fraction =
                cars[car].best_fraction;
            strcpy(tracks[rules.season_tracks[race_index]].qualifying_record_driver, (char *)driver_name((int)cars[car].driver));
        }
    }
    if ((session_type != 5) ||
        (cars[car].lap != 1) || 0) {
        cars[car].lap_fraction = 0;
        cars[car].lap_seconds = 0;
        cars[car].lap_minutes = 0;
        cars[car].lap_hours = 0;
    }
    if ((((race_flags & 7) != 3) && (focus_car == car)) &&
        (((race_flags & 7) == 1 || ((race_flags & 7) == 2)))) {
        refresh_windows();
    }
    if (((session_type == 2) &&
        (cars[car].lap_target <=
        (short)(unsigned short)cars[car].lap)) ||
        ((session_type != 2 &&
        (cars[car].lap_target <
        (short)(unsigned short)cars[car].lap)))) {
        if (session_type != 2) {
            cars[car].lap--;
        }
        if ((session_type != 5) && (session_type != 4)) {
            cars[focus_car].pit_request = 2;
        }
        else {
            if (session_type == 5) {
                cars[car].state = CAR_FINISHED;
                cars_finished++;
                add_race_time(&race_finishers, car, (int)cars[car].race_hours
                    , (int)cars[car].race_minutes,
                    (int)cars[car].race_seconds,
                    (int)cars[car].race_fraction,
                    cars[car].lap);
                if ((first_finisher == -1) || 0) {
                    first_finisher = (short)car;
                    tv_events[coverage_queue_length].kind = 9;
                    tv_events[coverage_queue_length].car = car;
                    tv_events[coverage_queue_length].other_car = 0xffffffff;
                    coverage_queue_length = coverage_queue_length + 1;
                    add_two_cars_message(6, car, 0);
                    for (this_car = 0; this_car < 0x27; this_car = this_car + 1) {
                        if (cars[this_car].status >= STATUS_NOT_RUNNING) {
                            continue;
                        }
                        if (cars[this_car].state == CAR_FINISHED) {
                            continue;
                        }
                        if (cars[this_car].state == CAR_OUT) {
                            continue;
                        }
                        if (cars[this_car].state == CAR_IN_GARAGE) {
                            continue;
                        }
                        if (cars[this_car].state == CAR_ON_GRID) {
                            continue;
                        }
                        if (cars[this_car].state == CAR_NOT_IN_SESSION) {
                            continue;
                        }
                        cars[this_car].previous_state =
                            cars[this_car].state;
                        cars[this_car].state = CAR_FINISHED;
                        car_incident[this_car] = 0;
                    }
                }
            }
        }
        if (focus_car == car) {
            update_race_panel(4, 1);
        }
        return 1;
    }
    if (focus_car == car) {
        update_race_panel(4, 1);
    }
    if (((((int)session_track.laps >> 1) + 0xf <
        (int)(unsigned int)cars[car].lap) &&
        ((teams[cars[car].team].test_benefits & 0x10) == 0)
        ) && ((int)(unsigned int)cars[car].pit_wish <
        4 - drivers[cars[car].driver].stamina)
        ) {
        cars[car].pit_wish =
            4 - drivers[cars[car].driver].stamina;
    }
    if ((((rand() * 100) / 0x7fff <
        ((int)(unsigned int)cars[car].pit_wish)) &&
        (cars[car].pit_wish < 100)) &&
        ((int)drivers[cars[car].driver].reliability <=
        (rand() * 6) / 0x7fff)) {
        cars[car].pit_wish = 100;
        cars[car].incident_point =
            (rand() * (track_points - 4)) / 0x7fff + 2;
    }
    if (((session_type == 5) && (3 < cars[car].lap)) &&
        ((((cars[car].pit_wish < 100 &&
        ((7 < cars[car].position && (0xe < cars_on_track)))) &&
        (5 < teams[cars[car].team].last_position))
        && ((rand() * 0x3d) / 0x7fff == 0)))) {
        plan_incident(car, (rand() * 5) / 0x7fff + 5);
    }
    refresh_windows();
    if (((network.mode != 0) && (network.player == 0)) &&
        (teams[cars[car].team].control == 1)) {
        send_race_action(1, car, ACTION_LAP_DONE, 0, 0);
    }
    if ((((cars[car].state == CAR_IN_PIT_LANE) ||
        (cars[car].state == CAR_IN_PIT)) ||
        (cars[car].state == CAR_IN_PITS_UNUSED)) &&
        ((cars[car].tyres[(unsigned int)cars[car].tyre_set].condition == 0 ||
        (cars[car].fuel_laps == 0)))) {
        cars[car].pit_wish = 0;
    }
    if (((race_flags & 8) != 0) &&
        (1 <= cars[car].laps_since_pit)) {
        finish_test_run(1);
        return 1;
    }
    return 0;
}
