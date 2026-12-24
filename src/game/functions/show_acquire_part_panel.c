/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00462e80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "window.h"
#include "control.h"
#include "team.h"

extern unsigned char first_listed_component;
extern unsigned char listed_components;
extern unsigned char acquire_kind;
extern unsigned int page_draw;
extern unsigned int page_choice_1;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_control_count;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int disable_control(int control);
int draw_internals_page(void);
int draw_externals_page(void);
int draw_acquire_part_panel(void);
int acquire_part_panel_action(void);

void show_acquire_part_panel(void)
{
    int this_count;
    int p = 0;
    unsigned int the_key[16] = {
        0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x71, 0x77, 0x65, 0x72, 0x74, 0x79, 0x75, 0x69
    };

    page_choice_3 = 0xffffffff;
    if (page_draw == draw_internals_page) {
        first_listed_component = 0;
        listed_components = 8;
    }
    else if (page_draw == draw_externals_page) {
        first_listed_component = 0xb;
        listed_components = 8;
    }
    else {
        first_listed_component = 0x13;
        listed_components = 9;
    }
    if (acquire_kind == 2) {
        open_panel(load_text(0x2431), 0x140, 0x180, 0, draw_acquire_part_panel, acquire_part_panel_action);
    }
    else {
        open_panel(load_text(0x242c), 0x140, 0x180, 0, draw_acquire_part_panel, acquire_part_panel_action);
    }
    panel_y = panel_y - 8;
    add_panel_buttons(1);
    add_panel_control(0, load_text(0x12f4), 0, 0, 2, 0x79, 1, 0, 0x5000);
    disable_control(panel_control_count - 1);
    this_count = 0;
    for (; p < (int)(unsigned int)listed_components; p = p + 1) {
        if ((((first_listed_component != 0x13) || (teams[page_choice_1].line_progress[p] != 0)) &&
            ((unsigned int)first_listed_component + p != 0x12)) && ((unsigned int)first_listed_component + p != 0x10)) {
            add_panel_hotspot((unsigned int)first_listed_component + p, 0x10, this_count * 0x12 + 0x32, panel_width - 0x20,
                0x12);
            panel_controls[panel_control_count - 1].key = the_key[this_count];
            this_count = this_count + 1;
        }
    }
    show_panel(0);
}
