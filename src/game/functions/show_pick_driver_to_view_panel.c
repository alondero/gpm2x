/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00416830.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned char page_subject_before;
extern unsigned char text_buffer[];
extern unsigned char page_subject;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned int panel_width;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int show_panel(unsigned char flags);
int draw_pick_driver_to_view_panel(void);
int pick_driver_to_view_panel_action(void);

void show_pick_driver_to_view_panel(void)
{
    int this_count;
    int this_team;
    int dead_a;

    this_team = 0;
    this_count = 0;
    dead_a = scratch_buffer;
    page_subject_before = (unsigned char)page_subject;
    open_panel(load_text(0x1914), 0, 0, 1, draw_pick_driver_to_view_panel, pick_driver_to_view_panel_action);
    add_panel_buttons(2);
    for (; this_team < 0xd; this_team = this_team + 1) {
        if (teams[this_team].control != 2) {
            add_panel_area(this_team, panel_x + 0x10, this_count * 0x10 + 0x60,
                panel_width + panel_x - 0x10, this_count * 0x10 + 0x71);
            this_count = this_count + 1;
        }
    }
    show_panel(0);
}
