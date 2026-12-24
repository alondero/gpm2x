/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00419220.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern int panel_x;
extern int app_instance;
extern int panel_flags;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_choose_seat_panel(void);
int choose_seat_panel_action(void);

void show_choose_seat_panel(void)
{

    int the_value;

    the_value = 0;
    open_panel("", 0xb1, 100, 0, draw_choose_seat_panel, choose_seat_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_y = 0x61;
    panel_x = panel_y;
    add_panel_control(0, load_text(0x12f1), 0x5a, 0x41, 2, 99, 1, 0, 0);
    for (; the_value < 3; the_value = the_value + 1) {
        add_panel_hotspot(the_value, 8, the_value * 0x10 + 5, 0x8c, 0x10);
    }
    show_panel(0);
}
