/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00464f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned int staff_time_line;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int add_panel_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_staff_time_panel(void);
int staff_time_panel_action(void);

void show_staff_time_panel(int line)
{
    staff_time_line = line;
    if (staff_time_line == 0) {
        open_panel(load_text(0x26ca), 0x140, 0x8c, 0, draw_staff_time_panel, staff_time_panel_action);
    }
    else if (staff_time_line == 2) {
        open_panel(load_text(0x222f), 0x140, 0x8c, 0, draw_staff_time_panel, staff_time_panel_action);
    }
    else if (staff_time_line == 1) {
        open_panel(load_text(0x2775), 0x140, 0x8c, 0, draw_staff_time_panel, staff_time_panel_action);
    }
    add_panel_buttons(1);
    add_panel_press_hotspot(0, 0xf, 0x46, 0x6e, 0x14);
    add_panel_control(0, "", 0xaa, 0x46, 0, 0x3d, 0, 0, 8);
    add_panel_control(0, "", 0x96, 0x46, 0, 0x2d, 0, 0, 0x10);
    show_panel(0);
}
