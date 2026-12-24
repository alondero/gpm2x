/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00446550.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char team_to_select;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_width;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int next_human_team(int team);
int draw_select_team_panel(void);
int select_team_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_select_team_panel(void)
{

    int h;

    h = 0;
    team_to_select = next_human_team(0);
    open_panel(load_text(0x1260), 0x120, 0x140, 0, draw_select_team_panel, select_team_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; h < 0xd; h = h + 1) {
        add_panel_hotspot(0, 0x11, h * 0x10 + 0x20, panel_width - 0x22, 0x10);
    }
    show_panel(0);
}
