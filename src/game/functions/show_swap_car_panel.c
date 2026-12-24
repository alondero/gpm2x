/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00469e30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern int app_instance;
extern unsigned int panel_width;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_swap_car_panel(void);
int swap_car_panel_action(void);

void show_swap_car_panel(void)
{

    open_panel(load_text(0x3ae1), 0x100, 0xd8, 0, draw_swap_car_panel, swap_car_panel_action);
    add_panel_control(0, load_text(0x12f0), 0, 0, 2, 0x6f, 1, 0, 0x4100);
    add_panel_hotspot(0, 0x11, 0x28, panel_width - 0x22, 0x10);
    add_panel_hotspot(0, 0x11, 0x3c, panel_width - 0x22, 0x10);
    add_panel_hotspot(0, 0x11, 0x50, panel_width - 0x22, 0x10);
    show_panel(0);
}
