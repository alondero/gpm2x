/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00413280.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern short page_context;
extern char text_buffer[];
extern short player_team;
extern int page_subject;
extern int app_instance;
extern int control_count;
int no_key_action(void);
int ignore_key(void);
int draw_team_drivers_page(void);
int team_drivers_page_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);

void show_team_drivers_page(void)
{

    if (page_context == 10) {
        open_page(draw_team_drivers_page, team_drivers_page_action, no_key_action);
    }
    else {
        open_page(draw_team_drivers_page, team_drivers_page_action, ignore_key);
    }
    add_control(0, load_text(0x18e2), 0x154, 0x1a9, 3, 0x6e, 1, 0, 0);
    add_control(0, load_text(0x18e3), 0x1c2, 0x1a9, 3, 0x6c, 1, 0, 0);
    add_control(0, load_text(0x12f0), 0x230, 0x1a9, 2, 0x6f, 1, 0, 0);
    add_control(0, load_text(0xcb), 5, 0x183, 3, 0x31, 0, 0, 0);
    add_control(0, load_text(0xcb), 0xdd, 0x183, 3, 0x32, 0, 0, 0);
    add_control(0, load_text(0xcb), 0x1b0, 0x183, 3, 0x33, 0, 0, 0);
    if (player_team != page_subject) {
        disable_control(control_count - 3);
        disable_control(control_count - 2);
        disable_control(control_count - 1);
    }
    show_page(0);
}
