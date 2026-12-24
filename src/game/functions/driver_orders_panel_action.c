/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051e7c0.

#include "network_state.h"
#include "text.h"
#include "car.h"
#include "driver.h"
#include "race_action.h"

extern int orders_before;
extern short focus_car;
extern short page_context;
extern short two_cars_view_on;
extern char session_started;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int show_panel();
extern int draw_panel_control();
extern int close_panel();
extern int show_message();
extern int toggle_control();
extern int update_race_panel();
extern int resume_race_clock();
extern int start_race_clock();
extern int stop_race_clock();
extern int play_commentary();
extern int activate_window();
extern int set_race_slider();
extern int add_driver_message();
extern int enable_race_menus();
extern int show_race_windows();
extern int draw_two_cars_panel();
extern int send_race_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();

void driver_orders_panel_action(void)
{
    int quickness;
    int control_2;

    control_2 = panel_control;
    activate_window(0);
    switch (control_2) {
    case 0:
        close_panel(0);
        show_race_windows();
        enable_race_menus();
        if (cars[focus_car].orders != orders_before) {
            switch (cars[focus_car].orders) {
            case 5:
                set_race_slider(0, 2);
                set_race_slider(1, 2);
                set_race_slider(2, 2);
                if (rand() * 0x64 / 0x7fff == 0) {
                    play_commentary(0x3d, 0, 6, drivers[cars[focus_car].driver].id, 0, 0, 0);
                }
                break;
            case 8:
                set_race_slider(0, 0x17);
                set_race_slider(1, 0x17);
                set_race_slider(2, 0x17);
                if (rand() * 0x64 / 0x7fff == 0) {
                    play_commentary(0x3d, 0, 9, drivers[cars[focus_car].driver].id, 0, 0, 0);
                }
                break;
            case 7:
                quickness = drivers[cars[focus_car].driver].experience < drivers[cars[focus_car].driver].quickness ? drivers[cars[focus_car].driver].experience : drivers[cars[focus_car].driver].quickness;
                quickness = quickness * 3;
                quickness += 0x17;
                set_race_slider(0, quickness);
                set_race_slider(1, quickness);
                set_race_slider(2, quickness);
                if (rand() * 0x64 / 0x7fff == 0) {
                    play_commentary(0x3d, 0, 9, drivers[cars[focus_car].driver].id, 0, 0, 0);
                }
                break;
            default:
                break;
            }
        }
        if (network.mode != 0 && network.player != 0) {
            send_race_action(0, focus_car, ACTION_ORDERS, cars[focus_car].orders, 0);
        }
        if (page_context != 5) {
            if (session_started == 1) {
                resume_race_clock();
            }
            switch (cars[focus_car].orders) {
            case 5:
            case 7:
            case 8:
                if (two_cars_view_on != 0) {
                    draw_two_cars_panel(1, 1);
                    start_race_clock();
                }
                else {
                    update_race_panel(1, 1);
                }
                break;
            }
        }
        return;
    case 1:
        toggle_control(panel_control, 1);
        cars[focus_car].flags = cars[focus_car].flags ^ 0x200;
        draw_panel_control(panel_control, 0);
        return;
    case 0xb:
        stop_race_clock();
        if (show_message(main_window, load_text(0x2304), load_title(0x1bfb), 0x34) == 6) {
            cars[focus_car].pit_request = 2;
            add_driver_message(7);
            if (network.mode != 0 && network.player != 0) {
                send_race_action(0, focus_car, ACTION_PIT_REQUEST, cars[focus_car].pit_request, 0);
            }
        }
        return;
    default:
        cars[focus_car].orders = panel_control - 2;
        show_panel(0);
        return;
    }
}
