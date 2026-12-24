/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00528c80.

#include "network_state.h"

extern int race_list_owner;
extern unsigned char race_page_open;
extern int control_pictures;
extern int page_button_pictures;
extern int control_count;
void lower_windows_count();
void load_backdrop();
void no_key_action();
void car_data_page_action();
void draw_car_data_page();
void open_page(int draw, int handler, int key_handler);
void add_control();
void disable_control(int control);
void show_page(int flags);

void show_car_data_page()
{
    lower_windows_count();
    race_page_open = 0;
    control_pictures = page_button_pictures;
    load_backdrop("dumgame.pcx", 4);
    open_page((int)draw_car_data_page, (int)car_data_page_action, (int)no_key_action);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (network.mode != 0 && race_list_owner != 0xc8 && network.player != race_list_owner) {
        disable_control(control_count - 1);
    }
    show_page(0);
}
