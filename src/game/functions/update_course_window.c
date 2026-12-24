/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f6bb0.

#include "network_state.h"
#include "window.h"
#include "race_action.h"

extern short race_view_on;
extern unsigned char session_type;
extern int current_window;
extern int draw_race_name_bar();
extern int find_window();
extern int redraw_whole_window();
extern int draw_car_on_course();
extern int push_window();
extern int pop_window();
extern int send_race_action();

void update_course_window(int car, int redraw)
{
    int countdown;
    int the_window;

    the_window = find_window(7);
    countdown = 4;
    if (the_window != -1) {
        push_window(the_window);
        if (windows[current_window].in_use != 0 && windows[current_window].handle != 0) {
            draw_car_on_course(car, redraw, 1);
            if (redraw == 0) {
                draw_race_name_bar();
                redraw_whole_window();
            }
        }
        pop_window();
    }
    if (network.mode != 0 && network.mode == 2 && network.player == 0 && (race_view_on != 0 || session_type == 5)) {
        if (countdown-- == 0) {
            countdown = 4;
            send_race_action(0, car, ACTION_SPEED_SAMPLE, 0, 0);
        }
    }
}
