/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0048b350.
//
// (&k)[0] adds no code. The exact code loads k before this_other_car; the order search and other types for pit_lap
// left this one place.

#include "place.h"
#include "network_state.h"
#include "text.h"
#include "course.h"
#include "car.h"
#include "transport.h"
#include "part.h"
#include "result.h"
#include "track.h"
#include "window.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"
#include "message_type.h"
#include "race_action.h"
#include "settings.h"

extern char cars_off_track;
extern short focus_car;
extern short running_seat;
extern char unread_race_flag_1;
extern short grid_slots[];
extern int split_point_2;
extern char text_buffer[];
extern short first_finisher;
extern char car_has_stalled[];
extern char weather_now;
extern char draw_race_page[];
extern char car_was_stepped[];
extern char car_incident[];
extern char tv_queue_block;
extern short running_team;
extern int next_commentary_place;
extern int session_over_ticks;
extern short cars_by_laps[];
extern short ticks_between_cars;
extern short ticks_to_next_car;
extern char teams_to_run[];
extern char places_commentary_step;
extern unsigned char race_speed;
extern short track_step_length;
extern char car_crash_pictures[];
extern char unread_race_flag_3;
extern char said_past_half_distance;
extern char said_near_half_distance;
extern char title_buffer[];
extern char said_quarter_distance;
extern char said_early_laps;
extern char said_formation_first;
extern char said_formation_second;
extern char said_formation_driver;
extern char said_formation_lap;
extern char said_qualifying_opening;
extern char qualifying_places_read;
extern int main_window;
extern short car_order[];
extern short running_cars;
extern unsigned char pit_queue[];
extern unsigned char weather_steps;
extern int held_up_car;
extern short teams_run;
extern short track_points;
extern char target_weather;
extern unsigned char weather_interval;
extern short race_view_on;
extern unsigned char session_type;
extern short unread_race_flag_4;
extern int announced_weather;
extern unsigned char coverage_flags[];
extern short points_for_place[];
extern short track_path[];
extern short track_path_y[];
extern int held_up_ticks;
extern char said_last_lap;
extern short cars_on_track;
extern short race_step_count;
extern int split_point_1;
extern short two_cars_view_on;
extern char race_page_open;
extern unsigned short race_flags;
extern char no_key_action[];
extern short car_ahead;
extern char said_cars_left;
extern unsigned short race_ticks;
extern int app_instance;
extern short car_count;
extern short track_number;
extern short teams_to_run_count;
extern int track_picture;
extern int wanted_music;
extern int points_are_close();
extern int driver_name();
extern int draw_picture();
extern int show_area();
extern int part_name();
extern int refresh_weather_button();
extern int clear_pit_queue();
extern int pit_queue_length();
extern int show_next_pit_stop();
extern int update_race_panel();
extern int prepare_session();
extern int stop_race_clock();
extern int set_grid_from_qualifying();
extern int limit_fuel();
extern int send_car_out();
extern int start_car_on_track();
extern int leave_qualifying_panel();
extern int draw_car_on_track();
extern int car_speed_now();
extern int pit_stop_step();
extern int finish_lap();
extern int record_split_time();
extern int car_is_blocked();
extern int find_car_in_front();
extern int restore_area();
extern int update_positions();
extern int car_in_place();
extern int record_lap_speed();
extern int draw_lap_time_bar();
extern struct map_point point_beside_car();
extern int team_car();
extern int hide_and_fade();
extern int end_qualifying();
extern int show_qualifying_times_page();
extern int mark_qualifiers();
extern int send_running_cars();
extern int send_qualifying_times();
extern int announce_retirements();
extern int announce_qualifying_places();
extern int announce_race_places();
extern int sort_cars_by_laps();
extern int save_or_load();
extern int play_commentary();
extern int driver_can_be_replaced();
extern int pass_on_redraw_window();
extern int redraw_window();
extern int find_window();
extern int redraw_whole_window();
extern int update_course_window();
extern int push_window();
extern int pop_window();
extern int lower_message_box_count();
extern int finish_test_run();
extern int next_session();
extern int end_race_session();
extern int put_car_before_line();
extern int part_can_fail();
extern int report_car_incident();
extern int send_pit_stops();
extern int show_tv_report_panel();
extern int keep_race_event();
extern int cause_collision();
extern int queue_tv_event();
extern int clear_tv_events();
extern int tv_events_waiting();
extern int car_is_on_track();
extern int set_car_speed();
extern int share_waiting_cars();
extern int clear_cars_out();
extern int cars_out_waiting();
extern int add_car_out();
extern int show_qualifying_news();
extern int report_incident();
extern int show_two_cars_message();
extern int send_car_places();
extern int show_network_message();
extern int send_race_action();
extern int send_car_action();
extern int send_wait_for_team();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int memset();
extern int rand();
extern int sprintf();

