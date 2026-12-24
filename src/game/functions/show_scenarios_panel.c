/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00446900.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned int page_choice_1;
extern int panel_y;
extern unsigned char text_buffer[];
extern int panel_x;
extern int app_instance;
extern int panel_flags;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_hotspot_key(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int key);
int show_panel(unsigned char flags);
int draw_scenarios_panel(void);
int scenarios_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_scenarios_panel(void)
{

    int h;

    h = 0;
    page_choice_1 = 0;
    open_panel(load_text(0x1266), 0x1e0, 0x120, 0, draw_scenarios_panel, scenarios_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; h < 5; h = h + 1) {
        add_panel_hotspot_key(0, 0x14, h * 0x23 + 0x37, 0xa0, 0x20, h + 0x31);
    }
    add_panel_hotspot_key(10, 0, 0, 1, 1, 0x4009);
    show_panel(0);
}
