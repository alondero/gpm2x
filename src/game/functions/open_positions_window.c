/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f7480.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "text.h"
#include "window_place.h"
#include "race_action.h"

extern unsigned char text_buffer[];
extern unsigned int app_instance;
int no_key_action(void);
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);
int save_screen(void);
int show_page(unsigned int flags);
int draw_positions_window(void);
unsigned int open_window(int kind, unsigned int place, char *title, unsigned int flags, unsigned int draw, unsigned int handler, unsigned int key_handler);
int send_race_action(unsigned int must_be_kept, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);

void open_positions_window(void)
{
    struct place place;

    place.x = 0x80000000;
    place.y = 0x80000000;
    place.width = 0x13a;
    place.height = 0xe2;
    if (open_window(5, &place, load_text(0x25f1), 0x24, draw_positions_window, no_key_action, 0) != 0) {
        send_race_action(0, 0, ACTION_WATCH_LAP_TIMES, 3, network.player);
        load_page_picture("racepan.pcx", 0, 0, 0x280, 0x1cc, 0x14);
        save_screen();
        show_page(0);
    }
}
