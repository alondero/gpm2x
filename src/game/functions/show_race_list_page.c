/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005191d0.

#include "network_state.h"

extern unsigned char race_page_open;
extern int page_button_pictures;
extern int control_pictures;
extern int page_choice_1;
extern int race_list_owner;
extern int control_count;
extern int main_window;
int palette_is_black();
void hide_and_fade();
int no_key_action();
void stop_waiting_cursor();
void stop_movie();
void lower_windows_count();
void show_live_results_page();
void show_tv_coverage_page();
void load_lap_times_page();
void open_page();
int race_list_page_action();
int draw_race_list_page();
void add_control();
void disable_control();
void show_page();
void store_window();

void show_race_list_page(void)
{
    if (palette_is_black() != 0) {
        hide_and_fade((int)no_key_action, 0);
    }
    stop_waiting_cursor();
    stop_movie(0);
    lower_windows_count();
    race_page_open = 0;
    control_pictures = page_button_pictures;
    switch (page_choice_1) {
    case 2:
    case 12:
        show_live_results_page(page_choice_1);
        break;
    case 10:
        show_tv_coverage_page();
        break;
    case 4:
        load_lap_times_page();
        break;
    default:
        open_page((int)draw_race_list_page, (int)race_list_page_action, (int)no_key_action);
        add_control(2, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        if (network.mode != 0 && race_list_owner != 0xc8 && network.player != race_list_owner) {
            disable_control(control_count - 1);
        }
        show_page(0);
        break;
    }
    store_window(0, main_window);
}
