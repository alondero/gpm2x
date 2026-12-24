/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00532e50.

#include "network_state.h"
#include "result.h"
#include "chassis.h"
#include "car.h"
#include "race_action.h"
#include "settings.h"

extern char draw_externals_page[];
extern char player_focus_cars[];
extern char session_started;
extern char session_type;
extern char draw_internals_page[];
extern char draw_car_setup_page[];
extern int main_window;
extern unsigned char lap_time_watchers[];
extern short leader_lap;
extern char light_next_start_light[];
extern int page_choice_2;
extern int page_choice_1;
extern char draw_start_lights_page[];
extern char race_speed;
extern short teams_run;
extern short two_cars_view_on;
extern short teams_to_run_count;
extern char draw_driver_aids_page[];
extern char ui_mode;
extern char weather_now;
extern short focus_car;
extern int page_draw;
extern char target_weather;
extern int start_page_timer();
extern int show_page();
extern int load_external_part_pictures();
extern int load_internal_part_pictures();
extern int part_name();
extern int fit_part();
extern int work_out_performance();
extern int fill_setup_fields();
extern int unpack_car_setup();
extern int open_race_page();
extern int refresh_weather_button();
extern int draw_race_buttons();
extern int update_race_panel();
extern int set_pit_lap_fields();
extern int stop_race_clock();
extern int draw_race_phases();
extern int redraw_window();
extern int find_window();
extern int store_window();
extern int cull_waiting_packets();
extern int send_pit_stops();
extern int send_lap_times();
extern int add_two_cars_message();
extern int report_incident();
extern int send_wait_for_team();

