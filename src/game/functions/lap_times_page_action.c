/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052b340.

#include "network_state.h"
#include "control.h"
#include "message_type.h"

extern int race_list_owner;
extern short focus_car;
extern short two_cars_view_on;
extern short player_team;
extern int active_control;
void send_packet();
void return_to_race_page();
void next_running_car();
void show_select_car_panel();
void open_two_cars_page();

void lap_times_page_action(void)
{
    switch (active_control) {
    case 1:
        if (network.mode != 0 && network.player == race_list_owner) {
            send_packet(MSG_BACK_TO_RACE, 0, TO_OTHERS, 0, &player_team, 1);
        }
        focus_car = page_controls[1].value;
        if (two_cars_view_on != 0) {
            open_two_cars_page();
        } else {
            return_to_race_page();
        }
        break;
    case 2:
        show_select_car_panel();
        break;
    case 3:
        next_running_car(1);
        break;
    case 4:
        next_running_car(-1);
        break;
    }
}
