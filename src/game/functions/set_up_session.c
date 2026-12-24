/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00480090.

#include "network_state.h"
#include "track.h"
#include "car.h"
#include "team.h"
#include "race_action.h"

extern short race_team;
extern short focus_car;
extern char weather_now;
extern char race_speed;
extern char weather_steps;
extern short car_count;
extern char target_weather;
extern short race_ticks;
extern char weather_interval;
extern char session_type;
extern unsigned short race_flags;
extern short race_step_count;
extern short running_cars;
extern short race_seat;
extern int page_choice_1;
extern short race_index;
extern short player_team;
extern short unread_race_flag_4;
int work_out_performance(int for_race);
int prepare_session(void);
int set_up_session_cars(void);
int place_cars(int keep_qualifying);
int load_race_track(void);
int work_out_car_score(int car);
int team_car(int seat, int team);
int wait_for_network(unsigned int timeout);
int begin_session(int restored);
int next_running_seat(unsigned int team, int seat);
int focus_on_players(void);
int focus_on_team(unsigned int team);
int keep_race_event(int event, unsigned int driver, unsigned int other_driver, unsigned int action);
int remove_system_menu(void);
int add_system_menu(void);
int clear_two_cars_view(void);
int send_car_action(int must_be_kept, int car, int action, unsigned int param_4, unsigned int param_5);
int rand();

void set_up_session(void)
{
    int mode_2;
    int this_loop;

    mode_2 = page_choice_1;
    work_out_performance(1);
    if (((mode_2 == 2) || (mode_2 == 8)) || (mode_2 == 4)) {
        focus_on_players();
        focus_on_team((int)player_team);
        clear_two_cars_view();
        keep_race_event(0, 0, 0, 0);
        race_ticks = 0;
        unread_race_flag_4 = 0;
        weather_interval = 0x14;
        weather_steps = 0;
        race_step_count = 0;
        if (((network.mode != 0) && (network.player != 0)) && ((race_flags & 8) == 0)) {
        }
        else {
            if ((((rand() * 3) / 0x7fff == 0) && (current_track.rain_likely == 1)) &&
                ((race_index < 3 || (10 < race_index)))) {
                if ((rand() * 3) / 0x7fff == 0) {
                    target_weather = 2;
                }
                else {
                    target_weather = 1;
                }
            }
            else {
                if ((rand() * 5) / 0x7fff != 1) {
                    target_weather = 0;
                }
                else {
                    if ((rand() * 3) / 0x7fff == 1) {
                        target_weather = 2;
                    }
                    else {
                        target_weather = 1;
                    }
                }
            }
            weather_now = target_weather;
        }
        if (((network.mode != 0) && (network.player == 0)) && ((race_flags & 8) == 0)) {
            send_car_action(1, 0, ACTION_WEATHER, (int)target_weather, (int)weather_now);
            wait_for_network(0x5dc);
        }
        place_cars(0);
        if ((mode_2 == 4) || (mode_2 == 8)) {
            session_type = 1;
            for (this_loop = 0; this_loop < 0x27; this_loop = this_loop + 1) {
                if ((teams[cars[this_loop].team].control == 1)
                    || ('d' < cars[this_loop].fuel_laps)) {
                    cars[this_loop].fuel_laps = 7;
                }
                work_out_car_score(this_loop);
            }
        }
    }
    else {
        load_race_track();
    }
    car_count = 0;
    running_cars = car_count;
    prepare_session();
    if ((race_flags & 8) != 0) {
        set_up_session_cars();
    }
    race_seat = 0;
    race_seat = next_running_seat((int)race_team, 0);
    focus_car = team_car((int)race_seat, (int)race_team);
    race_speed = 9;
    if (mode_2 == 8) {
    }
    else {
        if ((race_flags & 8) != 0) {
            remove_system_menu();
        }
        else {
            add_system_menu();
            if (mode_2 == 1) {
                begin_session(1);
            }
            else {
                begin_session(0);
            }
        }
    }
}
