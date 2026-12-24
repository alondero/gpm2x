/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052e550.

#include "network_state.h"
#include "coverage.h"
#include "window.h"
#include "car.h"
#include "race_action.h"

extern short race_ticks;
extern short two_cars_view_on;
extern short two_cars_message_count;
extern int page_draw;
int draw_two_cars_page();
void draw_two_cars_panel();
void show_two_cars_message();
void send_race_action();

void add_two_cars_message(int message, int car, int other_car)
{
    if (network.mode != 0 && network.player == 0) {
        send_race_action(0, message, ACTION_TWO_CARS_MESSAGE, car, other_car);
    }
    if (two_cars_view_on == 0) {
        return;
    }
    if (page_draw != (int)draw_two_cars_page && windows[0].page_draw != (int)draw_two_cars_page) {
        return;
    }
    two_cars_messages[two_cars_message_count].kind = message;
    two_cars_messages[two_cars_message_count].car = car;
    two_cars_messages[two_cars_message_count].other_car = other_car;
    two_cars_messages[two_cars_message_count].tick = race_ticks;
    two_cars_message_count++;
    if (car > 2 && cars[car].position != 0) {
    }
    if (network.mode != 0 && network.player != 0) {
    } else {
        draw_two_cars_panel(0xffff, 1);
    }
    show_two_cars_message();
}
