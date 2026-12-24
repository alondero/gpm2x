/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00449390.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_flags;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int load_backdrop(char *name, unsigned int flags);
int draw_customise_drivers_panel(void);
int customise_drivers_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_customise_drivers_panel(void)
{
    int this_y1;
    int the_y2;
    int this_dead;
    int g;
    int y3_3;

    g = 0x40;
    this_dead = g + 0xd2;
    this_y1 = 0xb4;
    the_y2 = 0x140;
    y3_3 = 0x1cc;
    page_choice_2 = 0;
    page_choice_3 = 0;
    load_backdrop("custom.pcx", 0x14);
    open_panel(load_text(0x242f), 0x260, 0x168, 0, draw_customise_drivers_panel, customise_drivers_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    panel_flags = panel_flags | 0x20;
    add_customise_buttons(1);
    add_panel_hotspot(1, this_y1 - panel_x, g, 0x88, 0xd0);
    add_panel_hotspot(1, the_y2 - panel_x, g, 0x88, 0xd0);
    add_panel_hotspot(2, y3_3 - panel_x, g, 0x88, 0xd0);
    show_panel(0);
}
