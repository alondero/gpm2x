/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052bcb0.

#include "network_state.h"
#include "race_action.h"

extern int prefers_two_cars_page;
extern short two_cars_view_on;
void open_race_page();
void remove_system_menu();
void send_race_action();
void show_two_cars_page();

void open_two_cars_page()
{
    if (prefers_two_cars_page == 0) {
        open_race_page();
    } else {
        if (network.mode != 0) {
            remove_system_menu();
        }
        send_race_action(0, 0, ACTION_WATCH_LAP_TIMES, 0, 0);
        if (network.mode != 0 && network.player != 0) {
            two_cars_view_on = 0;
            return;
        } else {
            show_two_cars_page();
        }
    }
}