void race_step(void)
{
    int failed_parts_9[5];
    char stop_was_sent_4[4];
    int this_seat;
    int unread_c;
    int this_unread_e;
    int score_6;
    int this_car;
    int part_n;
    struct car *the_moved_car;
    int m;
    int unread_a_3;
    int this_unread_d;
    int the_running_team;
    int this_other_y;
    int this_roll;
    struct {
        int old_x;
        int old_y;
        int old_is_shown;
        int x;
        int y;
        int is_shown;
    } drawn_l[39];
    int ticks_an_hour_5;
    int this_other_car;
    int this_lane_marker;
    int x_distance_3;
    int roll_8;
    short *y_address;
    int y_distance_2;
    int j;
    int the_x;
    int top_2;
    int speed_3;
    int the_path_y;
    int right_a;
    int roll;
    int lane_offset_6;
    char flag_3;
    int n;
    int steps_left_a;
    struct map_point this_beside;
    int unread_b_2;
    int unused_16[126];
    int this_swap;
    int bottom_2;
    int path_x_3;
    char flag_4;
    char flag;
    int car_5;
    int random_component;
    int position_2;
    char this_text[200];
    int this_cars_in_race;
    int left_a;
    int the_y;
    int car_count_3;
    int other_x_6;
    int track_position_5;
    int k;
    int the_old_track_positions[39];

    this_other_car = 0;
    car_5 = 0;
    car_count_3 = car_count;
    this_unread_e = 0;
    push_window(0);
    clear_cars_out();
    if (session_type == 5) {
        this_cars_in_race = 0x1a;
    }
    else {
        this_cars_in_race = car_count;
    }
    clear_pit_queue();
    clear_tv_events();
    if (race_view_on != 0) {
        steps_left_a = race_speed - 3 >> 1;
    }
    else {
        if (two_cars_view_on != 0) {
            steps_left_a = 0x14;
        }
        else {
            steps_left_a = 0x1e;
        }
    }
    if (network.mode != 0 && session_type == 2 && race_view_on == 0) {
        goto LAB_0048b44c;
    }
LAB_0048b44c:
    ;
    tv_queue_block = 0;
    unread_race_flag_1 = 0xff;
    unread_race_flag_3 = 0xff;
    this_other_car = 0;
    car_5 = this_other_car;
    car_count_3 = car_count;
    update_course_window(focus_car, 1);
    if (race_view_on != 0) {
        this_seat = 0;
        for (this_other_car = 0; car_count > this_other_car; this_other_car++) {
            the_old_track_positions[this_other_car] = cars[this_other_car].track_position;
            drawn_l[this_seat].old_x = cars[this_other_car].x;
            the_x = drawn_l[this_seat].old_x;
            drawn_l[this_seat].old_y = cars[this_other_car].y;
            the_y = drawn_l[this_seat].old_y;
            drawn_l[this_seat].x = the_x + 0xc;
            drawn_l[this_seat].y = the_y + 0xc;
            if (the_x > 0 && the_y > 0 && the_x < 0x278 && the_y < 0x193) {
                restore_area(the_x, the_y, 8, 8);
            }
            this_seat++;
        }
    }
    do {
        race_ticks++;
        if (session_type != 5 && session_type != 4 && ticks_between_cars != 0 && (cars_on_track < 8 || race_view_on == 0)) {
            if (ticks_to_next_car-- <= 0) {
                ticks_to_next_car = ticks_between_cars;
                send_car_out(running_seat, running_team);
                start_car_on_track(running_seat, running_team);
                if (race_view_on == 0) {
                    this_other_car = team_car(running_seat, running_team);
                    if (focus_car != this_other_car) {
                        put_car_before_line(this_other_car, 0x14);
                    }
                }
                if (running_seat == 1) {
                    unread_c = 0;
                    unread_a_3 = 0;
                    unread_b_2 = -1;
                    the_running_team = running_team;
                    position_2 = teams[running_team].position;
                    if (*(unsigned char *)(teams_to_run + teams_run) == running_team) {
                        teams_run++;
                    }
                    running_team = *(unsigned char *)(teams_to_run + teams_run);
                    teams_run++;
                    if (teams_to_run_count < teams_run) {
                        if ((race_flags & 8) == 0 && race_view_on != 0 && session_type == 2) {
                            play_commentary(0x49, 0, 0xc, 0, 0, 0, 0);
                            show_network_message(main_window, load_text(0x2417), load_title(0x2404), 0);
                        }
                        session_over_ticks = 1;
                        ticks_between_cars = 0;
                        if (network.mode != 0 && session_type == 2 && network.player == 0) {
                            send_running_cars();
                        }
                    }
                    else {
                        running_seat = 0;
                        update_race_panel(0x200, 1);
                    }
                }
                else {
                    running_seat = 1;
                }
            }
        }
        running_cars = 0;
        cars_off_track = 0;
        if ((race_flags & 8) == 0 && session_over_ticks != 0 && ++session_over_ticks >= 0x1770) {
            stop_race_clock();
            leave_qualifying_panel();
            race_page_open = 0;
            if (network.mode != 0 && (network.mode == 0x63 || network.mode == 1)) {
            }
            else {
                show_network_message(main_window, load_text(0x2418), load_title(0x2404), 0);
            }
            stop_race_clock();
            hide_and_fade((int)no_key_action, 0);
            lower_message_box_count();
            if (session_type == 2) {
                show_qualifying_times_page(0);
                end_qualifying();
            }
            else {
                next_session();
            }
            return;
        }
        if ((race_flags & 8) != 0 || session_type != 5) {
            for (this_other_car = 0; car_count > this_other_car; this_other_car++) {
                car_order[this_other_car] = (char)this_other_car;
            }
        }
        for (this_other_car = 0; car_count > this_other_car; this_other_car++) {
            if (cars[this_other_car].status >= STATUS_NOT_RUNNING) {
                continue;
            }
            if (cars[this_other_car].state == CAR_FINISHED) {
                continue;
            }
            if (cars[this_other_car].state == CAR_OUT) {
                continue;
            }
            if (cars[this_other_car].state == CAR_IN_GARAGE) {
                continue;
            }
            if (cars[this_other_car].state == CAR_ON_GRID) {
                continue;
            }
            if (cars[this_other_car].state == CAR_NOT_IN_SESSION) {
                continue;
            }
            if (cars[this_other_car].lane_marker == 0x3e8) {
                cars_off_track++;
            }
            running_cars++;
        }
        cars_on_track = running_cars;
        if (running_cars == 0 && (race_flags & 8) != 0) {
            lower_message_box_count();
            finish_test_run(0);
            return;
        }
        if (running_cars == 0 && race_view_on == 0 && session_type == 2 && session_over_ticks > 0x3c) {
            stop_race_clock();
            race_page_open = 0;
            leave_qualifying_panel();
            if (network.mode != 0 && (network.mode == 0x63 || network.mode == 1)) {
            }
            else {
                show_network_message(main_window, load_text(0x2418), load_title(0x2404), 0);
            }
            stop_race_clock();
            lower_message_box_count();
            end_qualifying();
            return;
        }
        if (session_type == 5 && (running_cars == 0 || first_finisher != -1)) {
            stop_race_clock();
            race_flags = race_flags | 0x20;
            lower_message_box_count();
            end_race_session();
            return;
        }
        if (running_cars == 0 && session_type == 4) {
            stop_race_clock();
            lower_message_box_count();
            hide_and_fade((int)next_session, 0);
            if (((unsigned int)settings.stages_to_play >> 4 & 1) != 0) {
                prepare_session();
            }
            return;
        }
        if (session_type == 4) {
            announce_qualifying_places(0xf);
        }
        else {
            if (session_type == 2 && said_qualifying_opening == 0 && wanted_music == 0) {
                play_commentary(0x49, 0, 1, 0, 0, 0, 0);
                said_qualifying_opening = 1;
            }
        }
        if (session_type == 2 && teams_to_run_count >> 1 < teams_run && qualifying_places_read < 5) {
            if (next_commentary_place >= 6 && rand() * 0xc8 / 0x7fff == 0) {
                next_commentary_place = 0;
                qualifying_places_read++;
            }
            else {
                announce_qualifying_places(6);
            }
        }
        if (session_type == 5 && wanted_music == 0 && running_cars > 5 && places_commentary_step < 2) {
            this_other_car = running_cars - 3;
            if (this_other_car > 0xf) {
                this_other_car = 0xf;
            }
            if (places_commentary_step == 0 && rand() * 0xc8 / 0x7fff == 0) {
                next_commentary_place = 0;
                places_commentary_step = 1;
            }
            else {
                if (places_commentary_step == 1) {
                    announce_race_places(this_other_car);
                }
            }
        }
        memset((int)car_was_stepped, 0, 0x27);
        sort_cars_by_laps();
        if (session_type != 5) {
            for (j = 0; this_cars_in_race > j; j++) {
                cars[this_other_car].position = j;
            }
        }
        for (j = 0; this_cars_in_race > j; j++) {
            this_other_car = cars_by_laps[j];
            if (this_other_car >= 0x27 || this_other_car < 0) {
                continue;
            }
            if (car_was_stepped[this_other_car] == 1) {
                continue;
            }
            else {
                car_was_stepped[this_other_car] = 1;
            }
            if (cars[this_other_car].status >= STATUS_NOT_RUNNING) {
                continue;
            }
            if (cars[this_other_car].state == CAR_FINISHED) {
                continue;
            }
            if (cars[this_other_car].state == CAR_OUT) {
                continue;
            }
            if (cars[this_other_car].state == CAR_IN_GARAGE) {
                continue;
            }
            if (cars[this_other_car].state == CAR_ON_GRID) {
                continue;
            }
            if (cars[this_other_car].state == CAR_NOT_IN_SESSION) {
                continue;
            }
            if (this_other_car == 0 && rand() * 0x4e20 / 0x7fff == 0) {
                announce_retirements();
            }
            set_car_speed(this_other_car);
            the_moved_car = &cars[this_other_car];
            y_address = &cars[this_other_car].y;
            flag_3 = 0;
            cars[this_other_car].lap_fraction = cars[this_other_car].lap_fraction / 0x64;
            cars[this_other_car].lap_fraction++;
            if (cars[this_other_car].lap_fraction >= 0xa) {
                cars[this_other_car].lap_fraction = 0;
                if (cars[this_other_car].state == CAR_STALLED && (cars[this_other_car].lap_fraction >= 2 || cars[this_other_car].lap_seconds != 0)) {
                    cars[this_other_car].state = CAR_OUT;
                    cars[this_other_car].status = cars[this_other_car].status + STATUS_DROPPED_OUT;
                    car_incident[this_other_car] = 0xe;
                    report_car_incident(this_other_car, this_other_car, 0x67, 0);
                    if (network.mode != 0) {
                        send_race_action(1, this_other_car, ACTION_CAR_STATE, cars[this_other_car].state, cars[this_other_car].status);
                    }
                    continue;
                }
                cars[this_other_car].lap_seconds++;
                if (cars[this_other_car].lap_seconds >= 0x3c) {
                    cars[this_other_car].lap_seconds = 0;
                    cars[this_other_car].lap_minutes++;
                    if (cars[this_other_car].lap_minutes >= 0x3c) {
                        cars[this_other_car].lap_minutes = 0;
                        cars[this_other_car].lap_hours++;
                    }
                    if (cars[this_other_car].lap_minutes > 0 && cars[this_other_car].lap == 0 && session_type == 5) {
                        cars[this_other_car].lap = 1;
                        race_times[this_other_car].laps = cars[this_other_car].lap;
                        race_times[this_other_car].time[MINUTES] = cars[this_other_car].lap_minutes;
                        race_times[this_other_car].time[SECONDS] = cars[this_other_car].lap_seconds;
                        race_times[this_other_car].time[FRACTION] = cars[this_other_car].lap_fraction;
                        cars[this_other_car].state = CAR_OUT;
                        cars[this_other_car].status = cars[this_other_car].status + STATUS_DROPPED_OUT;
                        car_incident[this_other_car] = 0x47;
                        report_car_incident(this_other_car, this_other_car, 0x67, 0);
                        if (network.mode != 0) {
                            send_race_action(1, this_other_car, ACTION_CAR_STATE, cars[this_other_car].state, cars[this_other_car].status);
                        }
                        continue;
                    }
                    if (cars[this_other_car].lap_minutes > 4) {
                        cars[this_other_car].state = CAR_OUT;
                        cars[this_other_car].status = cars[this_other_car].status + STATUS_DROPPED_OUT;
                        car_incident[this_other_car] = 1;
                        report_car_incident(this_other_car, this_other_car, 0x67, 0);
                        if (network.mode != 0) {
                            send_race_action(1, this_other_car, ACTION_CAR_STATE, cars[this_other_car].state, cars[this_other_car].status);
                        }
                        continue;
                    }
                }
            }
            else {
                if (cars[this_other_car].lap_fraction == 5) {
                    flag_3 = 1;
                }
            }
            this_roll = rand() * 0x5a / 0x7fff;
            cars[this_other_car].lap_fraction = cars[this_other_car].lap_fraction * 0x64 + this_roll;
            cars[this_other_car].race_fraction = cars[this_other_car].race_fraction / 0x64;
            cars[this_other_car].race_fraction++;
            if (cars[this_other_car].race_fraction >= 0xa) {
                cars[this_other_car].race_fraction = 0;
                cars[this_other_car].race_seconds++;
                if (cars[this_other_car].race_seconds >= 0x3c) {
                    cars[this_other_car].race_seconds = 0;
                    cars[this_other_car].race_minutes++;
                    if (cars[this_other_car].race_minutes >= 0x3c) {
                        cars[this_other_car].race_minutes = 0;
                        cars[this_other_car].race_hours++;
                        if (cars[this_other_car].race_hours >= 2) {
                            first_finisher = this_other_car;
                            for (this_car = 0; this_car < 0x27; this_car++) {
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
                                cars[this_car].previous_state = cars[this_car].state;
                                cars[this_car].state = CAR_FINISHED;
                            }
                        }
                    }
                }
            }
            cars[this_other_car].race_fraction = cars[this_other_car].race_fraction * 0x64 + this_roll;
            if (session_type == 4) {
                if (cars[this_other_car].state == CAR_IN_PIT) {
                    continue;
                }
                if (car_has_stalled[this_other_car] == 0 && cars[this_other_car].laps_since_pit == 0 && said_formation_driver == 0 && rand() * 0x93 / 0x7fff == 0 && wanted_music == 0) {
                    play_commentary(0x48, 0, 1, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                    said_formation_driver = 1;
                }
                if (cars[this_other_car].track_position > 0x2bc && cars[this_other_car].laps_since_pit > 0 && rand() * 0xb / 0x7fff == 1) {
                    this_beside = point_beside_car(this_other_car, 4);
                    flag_4 = 1;
                    this_lane_marker = ((unsigned char (*)[640])(this_beside.x + 3))[this_beside.y + 3][track_picture];
                    if (this_lane_marker < 0x60 || this_lane_marker > 0x75) {
                        flag_4 = 0;
                    }
                    this_lane_marker = ((unsigned char (*)[640])(this_beside.x - 3))[this_beside.y - 3][track_picture];
                    if (this_lane_marker < 0x60 || this_lane_marker > 0x75) {
                        flag_4 = 0;
                    }
                    if (flag_4 == 0) {
                        this_beside = point_beside_car(this_other_car, -4);
                    }
                    cars[this_other_car].x = this_beside.x;
                    cars[this_other_car].y = this_beside.y;
                    cars[this_other_car].lane_marker = 0x73;
                    if (said_formation_first == 0 && rand() * 0x2f / 0x7fff == 0 && wanted_music == 0) {
                        play_commentary(0x48, 0, 8, 0, 0, 0, 0);
                        said_formation_first = 1;
                    }
                    else {
                        if (said_formation_second == 0 && rand() * 0x93 / 0x7fff == 0 && wanted_music == 0) {
                            play_commentary(0x48, 0, 0xa, 0, 0, 0, 0);
                            said_formation_second = 1;
                        }
                    }
                }
            }
            if (cars[this_other_car].state == CAR_STALLED) {
                continue;
            }
            if (cars[this_other_car].pit_wish == 0x64 && (unsigned int)cars[this_other_car].track_position >= (unsigned short)cars[this_other_car].incident_point && cars[this_other_car].state != CAR_WRECKED && cars[this_other_car].state != CAR_OFF_TRACK) {
                cars[this_other_car].spin_ticks = 0;
                cars[this_other_car].state = CAR_OFF_TRACK;
                cars[this_other_car].lane_offset = cars[this_other_car].heading;
                report_car_incident(this_other_car, this_other_car, 0x67, 0);
                if (car_incident[this_other_car] == 0) {
                    car_incident[this_other_car] = 0xc;
                }
                if (teams[cars[this_other_car].team].control == 1) {
                    add_car_out(this_other_car, car_incident[this_other_car], 0);
                }
                if (cars[this_other_car].tyres[cars[this_other_car].tyre_set].condition < 1 || car_incident[this_other_car] == 3 || car_incident[this_other_car] == 6) {
                    queue_tv_event(this_other_car, -1, 5);
                }
                else {
                    if (car_incident[this_other_car] == 0x47) {
                        queue_tv_event(this_other_car, -1, 4);
                    }
                    else {
                        queue_tv_event(this_other_car, -1, 2);
                    }
                }
                update_race_panel(0xffff, 1);
            }
            if (cars[this_other_car].state == CAR_IN_PIT_LANE || cars[this_other_car].state == CAR_IN_PIT) {
                pit_stop_step(this_other_car);
                continue;
            }
            if (cars[this_other_car].state == CAR_SPINNING) {
                cars[this_other_car].heading++;
                if (cars[this_other_car].heading >= 0x10) {
                    cars[this_other_car].heading = 0;
                }
                this_swap = cars[this_other_car].heading;
                cars[this_other_car].heading = this_swap;
                cars[this_other_car].spin_ticks++;
                if (cars[this_other_car].spin_ticks > 0xb) {
                    cars[this_other_car].state = CAR_RUNNING;
                    cars[this_other_car].lane_offset = 0;
                    cars[this_other_car].spin_ticks = 0;
                    cars[this_other_car].heading = course.points[cars[this_other_car].track_position >> 1].heading;
                    cars[this_other_car].x = course.points[cars[this_other_car].track_position >> 1].x;
                    cars[this_other_car].y = course.points[cars[this_other_car].track_position >> 1].y;
                    if ((char)find_car_in_front(this_other_car, cars[this_other_car].x, cars[this_other_car].y) == 1) {
                        cars[this_other_car].state = CAR_WRECKED;
                        cars[this_other_car].lane_offset = 0;
                        cars[this_other_car].spin_ticks = 0;
                    }
                }
                continue;
            }
            if (cars[this_other_car].state == CAR_OFF_TRACK) {
                cars[this_other_car].heading++;
                if (cars[this_other_car].heading >= 0x10) {
                    cars[this_other_car].heading = 0;
                }
                this_swap = cars[this_other_car].heading;
                cars[this_other_car].heading = cars[this_other_car].lane_offset;
                this_beside = point_beside_car(this_other_car, 1);
                cars[this_other_car].heading = this_swap;
                cars[this_other_car].spin_ticks++;
                the_moved_car->x = this_beside.x;
                *y_address = this_beside.y;
                if (*y_address < 5 || *y_address > 0x1c2 || the_moved_car->x < 5 || the_moved_car->x > 0x276 || *(unsigned char *)((*y_address + 3) * 0x280 + (int)((unsigned int)the_moved_car->x + 3) + track_picture) < 0x60 || *(unsigned char *)((*y_address - 3) * 0x280 + (int)((unsigned int)the_moved_car->x - 3) + track_picture) > 0x75 || cars[this_other_car].spin_ticks >= 0x14) {
                    cars[this_other_car].state = CAR_WRECKED;
                    cars[this_other_car].lane_offset = 0;
                    cars[this_other_car].spin_ticks = 0;
                }
                continue;
            }
            if (cars[this_other_car].state == CAR_WRECKED) {
                if (cars[this_other_car].lane_offset++ >= 9) {
                    m = the_moved_car->x - 9;
                    n = *y_address - 9;
                    cars[this_other_car].state = CAR_OUT;
                    if (car_incident[this_other_car] == 0) {
                        car_incident[this_other_car] = 0xc;
                        queue_tv_event(this_other_car, -1, 2);
                    }
                    teams[cars[this_other_car].team].test_went_wrong = 1;
                    if (race_view_on != 0) {
                        if (n > 0x179) {
                            n = 0x179;
                        }
                        if (m < 0xa) {
                            m = 0xa;
                        }
                        if (n < 8) {
                            n = 9;
                        }
                        restore_area(m, n, 0x1a, 0x1a);
                        m = m - 6 > m ? m - 6 : m;
                        n = n - 6 > n ? n - 6 : n;
                        show_area(m, n, 0x20, 0x20);
                    }
                    if (0xa - drivers[cars[this_other_car].driver].luck * 2 > rand() * 0x12c / 0x7fff && driver_can_be_replaced(cars[this_other_car].driver) == 1 && session_type == 5) {
                        this_seat = rand() * 7 / 0x7fff + 1;
                        roll = rand() * this_seat / 0x7fff + rand() * this_seat / 0x7fff + 2;
                        if (rand() * 0x64 / 0x7fff == 1 && teams[cars[this_other_car].team].control == 1) {
                            roll = 0x64;
                            this_seat = roll;
                        }
                        drivers[cars[this_other_car].driver].absence_cause = (char)this_seat;
                        drivers[cars[this_other_car].driver].absence_races = (char)roll;
                        keep_race_event(1, cars[this_other_car].driver, this_seat, roll - 1);
                        cars[this_other_car].status = cars[this_other_car].status + STATUS_DROPPED_OUT;
                        cars[this_other_car].state = CAR_OUT;
                        if (session_type != 5) {
                            cars[this_other_car].state = CAR_NOT_IN_SESSION;
                        }
                        sprintf((int)this_text, load_text(0x2305), driver_name(cars[this_other_car].driver));
                        report_car_incident(this_other_car, this_other_car, 0x71, 0);
                        if ((race_flags & 8) == 0 && teams[cars[this_other_car].team].control == 1) {
                            add_car_out(this_other_car, 0x17, 0);
                        }
                    }
                    else {
                        if (rand() * 6 / 0x7fff == 1 && (race_flags & 8) == 0 && session_type != 4) {
                            chassis[cars[this_other_car].team][cars[this_other_car].seat].season_built = 0xffff;
                            if (team_transport[cars[this_other_car].team].taken[4] == 3) {
                                this_seat = -1;
                                for (this_car = 0; this_car < 3; this_car++) {
                                    if (cars[cars[this_other_car].team * 3 + this_car].status > STATUS_NOT_RUNNING && chassis[cars[this_other_car].team][this_car].season_built >= 0 && chassis[cars[this_other_car].team][this_car].season_built < 0xff) {
                                        this_seat = this_car;
                                    }
                                }
                                if (this_seat == -1) {
                                    cars[this_other_car].state = CAR_OUT;
                                    cars[this_other_car].status = cars[this_other_car].status + STATUS_DROPPED_OUT;
                                    if (session_type != 5) {
                                        cars[this_other_car].state = CAR_NOT_IN_SESSION;
                                    }
                                    report_car_incident(this_other_car, this_other_car, 0x67, 0);
                                    if (teams[cars[this_other_car].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                        add_car_out(this_other_car, 0x19, 0);
                                    }
                                }
                                else {
                                    team_transport[cars[this_other_car].team].taken[4]--;
                                    memcpy(&chassis[cars[this_other_car].team][cars[this_other_car].seat], &chassis[cars[this_other_car].team][this_seat], sizeof(struct chassis));
                                    chassis[cars[this_other_car].team][this_seat].season_built = 0xffff;
                                    limit_fuel(this_other_car);
                                    cars[this_other_car].fuel_laps = 0;
                                    sprintf((int)this_text, load_text(0x240c), driver_name(cars[this_other_car].driver));
                                    report_car_incident(this_other_car, this_other_car, 0x67, 0);
                                    if (teams[cars[this_other_car].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                        add_car_out(this_other_car, 0x18, 0);
                                    }
                                }
                                keep_race_event(2, cars[this_other_car].team, 0, 0);
                            }
                            else {
                                sprintf((int)this_text, load_text(0x2306), driver_name(cars[this_other_car].driver));
                                report_car_incident(this_other_car, this_other_car, 0x67, 0);
                                if (teams[cars[this_other_car].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                    add_car_out(this_other_car, 0xa, 0);
                                }
                                cars[this_other_car].state = CAR_OUT;
                                cars[this_other_car].status = cars[this_other_car].status + STATUS_DROPPED_OUT;
                                if (session_type != 5) {
                                    cars[this_other_car].state = CAR_NOT_IN_SESSION;
                                }
                            }
                        }
                        else {
                            if ((race_flags & 8) == 0) {
                                roll_8 = rand() * 3 / 0x7fff + 1;
                                for (this_seat = 0; roll_8 > this_seat; this_seat++) {
                                    do {
                                        random_component = rand() * 0x13 / 0x7fff;
                                    } while (part_can_fail(cars[this_other_car].team, cars[this_other_car].seat, random_component) == 0);
                                    failed_parts_9[this_seat] = random_component;
                                }
                                for (this_seat = 0; roll_8 > this_seat; this_seat++) {
                                    part_name(cars[this_other_car].team, cars[this_other_car].seat, failed_parts_9[this_seat], 0, (int)&part_n);
                                    score_6 = parts[(failed_parts_9[this_seat] << 4) + part_n].score / 4;
                                    if (team_transport[cars[this_other_car].team].taken[5] - score_6 < 0) {
                                        do {
                                            chassis[cars[this_other_car].team][cars[this_other_car].seat].condition[failed_parts_9[this_seat]] = 0;
                                            this_seat++;
                                        } while (roll_8 > this_seat);
                                        cars[this_other_car].state = CAR_OUT;
                                        cars[this_other_car].status = cars[this_other_car].status + STATUS_DROPPED_OUT;
                                        if (session_type != 5) {
                                            cars[this_other_car].state = CAR_NOT_IN_SESSION;
                                        }
                                        report_car_incident(this_other_car, this_other_car, 0x67, 0);
                                        sprintf((int)this_text, load_text(0x2307), driver_name(cars[this_other_car].driver));
                                        if (teams[cars[this_other_car].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                            add_car_out(this_other_car, 0x1a, 0);
                                        }
                                    }
                                    else {
                                        team_transport[cars[this_other_car].team].taken[5] = team_transport[cars[this_other_car].team].taken[5] - score_6;
                                        if (session_type != 5) {
                                            chassis[cars[this_other_car].team][cars[this_other_car].seat].condition[failed_parts_9[this_seat]] = 0x64;
                                        }
                                    }
                                }
                                if (session_type == 5 && cars[this_other_car].status < STATUS_NOT_RUNNING) {
                                    cars[this_other_car].status = cars[this_other_car].status + STATUS_DROPPED_OUT;
                                    if (network.mode != 0) {
                                        send_race_action(1, this_other_car, ACTION_CAR_STATE, cars[this_other_car].state, cars[this_other_car].status);
                                    }
                                }
                            }
                        }
                    }
                }
                continue;
            }
            speed_3 = car_speed_now(this_other_car, 1);
            ticks_an_hour_5 = speed_3 * 0x6e0 / 0x36ee80;
            cars[this_other_car].speed_step = cars[this_other_car].speed_step + speed_3 * 0x6e0 / 0x8ca0;
            if (cars[this_other_car].speed_step < 0) {
                cars[this_other_car].speed_step = 0;
            }
            while (cars[this_other_car].speed_step >= track_step_length) {
                path_x_3 = track_path[cars[this_other_car].track_position] - 4;
                the_path_y = track_path_y[cars[this_other_car].track_position] - 4;
                track_position_5 = cars[this_other_car].track_position;
                cars[this_other_car].speed_step = cars[this_other_car].speed_step - track_step_length;
                this_seat = course.points[cars[this_other_car].track_position >> 1].speed;
                cars[this_other_car].track_position = cars[this_other_car].track_position + 2;
                if (cars[this_other_car].track_position == split_point_1) {
                    record_split_time(this_other_car, 1);
                }
                else {
                    if (cars[this_other_car].track_position == split_point_2) {
                        record_split_time(this_other_car, 2);
                    }
                }
                if (cars[this_other_car].track_position < track_points) {
                    cars[this_other_car].speed_class = course.points[cars[this_other_car].track_position >> 1].speed;
                    if (cars[this_other_car].speed_class < this_seat) {
                        cars[this_other_car].braking = 1;
                    }
                    else {
                        cars[this_other_car].braking = 0;
                        if (cars[this_other_car].laps_since_pit > 0) {
                            cars[this_other_car].unread_02a = 4 - drivers[cars[this_other_car].driver].quickness << 2;
                        }
                    }
                }
                if (session_type == 4 && cars[this_other_car].laps_since_pit > 0) {
                    this_swap = cars[this_other_car].grid_slot * 5;
                    if (grid_slots[this_swap++] - 4 <= cars[this_other_car].track_position || cars[this_other_car].laps_since_pit > 1) {
                        cars[this_other_car].x = grid_slots[this_swap];
                        this_swap++;
                        cars[this_other_car].y = grid_slots[this_swap];
                        this_swap++;
                        cars[this_other_car].heading = grid_slots[this_swap] * 2;
                        cars[this_other_car].state = CAR_ON_GRID;
                        if (cars[this_other_car].fuel_laps > 0) {
                            cars[this_other_car].fuel_laps--;
                        }
                        if (cars[this_other_car].tyres[cars[this_other_car].tyre_set].condition > 3) {
                            cars[this_other_car].tyres[cars[this_other_car].tyre_set].condition = cars[this_other_car].tyres[cars[this_other_car].tyre_set].condition - 3;
                            cars[this_other_car].tyres[cars[this_other_car].tyre_set].laps++;
                        }
                        if (focus_car == this_other_car) {
                            update_race_panel(0x18, 1);
                        }
                        if (said_formation_lap == 0 && wanted_music == 0) {
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x48, 0, 9, 0, 0, 0, 0);
                            }
                            else {
                                play_commentary(0x48, 0, 7, 0, 0, 0, 0);
                            }
                            said_formation_lap = 1;
                        }
                        continue;
                    }
                }
                flag = 0;
                if (cars[this_other_car].track_position >= track_points) {
                    cars[this_other_car].track_position = cars[this_other_car].track_position - track_points;
                    cars[this_other_car].track_position = cars[this_other_car].track_position + 2;
                    flag = 1;
                }
                x_distance_3 = the_moved_car->x - path_x_3;
                y_distance_2 = *y_address - the_path_y;
                other_x_6 = track_path[cars[this_other_car].track_position] - 4;
                this_other_y = track_path_y[cars[this_other_car].track_position] - 4;
                if (cars[this_other_car].lane_marker != 0x3e8) {
                    cars[this_other_car].heading = course.points[cars[this_other_car].track_position >> 1].heading;
                    if (cars[this_other_car].blocked_ticks < 5 && car_is_blocked(this_other_car, other_x_6, this_other_y) == 1) {
                        cars[this_other_car].track_position = track_position_5;
                        cars[this_other_car].blocked_ticks++;
                        if (cars[this_other_car].blocked_ticks >= 5) {
                            cars[this_other_car].blocked_ticks = 0;
                            if (cars[car_ahead].position >= cars[this_other_car].position && session_type == 5) {
                                this_swap = cars[car_ahead].track_position;
                                cars[car_ahead].track_position = cars[this_other_car].track_position;
                                cars[this_other_car].track_position = this_swap;
                                this_swap = cars[car_ahead].state;
                                cars[car_ahead].state = cars[this_other_car].state;
                                cars[this_other_car].state = this_swap;
                                this_swap = cars[car_ahead].hidden;
                                cars[car_ahead].hidden = cars[this_other_car].hidden;
                                cars[this_other_car].hidden = (char)this_swap;
                                this_swap = cars[car_ahead].x;
                                cars[car_ahead].x = cars[this_other_car].x;
                                cars[this_other_car].x = this_swap;
                                this_swap = cars[car_ahead].y;
                                cars[car_ahead].y = cars[this_other_car].y;
                                cars[this_other_car].y = this_swap;
                                cars[car_ahead].blocked_ticks = 0;
                                break;
                            }
                        }
                        if (cars[this_other_car].orders == 6 && cars[car_ahead].position > cars[this_other_car].position) {
                            if (rand() * 0x83 / 0x7fff == 0) {
                                play_commentary(0x3d, 0, 7, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                            }
                            if (cars[this_other_car].lane_marker != 0x73 && cars_off_track == 0 && session_type != 4) {
                                goto LAB_0048f9ff;
                            }
                        }
                        if (cars[this_other_car].lane_marker != 0x73 && cars_off_track == 0 && session_type != 4 && cars[this_other_car].orders != 6) {
                        LAB_0048f9ff:
                            ;
                            if (car_speed_now(car_ahead, 0) < speed_3) {
                                if (session_type == 5 && rand() * 3 / 0x7fff == 0 && cars[this_other_car].position > 0) {
                                    play_commentary(0x43, 0, 1, drivers[cars[this_other_car].driver].id, drivers[cars[car_ahead].driver].id, cars[this_other_car].position, 0);
                                }
                                switch (cars[this_other_car].lane_marker) {
                                case 0x71:
                                    this_beside = point_beside_car(this_other_car, 9);
                                    cars[this_other_car].x = this_beside.x;
                                    cars[this_other_car].y = this_beside.y;
                                    cars[this_other_car].lane_marker = 0x3e8;
                                    cars_off_track++;
                                    cars[this_other_car].speed_step = 0;
                                    if (4 - drivers[cars[this_other_car].driver].intelligence > rand() * 0xfa / 0x7fff) {
                                        cars[this_other_car].state = CAR_OFF_TRACK;
                                        cars[this_other_car].spin_ticks = 0;
                                        cars[this_other_car].lane_offset = cars[this_other_car].heading;
                                        car_incident[this_other_car] = rand() * 3 / 0x7fff + 0xa;
                                        report_car_incident(this_other_car, this_other_car, 0x67, 0);
                                        if (rand() * 3 / 0x7fff == 0) {
                                            cars[car_ahead].state = CAR_OFF_TRACK;
                                            cars[car_ahead].spin_ticks = 0;
                                            cars[car_ahead].lane_offset = cars[car_ahead].heading;
                                            car_incident[car_ahead] = rand() * 3 / 0x7fff + 0xa;
                                            car_incident[this_other_car] = rand() * 3 / 0x7fff + 0xa;
                                            report_car_incident(this_other_car, car_ahead, 0x67, 0);
                                            queue_tv_event(car_ahead, this_other_car, 6);
                                        }
                                        else {
                                            queue_tv_event(this_other_car, -1, 2);
                                        }
                                    }
                                    else {
                                        if (cars[this_other_car].orders == 4) {
                                            cause_collision(this_other_car, car_ahead);
                                            if (rand() * 0x1f / 0x7fff == 0) {
                                                play_commentary(0x3d, 0, 5, drivers[cars[car_ahead].driver].id, 0, 0, 0);
                                            }
                                        }
                                        else {
                                            if (cars[car_ahead].orders == 1) {
                                                cause_collision(car_ahead, this_other_car);
                                                if (rand() * 0x1f / 0x7fff == 0) {
                                                    play_commentary(0x3d, 0, 1, drivers[cars[car_ahead].driver].id, 0, 0, 0);
                                                }
                                            }
                                        }
                                    }
                                    break;
                                case 0x72:
                                    this_beside = point_beside_car(this_other_car, -9);
                                    cars[this_other_car].x = this_beside.x;
                                    cars[this_other_car].y = this_beside.y;
                                    cars[this_other_car].lane_marker = 0x3e8;
                                    cars_off_track++;
                                    cars[this_other_car].speed_step = 0;
                                    if (4 - drivers[cars[this_other_car].driver].experience > rand() * 0xfa / 0x7fff) {
                                        cars[this_other_car].state = CAR_OFF_TRACK;
                                        cars[this_other_car].spin_ticks = 0;
                                        cars[this_other_car].lane_offset = cars[this_other_car].heading;
                                        car_incident[this_other_car] = rand() * 3 / 0x7fff + 0xa;
                                        report_car_incident(this_other_car, this_other_car, 0x67, 0);
                                        if (rand() * 3 / 0x7fff == 0) {
                                            cars[car_ahead].spin_ticks = 0;
                                            cars[car_ahead].state = CAR_OFF_TRACK;
                                            cars[car_ahead].lane_offset = cars[car_ahead].heading;
                                            car_incident[car_ahead] = rand() * 3 / 0x7fff + 0xa;
                                            car_incident[this_other_car] = rand() * 3 / 0x7fff + 0xa;
                                            report_car_incident(this_other_car, car_ahead, 0x67, 0);
                                            queue_tv_event(car_ahead, this_other_car, 6);
                                        }
                                        else {
                                            queue_tv_event(this_other_car, -1, 2);
                                        }
                                    }
                                    else {
                                        if (cars[this_other_car].orders == 4) {
                                            cause_collision(this_other_car, car_ahead);
                                            if (rand() * 0x1f / 0x7fff == 0) {
                                                play_commentary(0x3d, 0, 5, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                            }
                                        }
                                        else {
                                            if (cars[car_ahead].orders == 1) {
                                                cause_collision(car_ahead, this_other_car);
                                                if (rand() * 0x1f / 0x7fff == 0) {
                                                    play_commentary(0x3d, 0, 1, drivers[cars[car_ahead].driver].id, 0, 0, 0);
                                                }
                                            }
                                        }
                                    }
                                    break;
                                }
                            }
                            else {
                                if (cars[this_other_car].speed_step > track_step_length * 2) {
                                    cars[this_other_car].speed_step = track_step_length - 0x1e;
                                    if (cars[this_other_car].speed_step < 0) {
                                        cars[this_other_car].speed_step = 0;
                                    }
                                }
                            }
                        }
                        cars[this_other_car].track_position = track_position_5;
                        break;
                    }
                    else {
                        cars[this_other_car].blocked_ticks = 0;
                    }
                }
                switch (cars[this_other_car].state) {
                case CAR_STARTING:
                    break;
                default:
                    if (cars[this_other_car].lane_marker == 0x3e8) {
                        break;
                    }
                    if (session_type == 5 && cars[this_other_car].lap < 1 && (char)car_is_on_track(this_other_car) == 1) {
                        break;
                    }
                    if (x_distance_3 != 0) {
                        if (x_distance_3 > 0) {
                            x_distance_3--;
                        }
                        else {
                            x_distance_3++;
                        }
                    }
                    if (y_distance_2 != 0) {
                        if (y_distance_2 > 0) {
                            y_distance_2--;
                        }
                        else {
                            y_distance_2++;
                        }
                    }
                    break;
                }
                if (race_view_on != 0 && (char)find_car_in_front(this_other_car, other_x_6 + x_distance_3, this_other_y + y_distance_2) == 1) {
                    if (flag == 1 && session_type != 4) {
                        finish_lap(this_other_car);
                    }
                    if (held_up_car > 3) {
                        goto LAB_0049082a;
                    }
                    cars[this_other_car].track_position = track_position_5;
                    if (this_other_car == held_up_car) {
                        if (held_up_ticks++ >= 7) {
                            cars[this_other_car].state = CAR_SPINNING;
                            cars[this_other_car].spin_ticks = 0;
                            cars[this_other_car].lane_offset = cars[this_other_car].heading;
                        }
                    }
                    else {
                        held_up_car = this_other_car;
                        held_up_ticks = 0;
                        if (points_are_close(cars[this_other_car].x, cars[this_other_car].y, cars[car_ahead].x, cars[car_ahead].y, 3) == 1) {
                            cars[this_other_car].state = CAR_SPINNING;
                            cars[this_other_car].spin_ticks = 0;
                            cars[this_other_car].lane_offset = cars[this_other_car].heading;
                        }
                    }
                    break;
                }
                if (this_other_car == held_up_car) {
                    held_up_car = 0x63;
                    held_up_ticks = 0;
                }
            LAB_0049082a:
                ;
                the_moved_car->x = other_x_6 + x_distance_3;
                *y_address = this_other_y + y_distance_2;
                if (the_moved_car->x < 0 || *y_address < 0) {
                    the_moved_car->x = path_x_3;
                    *y_address = the_path_y;
                }
                flag_4 = 1;
                this_lane_marker = ((unsigned char (*)[640])(the_moved_car->x + 3))[*y_address + 3][track_picture];
                if (this_lane_marker < 0x60 || this_lane_marker > 0x75) {
                    flag_4 = 0;
                }
                this_lane_marker = ((unsigned char (*)[640])(the_moved_car->x - 3))[*y_address - 3][track_picture];
                if (this_lane_marker < 0x60 || this_lane_marker > 0x75) {
                    flag_4 = 0;
                }
                if (flag_4 == 0) {
                    if (cars[this_other_car].state == CAR_STARTING) {
                        cars[this_other_car].state = CAR_RUNNING;
                    }
                    cars[this_other_car].lane_marker = 0x73;
                }
                if (flag_3 == 1) {
                    record_lap_speed(this_other_car, speed_3);
                    if (cars[this_other_car].sample_count < 0xdb) {
                        cars[this_other_car].sample_count++;
                    }
                }
                if (flag == 1) {
                    cars[this_other_car].speed_step = 0;
                    if (session_type == 4) {
                        switch (cars[this_other_car].laps_since_pit) {
                        case 0:
                            cars[this_other_car].laps_since_pit++;
                            break;
                        case 1:
                            if (cars[this_other_car].race_minutes > 0) {
                                cars[this_other_car].laps_since_pit++;
                            }
                            break;
                        default:
                            if (cars[this_other_car].race_minutes < 1) {
                                cars[this_other_car].laps_since_pit = 1;
                            }
                            break;
                        }
                    }
                    else {
                        if ((char)finish_lap(this_other_car) == 1) {
                            if ((race_flags & 8) != 0) {
                                lower_message_box_count();
                                return;
                            }
                            else {
                                continue;
                            }
                        }
                        else {
                            if (cars[this_other_car].position == 0) {
                                report_incident(1, this_other_car, -1);
                            }
                            else {
                                if (teams[cars[this_other_car].team].control == 1) {
                                    report_incident(2, this_other_car, -1);
                                }
                            }
                        }
                    }
                }
                this_lane_marker = *(unsigned char *)(track_path_y[cars[this_other_car].track_position] * 0x280 + track_path[cars[this_other_car].track_position] + track_picture);
                if (this_lane_marker <= 0x75 && this_lane_marker > 0x60) {
                    cars[this_other_car].unread_5a6++;
                }
                cars[this_other_car].heading = course.points[cars[this_other_car].track_position >> 1].heading;
                if (this_lane_marker >= 0x69 && this_lane_marker <= 0x6d) {
                    this_seat = cars[this_other_car].speed_class;
                    cars[this_other_car].speed_class = this_lane_marker - 0x69;
                    if (cars[this_other_car].speed_class < this_seat) {
                        cars[this_other_car].braking = 1;
                    }
                    else {
                        cars[this_other_car].braking = 0;
                        if (cars[this_other_car].laps_since_pit > 0) {
                            cars[this_other_car].unread_02a = 4 - drivers[cars[this_other_car].driver].quickness << 2;
                        }
                    }
                }
                switch (this_lane_marker) {
                case 0x71:
                case 0x72:
                    cars[this_other_car].lane_marker = this_lane_marker;
                    break;
                case 0x73:
                    if (session_type == 4 && cars[this_other_car].laps_since_pit == 0) {
                        break;
                    }
                    if (session_type == 5 && cars[this_other_car].lap == 0) {
                        break;
                    }
                    cars[this_other_car].lane_marker = this_lane_marker;
                    if (cars[this_other_car].state == CAR_STARTING) {
                        cars[this_other_car].state = CAR_RUNNING;
                    }
                    break;
                case 0x70:
                    cars[this_other_car].pit_position = 0;
                    cars[this_other_car].pit_progress = 0;
                    if (session_type == 4 || (session_type == 5 && cars[this_other_car].lap == cars[this_other_car].lap_target)) {
                        break;
                    }
                    for (k = 0; k < 4; k++) {
                        if (cars[this_other_car].pit_lap[k] == cars[this_other_car].lap) {
                            cars[this_other_car].state = CAR_IN_PIT_LANE;
                            cars[this_other_car].pit_x = the_moved_car->x;
                            cars[this_other_car].pit_y = *y_address;
                            cars[this_other_car].speed_step = 0;
                            cars[this_other_car].lane_marker = 0x73;
                            the_moved_car->x = track_path[cars[this_other_car].track_position] - 4;
                            *y_address = track_path_y[cars[this_other_car].track_position] - 4;
                            if (session_type == 5) {
                                queue_tv_event(this_other_car, -1, 7);
                                if (wanted_music == 0 && (coverage_flags[this_other_car] & 2) == 0) {
                                    switch (k) {
                                    case 1:
                                        play_commentary(0x3e, 0, 0xb, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                        break;
                                    case 2:
                                        play_commentary(0x3e, 0, 0xc, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                        break;
                                    case 3:
                                        play_commentary(0x3e, 0, 0xd, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                        break;
                                    }
                                }
                            }
                            break;
                        }
                    }
                    if (cars[this_other_car].pit_request >= 1) {
                        cars[this_other_car].state = CAR_IN_PIT_LANE;
                        cars[this_other_car].pit_x = the_moved_car->x;
                        cars[this_other_car].pit_y = *y_address;
                        cars[this_other_car].speed_step = 0;
                        cars[this_other_car].lane_marker = 0x73;
                        the_moved_car->x = track_path[cars[this_other_car].track_position] - 4;
                        *y_address = track_path_y[cars[this_other_car].track_position] - 4;
                        if (session_type == 5) {
                            queue_tv_event(this_other_car, -1, 7);
                        }
                    }
                    break;
                default:
                    break;
                }
            }
            if (session_type == 5 && j == 0 && rand() * 0x1e / 0x7fff == 0 && cars[this_other_car].lap > 2) {
                this_car = current_track.laps - (cars[this_other_car].lap - 1);
                if (said_past_half_distance == 0 && cars[this_other_car].lap - 3 == current_track.laps >> 1) {
                    play_commentary(0x41, 0, 0xa, 0, 0, 0, 0);
                    said_past_half_distance = 1;
                }
                if (said_near_half_distance == 0 && cars[this_other_car].lap == current_track.laps - 6 >> 1) {
                    play_commentary(0x41, 0, 0xb, 0, 0, 0, 0);
                    said_near_half_distance = 1;
                }
                if (said_last_lap == 0 && cars[this_other_car].lap == current_track.laps) {
                    play_commentary(0x41, 0, 0xc, 0, 0, 0, 0);
                    said_last_lap = 1;
                }
                if (said_cars_left == 0 && this_car > 2 && this_car < 0xa) {
                    play_commentary(0x41, 0, 0xd, this_car, 0, 0, 0);
                    said_cars_left = 1;
                }
                if (said_quarter_distance == 0 && cars[this_other_car].lap == current_track.laps >> 2) {
                    play_commentary(0x41, 0, 0x13, 0, 0, 0, 0);
                    said_quarter_distance = 1;
                }
                if (said_early_laps == 0 && cars[this_other_car].lap < 0xa) {
                    if (target_weather == 0) {
                        play_commentary(0x44, 0, 1, 0, 0, 0, 0);
                        said_early_laps = 1;
                    }
                    else {
                        if (target_weather > 2) {
                            play_commentary(0x44, 0, 2, 0, 0, 0, 0);
                            said_early_laps = 1;
                        }
                    }
                }
            }
            else {
                if (session_type == 5 && rand() * 0x4e20 / 0x7fff == 0 && cars[this_other_car].position < 6) {
                    this_swap = rand() * 0xa / 0x7fff;
                    this_car = current_track.laps - (cars[this_other_car].lap - 1);
                    if (this_car < 0xa) {
                        switch (this_swap) {
                        case 0:
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x41, 0, 0x15, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                            }
                            else {
                                play_commentary(0x46, 0, 4, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                            }
                            break;
                        case 1:
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x41, 0, 0x16, drivers[cars[this_other_car].driver].id, points_for_place[cars[this_other_car].position], 0, 0);
                            }
                            else {
                                play_commentary(0x46, 0, 9, current_track.country, 0, 0, 0);
                            }
                            break;
                        case 2:
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x41, 0, 0x18, drivers[cars[this_other_car].driver].id, cars[this_other_car].position, 0, 0);
                            }
                            else {
                                if (drivers[cars[this_other_car].driver].races < 0x10 && drivers[cars[this_other_car].driver].races > 1) {
                                    play_commentary(0x45, 0, 4, drivers[cars[this_other_car].driver].races - 1, drivers[cars[this_other_car].driver].id, 0, 0);
                                }
                                else {
                                    if (drivers[cars[this_other_car].driver].races > 0x29) {
                                        play_commentary(0x45, 0, 5, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                    }
                                    else {
                                        play_commentary(0x45, 0, 6, 0, 0, 0, 0);
                                    }
                                }
                            }
                            break;
                        case 3:
                            if (cars[this_other_car].position == 5) {
                                play_commentary(0x41, 0, 0x19, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                            }
                            else {
                                if (drivers[cars[this_other_car].driver].contract_races_left < 4) {
                                    play_commentary(0x46, 0, 1, drivers[cars[this_other_car].driver].id, teams[cars[this_other_car].team].name, 0, 0);
                                }
                            }
                            break;
                        case 4:
                            if (cars[this_other_car].position == 0) {
                                if (rand() * 2 / 0x7fff == 0) {
                                    play_commentary(0x41, 0, 0x1b, drivers[cars[this_other_car].driver].id, teams[cars[this_other_car].team].name, 0, 0);
                                }
                                else {
                                    play_commentary(0x46, 0, 6, drivers[cars[this_other_car].driver].id, teams[cars[this_other_car].team].name, 0, 0);
                                }
                            }
                            break;
                        case 5:
                            this_swap = rand() * 5 / 0x7fff;
                            switch (this_swap) {
                            case 0:
                                play_commentary(0x41, 0, 0x1d, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                break;
                            case 1:
                                if (drivers[cars[this_other_car].driver].points == 0) {
                                    play_commentary(0x46, 0, 0x14, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                }
                                break;
                            case 2:
                                if (drivers[cars[this_other_car].driver].season_points == 0) {
                                    play_commentary(0x46, 0, 0x13, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                }
                                break;
                            case 3:
                                play_commentary(0x46, 0, 0x15, drivers[cars[this_other_car].driver].id, points_for_place[cars[this_other_car].position], 0, 0);
                                break;
                            case 4:
                                play_commentary(0x46, 0, 0x16, drivers[cars[this_other_car].driver].id, ((&drivers[cars[this_other_car].driver].season_points)[0]) + points_for_place[cars[this_other_car].position], 0, 0);
                                break;
                            }
                            break;
                        case 6:
                            if (cars[this_other_car].position == 0) {
                                if (drivers[cars[this_other_car].driver].wins > 0) {
                                    play_commentary(0x41, 0, 0x1e, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                }
                                else {
                                    play_commentary(0x41, 0, 0x24, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                }
                            }
                            break;
                        case 7:
                            if (cars[this_other_car].position == 0) {
                                play_commentary(0x44, 0, 7, teams[cars[this_other_car].team].name, 0, 0, 0);
                            }
                            break;
                        case 8:
                            this_swap = car_in_place(0);
                            this_car = car_in_place(1);
                            if ((cars[this_car].team + 0) == cars[this_swap].team) {
                                play_commentary(0x46, 0, 1, teams[cars[this_other_car].team].name, 0, 0, 0);
                            }
                            break;
                        case 9:
                            if (cars[this_other_car].position == 0 && cars[this_other_car].lap > 0x3c) {
                                play_commentary(0x46, 0, 2, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                            }
                            break;
                        }
                    }
                    else {
                        if (session_type == 5) {
                            switch (this_swap) {
                            case 1:
                                play_commentary(0x41, 0, 7, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                break;
                            case 2:
                                play_commentary(0x33, 0, 3, drivers[cars[this_other_car].driver].id, cars[this_other_car].position, 0, 0);
                                break;
                            case 3:
                                if (((short *)points_for_place)[6] == 0 && cars[this_other_car].position > 5) {
                                    play_commentary(0x41, 0, 0x1a, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                }
                                break;
                            case 4:
                                if (target_weather > 2) {
                                    play_commentary(0x44, 0, 3, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                }
                                else {
                                    if (cars[this_other_car].position > 7) {
                                        if (rand() * 2 / 0x7fff == 0) {
                                            play_commentary(0x45, 0, 0xe, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                        }
                                        else {
                                            play_commentary(0x46, 0, 0xd, drivers[cars[this_other_car].driver].id, current_track.country, 0, 0);
                                        }
                                    }
                                }
                                break;
                            case 5:
                                if (cars[this_other_car].fuel_laps < 0xa) {
                                    play_commentary(0x44, 0, 6, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                }
                                else {
                                    if (cars[this_other_car].position < 2) {
                                        play_commentary(0x46, 0, 0x11, teams[cars[this_other_car].team].name, 0, 0, 0);
                                    }
                                }
                                break;
                            case 6:
                                this_car = rand() * 3 / 0x7fff;
                                switch (this_car) {
                                case 0:
                                    play_commentary(0x46, 0, 3, drivers[cars[this_other_car].driver].id, cars[this_other_car].position, 0, 0);
                                    break;
                                case 1:
                                    play_commentary(0x46, 0, 5, drivers[cars[this_other_car].driver].id, cars[this_other_car].position, 0, 0);
                                    break;
                                case 2:
                                    play_commentary(0x45, 0, 3, drivers[cars[this_other_car].driver].id, cars[this_other_car].position, 0, 0);
                                    break;
                                }
                                break;
                            case 7:
                                play_commentary(0x45, 0, 2, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                break;
                            case 8:
                                if (cars[this_other_car].position > 9) {
                                    play_commentary(0x45, 0, 7, drivers[cars[this_other_car].driver].id, 0, 0, 0);
                                }
                                else {
                                    play_commentary(0x45, 0, 0xd, 0, 0, 0, 0);
                                }
                                break;
                            }
                        }
                    }
                }
            }
        }
        steps_left_a--;
    } while (steps_left_a > 0 && tv_events_waiting() == 0);
LAB_00492b09:
    ;
    update_positions();
    this_seat = 0;
    if (race_view_on == 0) {
        for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
            if (cars[this_other_car].status < STATUS_NOT_RUNNING) {
                cars[this_other_car].hidden = 0;
                if (track_number == 5 || track_number == 0xf) {
                    if (track_number == 5) {
                        if (cars[this_other_car].track_position >= 0x77c && cars[this_other_car].track_position <= 0x8b8) {
                            cars[this_other_car].hidden = 1;
                        }
                    }
                    else {
                        if (cars[this_other_car].track_position >= 0x59e && cars[this_other_car].track_position <= 0x5e8) {
                            cars[this_other_car].hidden = 1;
                        }
                    }
                }
            }
        }
    }
    else {
        if (race_view_on != 0 && windows[0].page_draw == (int)draw_race_page) {
            for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
                if (cars[this_other_car].status < STATUS_NOT_RUNNING) {
                    drawn_l[this_other_car].x = cars[this_other_car].x;
                    drawn_l[this_other_car].y = cars[this_other_car].y;
                    drawn_l[this_other_car].is_shown = 0;
                    drawn_l[this_other_car].old_is_shown = drawn_l[this_other_car].is_shown;
                    cars[this_other_car].hidden = 0;
                    if (track_number == 5 || track_number == 0xf) {
                        if (track_number == 5) {
                            if (cars[this_other_car].track_position >= 0x77c && cars[this_other_car].track_position <= 0x8b8) {
                                cars[this_other_car].hidden = 1;
                            }
                        }
                        else {
                            if (cars[this_other_car].track_position >= 0x59e && cars[this_other_car].track_position <= 0x5e8) {
                                cars[this_other_car].hidden = 1;
                            }
                        }
                    }
                }
                else {
                    drawn_l[this_other_car].is_shown = 1;
                    drawn_l[this_other_car].old_is_shown = drawn_l[this_other_car].is_shown;
                }
            }
            for (this_other_car = car_5; car_count_3 > this_other_car; this_other_car++) {
                if (cars[this_other_car].state == CAR_WRECKED) {
                    lane_offset_6 = cars[this_other_car].lane_offset;
                    this_unread_d = 0x4000;
                    drawn_l[this_seat].x = (cars[this_other_car].x - 9 < 0x265 ? cars[this_other_car].x - 9 : 0x265) > 1 ? (cars[this_other_car].x - 9 < 0x265 ? cars[this_other_car].x - 9 : 0x265) : 1;
                    drawn_l[this_seat].y = (cars[this_other_car].y - 9 < 0x179 ? cars[this_other_car].y - 9 : 0x179) > 1 ? (cars[this_other_car].y - 9 < 0x179 ? cars[this_other_car].y - 9 : 0x179) : 1;
                    restore_area(drawn_l[this_seat].x, drawn_l[this_seat].y, 0x1a, 0x1a);
                    draw_picture(lane_offset_6, drawn_l[this_seat].x, drawn_l[this_seat].y, 0x1a, 0x1a, (int)car_crash_pictures);
                    show_area(drawn_l[this_seat].x, drawn_l[this_seat].y, 0x1a, 0x1a);
                }
                else {
                    draw_car_on_track(this_other_car);
                }
            }
            this_seat = 0;
            for (this_other_car = 0; this_other_car < 0x26; this_other_car++) {
                if (drawn_l[this_other_car].old_is_shown == 0) {
                    left_a = drawn_l[this_other_car].x < drawn_l[this_other_car].old_x ? drawn_l[this_other_car].x : drawn_l[this_other_car].old_x;
                    right_a = (drawn_l[this_other_car].x > drawn_l[this_other_car].old_x ? drawn_l[this_other_car].x : drawn_l[this_other_car].old_x) + 0xc;
                    top_2 = drawn_l[this_other_car].old_y < drawn_l[this_other_car].y ? drawn_l[this_other_car].old_y : drawn_l[this_other_car].y;
                    bottom_2 = (drawn_l[this_other_car].old_y > drawn_l[this_other_car].y ? drawn_l[this_other_car].old_y : drawn_l[this_other_car].y) + 0xc;
                    drawn_l[this_other_car].old_is_shown = 1;
                    for (this_seat = this_other_car + 1; this_seat < 0x27; this_seat++) {
                        if ((drawn_l[this_seat].old_is_shown == 0 && drawn_l[this_seat].old_x > left_a && drawn_l[this_seat].old_x < right_a && drawn_l[this_seat].old_y > top_2 && drawn_l[this_seat].old_y < bottom_2) || (drawn_l[this_seat].old_x > left_a && drawn_l[this_seat].old_x < right_a && drawn_l[this_seat].old_y + 0xc > top_2 && drawn_l[this_seat].old_y + 0xc < bottom_2) || (drawn_l[this_seat].old_x + 0xc > left_a && drawn_l[this_seat].old_x + 0xc < right_a && drawn_l[this_seat].old_y + 0xc > top_2 && drawn_l[this_seat].old_y + 0xc < bottom_2) || (drawn_l[this_seat].old_x + 0xc > left_a && drawn_l[this_seat].old_x + 0xc < right_a && drawn_l[this_seat].old_y > top_2 && drawn_l[this_seat].old_y < bottom_2)) {
                            left_a = drawn_l[this_seat].old_x < left_a ? drawn_l[this_seat].old_x : left_a;
                            right_a = drawn_l[this_seat].old_x + 0xc > right_a ? drawn_l[this_seat].old_x + 0xc : right_a;
                            top_2 = drawn_l[this_seat].old_y < top_2 ? drawn_l[this_seat].old_y : top_2;
                            bottom_2 = drawn_l[this_seat].old_y + 0xc > bottom_2 ? drawn_l[this_seat].old_y + 0xc : bottom_2;
                            drawn_l[this_seat].old_is_shown = 1;
                        }
                        if (drawn_l[this_seat].is_shown == 0 && ((drawn_l[this_seat].x > left_a && drawn_l[this_seat].x < right_a && drawn_l[this_seat].y > top_2 && drawn_l[this_seat].y < bottom_2) || (drawn_l[this_seat].x > left_a && drawn_l[this_seat].x < right_a && drawn_l[this_seat].y + 0xc > top_2 && drawn_l[this_seat].y + 0xc < bottom_2) || (drawn_l[this_seat].x + 0xc > left_a && drawn_l[this_seat].x + 0xc < right_a && drawn_l[this_seat].y + 0xc > top_2 && drawn_l[this_seat].y + 0xc < bottom_2) || (drawn_l[this_seat].x + 0xc > left_a && drawn_l[this_seat].x + 0xc < right_a && drawn_l[this_seat].y > top_2 && drawn_l[this_seat].y < bottom_2))) {
                            left_a = drawn_l[this_seat].x < left_a ? drawn_l[this_seat].x : left_a;
                            right_a = drawn_l[this_seat].x + 0xc > right_a ? drawn_l[this_seat].x + 0xc : right_a;
                            top_2 = drawn_l[this_seat].y < top_2 ? drawn_l[this_seat].y : top_2;
                            bottom_2 = drawn_l[this_seat].y + 0xc > bottom_2 ? drawn_l[this_seat].y + 0xc : bottom_2;
                            drawn_l[this_seat].is_shown = 1;
                        }
                    }
                    show_area((left_a < 0x280 ? left_a : 0x280) > 0 ? (left_a < 0x280 ? left_a : 0x280) : 0, (top_2 < 0x1cc ? top_2 : 0x1cc) > 0 ? (top_2 < 0x1cc ? top_2 : 0x1cc) : 0, (right_a - left_a < 0x280 ? right_a - left_a : 0x280) > 1 ? (right_a - left_a < 0x280 ? right_a - left_a : 0x280) : 1, (bottom_2 - top_2 < 0x1cc ? bottom_2 - top_2 : 0x1cc) > 1 ? (bottom_2 - top_2 < 0x1cc ? bottom_2 - top_2 : 0x1cc) : 1);
                }
            }
            for (this_other_car = 0; car_count > this_other_car; this_other_car++) {
                if (drawn_l[this_other_car].is_shown == 0) {
                    show_area(drawn_l[this_other_car].x, drawn_l[this_other_car].y, 0xc, 0xc);
                }
                if (drawn_l[this_other_car].old_is_shown == 0) {
                    show_area(drawn_l[this_other_car].old_x, drawn_l[this_other_car].old_y, 0xc, 0xc);
                }
            }
            if (push_window(find_window(3)) != -1) {
                draw_lap_time_bar();
                redraw_whole_window();
                pop_window();
            }
            if (push_window(find_window(5)) != -1) {
                draw_lap_time_bar();
                redraw_whole_window();
                pop_window();
            }
            redraw_window(find_window(6));
        }
    }
    if (network.mode != 0 && network.player == 0 && (race_view_on != 0 || session_type == 5)) {
        send_car_places(0, TO_OTHERS, 0);
    }
    pop_window();
    if (network.mode != 0) {
    }
    goto LAB_004939dc;
    add_car_out(1, 0x17, 0);
    add_car_out(0, 0x19, 0);
    add_car_out(0, 0x1a, 0);
    add_car_out(0, 0x18, 0);
    add_car_out(0, 0xa, 0);
    queue_tv_event(0, -1, 2);
LAB_004939dc:
    ;
    if (session_type == 2) {
        set_grid_from_qualifying();
        mark_qualifiers();
        show_qualifying_news();
        if (network.mode != 0 && network.mode == 2 && race_view_on == 0 && race_step_count % 2 == 0 && qualifying_times.rows[0].qualified == 1) {
            send_qualifying_times();
        }
    }
    if (race_ticks % 0x32 == 0) {
        show_two_cars_message();
    }
    if (race_ticks >= 0x258) {
        race_ticks = 0;
        unread_race_flag_4 = 0;
        race_step_count++;
        if (race_step_count % 5 == 0) {
            if (network.mode != 0 && network.player == 0) {
                save_or_load(0x80, "Backup.Gps");
            }
            if (session_type == 5 && places_commentary_step == 2) {
                places_commentary_step = 0;
            }
            if (network.mode != 0 && network.player != 0) {
            }
            else {
                if (weather_now < target_weather) {
                    weather_now++;
                    if (weather_now > 3) {
                        play_commentary(0x47, 0, 5, 0, 0, 0, 0);
                    }
                }
                else {
                    if (weather_now > target_weather) {
                        weather_now--;
                    }
                }
                refresh_weather_button(1);
                if (network.mode != 0 && network.player == 0 && (race_flags & 8) == 0) {
                    send_car_action(1, 0, ACTION_WEATHER, target_weather, weather_now);
                }
            }
        }
        if (network.mode != 0 && network.player != 0) {
        }
        else {
            weather_steps++;
            if (weather_steps >= weather_interval) {
                weather_steps = 0;
                if (target_weather > 0) {
                    this_other_car = 0;
                    if (rand() * 3 / 0x7fff == 1) {
                        target_weather++;
                        if (target_weather > 4) {
                            target_weather = 1;
                        }
                        this_other_car = 1;
                    }
                    else {
                        if (rand() * 3 / 0x7fff == 1) {
                            target_weather--;
                            if (target_weather < 1) {
                                target_weather = 4;
                            }
                            this_other_car = 1;
                        }
                    }
                    if (this_other_car == 1) {
                        if (network.mode != 0 && network.player == 0 && (race_flags & 8) == 0) {
                            send_car_action(1, 0, ACTION_WEATHER, target_weather, weather_now);
                        }
                        announced_weather = target_weather;
                        queue_tv_event(-1, -1, 0x14);
                        switch (target_weather) {
                        case 0:
                            break;
                        case 1:
                            play_commentary(0x47, 0, 2, 0, 0, 0, 0);
                            break;
                        default:
                            if (weather_now < 2) {
                                play_commentary(0x47, 0, 1, 0, 0, 0, 0);
                                break;
                            }
                            if (weather_now > target_weather) {
                                play_commentary(0x47, 0, 4, 0, 0, 0, 0);
                            }
                            else {
                                play_commentary(0x47, 0, 3, 0, 0, 0, 0);
                            }
                            break;
                        }
                        refresh_weather_button(1);
                    }
                }
            }
        }
    }
    if (pit_queue_length() > 0) {
        if (race_view_on != 0 || two_cars_view_on != 0) {
            stop_race_clock();
            if (network.mode != 0) {
                /* An original mistake: the array has four entries, is asked with a team and is marked with a car. Both can be
                 * above 3, and then the loop reads and changes the locals behind it, from roll on. */
                for (this_other_car = 0; this_other_car < 4; this_other_car++) {
                    *(char *)(stop_was_sent_4 + this_other_car) = 0;
                }
                this_seat = pit_queue_length();
                for (this_other_car = 0; this_seat > this_other_car; this_other_car++) {
                    if (*(unsigned char *)(stop_was_sent_4 + cars[pit_queue[this_other_car]].team) == 0) {
                        send_wait_for_team(cars[pit_queue[this_other_car]].team);
                        send_pit_stops(cars[pit_queue[this_other_car]].team, cars[pit_queue[this_other_car]].seat, 1);
                        *(char *)(stop_was_sent_4 + pit_queue[this_other_car]) = 1;
                    }
                    return;
                }
            }
            show_next_pit_stop();
        }
        return;
    }
    else {
        if (cars_out_waiting() > 0) {
            share_waiting_cars();
        }
        else {
            show_tv_report_panel();
        }
    }
    if (race_view_on == 0) {
        if (two_cars_view_on != 0) {
        }
        else {
            leave_qualifying_panel();
        }
    }
    else {
        pass_on_redraw_window(find_window(1));
        update_course_window(focus_car, 0);
    }
}
