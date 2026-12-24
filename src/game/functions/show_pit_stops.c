/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005131c0.

#include "transport.h"

extern int pit_repair_time;
extern short race_view_on;
extern int pit_repair_changed;
extern short two_cars_view_on;
extern unsigned char race_page_open;
int palette_is_black();
void fade_and_call(void (*param_1)(), int param_2);
void choose_pit_car(int team, int seat, int context);
void show_pit_stops_page();
void leave_pit_stops_page();

void show_pit_stops(int player, int a, int b)
{
    if (race_view_on == 0 && two_cars_view_on == 0) {
        return;
    }
    pit_repair_changed = 0;
    pit_repair_time = 0;
    race_page_open = 0;
    if (team_transport[player].flags & 1) {
        leave_pit_stops_page();
    } else {
        choose_pit_car(player, a, b);
        if (palette_is_black() != 0) {
            fade_and_call(show_pit_stops_page, 0);
        } else {
            show_pit_stops_page();
        }
    }
}
