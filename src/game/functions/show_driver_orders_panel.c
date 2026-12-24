/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051e1a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "car.h"

extern int orders_before;
extern short focus_car;
extern short page_context;
extern unsigned char session_type;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control_count;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int disable_control(int control);
int stop_race_clock(void);
int store_window(int window, unsigned int handle);
int draw_driver_orders_panel(void);
int driver_orders_panel_action(void);
int disable_race_menus(void);
int hide_race_windows(void);

void show_driver_orders_panel(void)
{
    int the_id;

    the_id = 0x2135;
    if ((8 <= cars[focus_car].status) ||
        ((session_type == 5) && (cars[focus_car].state == CAR_OUT))) {
        show_message(main_window, load_text(0x3b70), load_title(0x2404), 0);
    }
    else {
        orders_before = (unsigned int)cars[focus_car].orders;
        stop_race_clock();
        disable_race_menus();
        hide_race_windows();
        open_panel(load_text(0x2340), 0x1e0, 0x140, 0, draw_driver_orders_panel, driver_orders_panel_action);
        add_panel_buttons(1);
        add_panel_control(0, "", 0x1a8, 0xf6, 1, 0x70, 0,
            ((((unsigned int)cars[focus_car].flags) & 0x200) < 1 ? 2 : 0) + 0xb,
            0x8000);
        add_panel_control(3, load_text(0x2342), 0, 0xae, 6, 99, 1, 0, 0x800);
        add_panel_control(3, load_text(the_id++), 0, 0x3c, 6, 0x62, 1, 0, 0x400);
        add_panel_control(3, load_text(the_id++), 0, 0x62, 6, 0x61, 1, 0, 0x400);
        add_panel_control(3, load_text(the_id++), 0, 0x88, 6, 0x74, 7, 0, 0x400);
        add_panel_control(3, load_text(the_id++), 0, 0xae, 6, 0x64, 1, 0, 0x400);
        add_panel_control(3, load_text(the_id++), 0, 0xd4, 6, 0x65, 1, 0, 0x400);
        add_panel_control(3, load_text(the_id++), 0, 0x3c, 6, 0x6d, 1, 0, 0x800);
        add_panel_control(3, load_text(the_id++), 0, 0x62, 6, 0x71, 7, 0, 0x800);
        add_panel_control(3, load_text(the_id++), 0, 0x88, 6, 0x6e, 6, 0, 0x800);
        add_panel_control(3, load_text(the_id++), 0, 0xd4, 6, 0x74, 1, 0, 0x800);
        if ((session_type != 5) || (page_context == 5)) {
            disable_control(panel_control_count - 1);
        }
        show_panel(0);
        store_window(0, main_window);
    }
}
