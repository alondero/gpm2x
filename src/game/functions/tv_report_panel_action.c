/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00518200.

#include "network_state.h"

extern unsigned char tv_report_is_closing;
extern unsigned char tv_report;
extern int current_music;
void wait_for_network();
void enable_race_menus();
void release_race_buttons();
void show_windows();
void clear_tv_events();
void activate_window();
void close_panel();
void refresh_weather_button();
void play_silence();
void restore_colours_after_report();
void load_backdrop();
void restore_screen();
void show_page();
void play_race_tune();
void resume_race_clock();
void set_cursor();

void tv_report_panel_action(void)
{
    if (tv_report_is_closing != 0) {
        return;
    }
    tv_report_is_closing = 1;
    if (network.mode != 0) {
        wait_for_network(0x1388);
    }
    tv_report_is_closing = 0;
    enable_race_menus();
    release_race_buttons();
    show_windows();
    clear_tv_events();
    activate_window(0);
    if (tv_report == 0x14) {
        close_panel(0);
        refresh_weather_button(1);
    } else if (tv_report >= 1 && tv_report <= 0xa) {
        play_silence();
        restore_colours_after_report(1);
        load_backdrop("dumrace.pcx", 0x104);
        close_panel(4);
        restore_screen();
        current_music = 0;
        show_page(0);
        play_race_tune();
    }
    show_windows();
    resume_race_clock();
    set_cursor(0x7f00);
}
