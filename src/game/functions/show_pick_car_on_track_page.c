/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00484d80.

#include "network_state.h"
#include "car.h"

extern unsigned int race_list_owner;
extern unsigned char picking_car_on_track;
extern unsigned char race_page_open;
extern unsigned int main_window;
extern unsigned int control_count;
int no_key_action(void);
int save_screen(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int add_drag_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int disable_control(int control);
int update_race_panel(unsigned int mask, unsigned int now);
int draw_pick_car_on_track_page(void);
int pick_car_on_track_page_action(void);
int stop_race_clock(void);
int redraw_window(int window);
int find_window(int kind);
int store_window(int window, unsigned int handle);
int stop_waiting_cursor(void);
unsigned int car_is_running(int car);

void show_pick_car_on_track_page(void)
{
    int car;
    int x;

    race_page_open = 0;
    picking_car_on_track = 1;
    update_race_panel(0x40, 0);
    stop_race_clock();
    open_page(draw_pick_car_on_track_page, pick_car_on_track_page_action, no_key_action);
    add_hotspot(0, 0, 0x191, 0x280, 0x1cc);
    if (((network.mode != 0) && (race_list_owner != 200)) && (network.player != race_list_owner)) {
        disable_control(control_count - 1);
    }
    for (car = 0; car < 0x27; car = car + 1) {
        if (car_is_running(car) != 0) {
            x = (int)cars[car].x;
            if (x + 0x13 >= 0x280) {
                x = 0x26d;
            }
            add_drag_hotspot(car, x, (int)cars[car].y, 0x12, 0xd);
        }
    }
    show_page(0);
    save_screen();
    store_window(0, main_window);
    redraw_window(find_window(1));
    stop_waiting_cursor();
}
