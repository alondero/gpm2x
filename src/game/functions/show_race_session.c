/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050bcc0.

#include "network_state.h"
#include "race_action.h"

extern short race_ticks;
extern short unread_race_flag_4;
extern unsigned char weather_steps;
extern short race_step_count;
extern short two_cars_view_on;
extern char session_started;
extern int control_pictures;
extern int page_button_pictures;
void cancel_delayed_call();
void open_race_page();
void resume_race_clock();
void focus_on_players();
void focus_on_team();
void load_car_speeds();
void load_race_pictures();
void add_system_menu();
void open_two_cars_page();
void send_car_action();

void show_race_session(void)
{
    cancel_delayed_call();
    if (network.mode != 0) {
        send_car_action(0, 0, ACTION_START_LIGHTS, 0, 0);
    }
    focus_on_players();
    focus_on_team(0);
    race_ticks = 0;
    unread_race_flag_4 = 0;
    weather_steps = 0;
    race_step_count = 0;
    control_pictures = page_button_pictures;
    load_car_speeds();
    if (two_cars_view_on != 0) {
        open_two_cars_page();
    } else {
        load_race_pictures();
        open_race_page();
        if (network.mode != 0 && network.mode == 2) {
            add_system_menu();
        }
        if (session_started != 0) {
            resume_race_clock();
        }
    }
}
