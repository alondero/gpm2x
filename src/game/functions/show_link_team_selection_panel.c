/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044c2b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "text.h"
#include "team.h"

extern int notice_window;
extern int page_choice_1;
extern unsigned char chosen_link_team;
extern int panel_y;
extern unsigned char text_buffer[];
extern int panel_x;
extern int main_window;
extern int app_instance;
extern int panel_width;
extern int panel_control_count;
extern int panel_flags;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int add_customise_buttons(unsigned char buttons);
int draw_link_team_selection_panel(void);
int link_team_selection_panel_action(void);
int disable_control(int control);
int store_window(int window, unsigned int handle);

void show_link_team_selection_panel(void)
{
    int value_2;

    value_2 = 0;
    chosen_link_team = 0xff;
    page_choice_1 = network.player;
    teams[0].control = 0;
    open_panel(load_text(0x1ac3), 0x158, 0x140, 0, draw_link_team_selection_panel, link_team_selection_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    add_panel_control(0, load_text(0x3b23), 0x19, 0x10e, 4, 0x6c, 1, 0, 0);
    if (network.player != 0) {
        disable_control(panel_control_count - 1);
    }
    for (value_2 = 0; value_2 < 0xd; value_2 = value_2 + 1) {
        add_panel_hotspot(value_2, 0x12, value_2 * 0x11 + 0x1e, panel_width - 0x24, 0x10);
    }
    show_panel(0);
    store_window(0, main_window);
    BringWindowToTop(main_window);
    if (notice_window != (HWND)0x0) {
        BringWindowToTop(notice_window);
    }
}
