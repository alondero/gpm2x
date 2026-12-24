/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f6880.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "text.h"
#include "race_action.h"

extern unsigned char text_buffer[];
extern unsigned int app_instance;
int no_key_action(void);
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);
int save_screen(void);
int show_page(unsigned int flags);
int draw_race_name_bar(void);
int draw_zone_strip(void);
int draw_telemetry_window(void);
int draw_course_window(void);
int draw_course(void);
unsigned int open_window(int kind, unsigned int place, char *title, unsigned int flags, unsigned int draw, unsigned int handler, unsigned int key_handler);
int send_race_action(unsigned int must_be_kept, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);

void open_telemetry_windows(void)
{
    int the_first[4] = {0x80000000, 0x80000000, 0x13a, 0xe2};
    int this_second[4] = {0x80000000, 0x80000000, 0x13a, 0xe2};

    if (open_window(3, the_first, load_text(0x25ef), 0x24, draw_telemetry_window, no_key_action, 0) != 0) {
        send_race_action(0, 0, ACTION_WATCH_LAP_TIMES, 1, network.player);
        load_page_picture("racepan2.pcx", 0, 0, 0x280, 0x1cc, 0x14);
        draw_zone_strip();
        save_screen();
        show_page(0);
    }
    if (open_window(7, this_second, load_text(0x25f0), 0x24, draw_course_window, no_key_action, 0) != 0) {
        send_race_action(0, 0, ACTION_WATCH_LAP_TIMES, 5, network.player);
        load_page_picture("racepan2.pcx", 0, 0, 0x280, 0x1cc, 0x14);
        draw_race_name_bar();
        draw_course();
        save_screen();
        show_page(0);
    }
}