void run_race_action(int *buffer)
{
    int *this_buffer;
    int team_3;
    int other_seat_5;
    char other_part_l[4];
    int first_value;
    int other_car_6;
    int this_part;
    int this_other_team;
    int seat_4;
    int car_4;
    int the_component;
    int action_5;
    int seat_6;

    car_4 = *buffer;
    buffer++;
    action_5 = *buffer;
    buffer++;
    if (car_4 < 0) {
    }
    else {
        switch (action_5) {
        case ACTION_FUEL_MIX:
            cars[car_4].fuel_mix = *buffer;
            buffer++;
            return;
        case ACTION_TYRE_USE:
            cars[car_4].tyre_use = *buffer;
            buffer++;
            return;
        case ACTION_PACE:
            cars[car_4].pace = *buffer;
            buffer++;
            return;
        case ACTION_LAP_DONE:
            cars[car_4].fuel_laps = *buffer;
            buffer++;
            cars[car_4].lap = *buffer;
            buffer++;
            cars[car_4].tyres[cars[car_4].tyre_set].condition = *buffer;
            buffer++;
            update_race_panel(0x1c, 1);
            return;
        case ACTION_CAR_STATE:
            cars[car_4].state = *buffer;
            buffer++;
            cars[car_4].status = *buffer;
            buffer++;
            if (focus_car == car_4) {
                update_race_panel(0xffff, 1);
                draw_race_buttons(0, 1);
            }
            return;
        case ACTION_PIT_REQUEST_DONE:
            cars[*buffer].pit_request = 0;
            if (focus_car == *buffer) {
                set_pit_lap_fields(focus_car);
                update_race_panel(0x80, 1);
                store_window(0, main_window);
            }
            return;
        case ACTION_ORDERS:
            cars[car_4].orders = *buffer;
            buffer++;
            cars[car_4].pace = *buffer;
            buffer++;
            cars[car_4].fuel_mix = *buffer;
            buffer++;
            cars[car_4].tyre_use = *buffer;
            buffer++;
            return;
        case ACTION_SESSION_STARTED:
            session_started = *buffer;
            if (session_started != 0 && page_draw == (int)draw_start_lights_page) {
                open_race_page();
            }
            return;
        case ACTION_RACE_SPEED:
            race_speed = *buffer;
            update_race_panel(0x20, 1);
            return;
        case ACTION_LEADER_LAP:
            leader_lap = *buffer;
            update_race_panel(1, 1);
            return;
        case ACTION_PIT_REQUEST:
            cars[car_4].pit_request = *buffer;
            return;
        case ACTION_POSITION:
            if (two_cars_view_on != 0) {
            }
            else {
                cars[car_4].position = *buffer;
                update_race_panel(0x40, 1);
            }
            return;
        case ACTION_WEATHER:
            target_weather = *buffer;
            buffer++;
            weather_now = *buffer;
            buffer++;
            refresh_weather_button(1);
            return;
        case ACTION_TEAMS_RUN:
            teams_run = *buffer;
            buffer++;
            teams_to_run_count = *buffer;
            buffer++;
            update_race_panel(0x200, 1);
            return;
        case ACTION_DRIVER_AIDS_IN_GARAGE:
            this_other_team = car_4 / 3;
            seat_4 = car_4 % 3;
            chassis[this_other_team][seat_4].driver_aids = *buffer;
            if (page_choice_1 == this_other_team && page_choice_2 == seat_4 && page_draw == (int)draw_driver_aids_page) {
                show_page(0);
            }
            return;
        case ACTION_FIT_PART_IN_GARAGE:
            team_3 = car_4 / 3;
            other_seat_5 = car_4 % 3;
            the_component = *buffer;
            buffer++;
            first_value = *buffer;
            buffer++;
            part_name(team_3, other_seat_5, the_component, 0, (int)other_part_l);
            if (fit_part(team_3, other_seat_5, the_component, first_value, 0) != 0 && ui_mode == 0xb) {
                if (the_component <= 7 || the_component == 0xa) {
                    if (team_3 == page_choice_1 && other_seat_5 == page_choice_2 && page_draw == (int)draw_internals_page) {
                        load_internal_part_pictures();
                        show_page(0);
                    }
                }
                else {
                    if (the_component >= 0xb && team_3 == page_choice_1 && other_seat_5 == page_choice_2 && page_draw == (int)draw_externals_page) {
                        load_external_part_pictures();
                        show_page(0);
                    }
                }
                goto LAB_005333d8;
            }
        LAB_005333d8:
            ;
            return;
        case ACTION_FIT_PART:
            the_component = *buffer;
            buffer++;
            first_value = *buffer;
            buffer++;
            part_name(cars[car_4].team, cars[car_4].seat, the_component, 0, (int)other_part_l);
            if (fit_part(cars[car_4].team, cars[car_4].seat, the_component, first_value, 0) != 0) {
                goto LAB_0053349a;
            }
        LAB_0053349a:
            ;
            work_out_performance(1);
            return;
        case ACTION_STAGES:
        case ACTION_STAGES_AND_DRAW:
            settings.stages_to_play = *buffer;
            buffer++;
            session_type = *buffer;
            buffer++;
            if (action_5 == ACTION_STAGES_AND_DRAW && page_choice_1 == 0) {
                draw_race_phases(1);
            }
            return;
        case ACTION_CAR_SETUP:
            this_buffer = buffer;
            first_value = *this_buffer;
            this_buffer++;
            seat_6 = *this_buffer;
            this_buffer++;
            this_part = (int)(chassis[first_value][seat_6].part);
            unpack_car_setup(this_buffer);
            if (page_draw == (int)draw_car_setup_page && first_value == page_choice_1 && seat_6 == page_choice_2) {
                fill_setup_fields();
                show_page(0);
            }
            work_out_performance(1);
            return;
        case ACTION_DRIVER_AIDS:
            chassis[cars[car_4].team][cars[car_4].seat].driver_aids = *buffer;
            work_out_performance(1);
            return;
        case ACTION_SHOW_PIT_STOPS:
            stop_race_clock();
            send_wait_for_team(cars[car_4].team);
            send_pit_stops(cars[car_4].team, cars[car_4].seat, 1);
            return;
        case ACTION_PIT_LAPS:
            cars[car_4].pit_lap[0] = *buffer;
            buffer++;
            cars[car_4].pit_lap[1] = *buffer;
            buffer++;
            cars[car_4].pit_lap[2] = *buffer;
            buffer++;
            cars[car_4].pit_lap[3] = *buffer;
            buffer++;
            return;
        case ACTION_SPEED_SAMPLE:
            cars[car_4].sample_count = *buffer;
            buffer++;
            cars[car_4].best_speed[cars[car_4].sample_count] = *buffer;
            buffer++;
            cars[car_4].lap_speed[cars[car_4].sample_count] = *buffer;
            buffer++;
            cars[car_4].track_position = (unsigned char)*buffer;
            buffer++;
            first_value = find_window(3);
            if (first_value != -1) {
                redraw_window(first_value);
            }
            first_value = find_window(7);
            if (first_value != -1) {
                redraw_window(first_value);
            }
            return;
        case ACTION_LAST_LAP:
            cars[car_4].position = *buffer;
            buffer++;
            last_lap_times[car_4].time[MINUTES] = *buffer;
            buffer++;
            last_lap_times[car_4].time[SECONDS] = *buffer;
            buffer++;
            last_lap_times[car_4].time[FRACTION] = *buffer;
            buffer++;
            if (cars[car_4].team == network.player) {
            }
            return;
        case ACTION_TWO_CARS_MESSAGE:
            first_value = *buffer;
            buffer++;
            other_car_6 = *buffer;
            buffer++;
            add_two_cars_message(car_4, first_value, other_car_6);
            return;
        case ACTION_INCIDENT:
            first_value = *buffer;
            buffer++;
            other_car_6 = *buffer;
            buffer++;
            report_incident(car_4, first_value, other_car_6);
            return;
        case ACTION_WATCH_LAP_TIMES:
            first_value = *buffer;
            buffer++;
            other_car_6 = *buffer;
            buffer++;
            lap_time_watchers[first_value] = lap_time_watchers[first_value] | 1 << (char)other_car_6;
            if (first_value == 0 && network.player == 0) {
                send_lap_times();
            }
            return;
        case ACTION_STOP_WATCHING:
            first_value = *buffer;
            buffer++;
            other_car_6 = *buffer;
            buffer++;
            lap_time_watchers[first_value] = lap_time_watchers[first_value] & ~(1 << (char)other_car_6);
            if (first_value == 0) {
                cull_waiting_packets();
            }
            return;
        case ACTION_FOCUS_CAR:
            player_focus_cars[*buffer] = (char)car_4;
            return;
        case ACTION_START_LIGHTS:
            start_page_timer((int)light_next_start_light, 8);
            return;
        }
    }
}
