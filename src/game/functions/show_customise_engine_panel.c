/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00440210.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "engine.h"
#include "staff.h"

extern int page_choice_2;
extern unsigned char mechanic_names;
extern unsigned char engine_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
extern unsigned char manufacturer_names;
extern int panel_y;
extern unsigned char text_buffer[];
extern int panel_x;
extern int app_instance;
extern int panel_width;
extern unsigned int panel_flags;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int show_panel(unsigned char flags);
int load_backdrop(char *name, unsigned int flags);
int draw_customise_engine_panel(void);
int customise_engine_panel_action(void);
int add_customise_buttons(unsigned char buttons);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
char * trim_name(char *name, char *trimmed);

void show_customise_engine_panel(int choice)
{
    char *the_first;
    int the_row;
    int count_8;
    int this_step;
    char *this_second;
    char this_text[32];
    int c;
    int text_x_4;
    int this_selected;

    this_step = 0x14;
    page_choice_2 = choice;
    load_backdrop("custom.pcx", 0x14);
    if (page_choice_2 != 5) {
        c = 0x19e;
        this_selected = 0;
        count_8 = 0xd;
    }
    else {
        c = 0;
        this_selected = 1;
        count_8 = 0x10;
    }
    open_panel(load_text(page_choice_2 + 0x11e3), 0x260, c, this_selected, (void *)draw_customise_engine_panel, (void *)customise_engine_panel_action);
    if (page_choice_2 != 5) {
        panel_width = panel_width - 0xa4;
    }
    else {
        panel_width = panel_width - 0x40;
    }
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    if (page_choice_2 != 5) {
        add_panel_area(0, panel_x + 0xc5, 0x50, panel_x + 300, count_8 * this_step + 0x4a);
    }
    for (the_row = 0; the_row < count_8; the_row = the_row + 1) {
        text_x_4 = 0xf;
        switch(page_choice_2) {
        case 1:
            the_first = &designer_names + designers[the_row].id * 0x14;
            break;
        case 2:
            the_first = &engineer_names + engineers[the_row].id * 0x14;
            break;
        case 3:
            the_first = &mechanic_names + mechanics[the_row].id * 0x14;
            break;
        case 4:
            the_first = &commercial_manager_names + commercial_managers[the_row].id * 0x14;
            break;
        case 5:
            the_first = &engine_names + engines[the_row].name * 0x14;
            this_second = &manufacturer_names + engines[the_row].manufacturer * 0x14;
            text_x_4 = 0xc;
        default:
            break;
        }
        trim_name(the_first, this_text);
        add_panel_text_field(0x14, this_step * the_row + 0x2c, 0xa5, this_step * the_row + 0x3e, 0, text_x_4, this_text, 8);
        if (page_choice_2 == 5) {
            trim_name(this_second, this_text);
            add_panel_text_field(200, this_step * the_row + 0x2c, 0x17c, this_step * the_row + 0x3e, 0, text_x_4, this_text, 8);
        }
    }
LOOP0_DONE:
    if (page_choice_2 == 5) {
        for (the_row = 0; the_row < count_8; the_row = the_row + 1) {
            add_panel_control(1, "", 0x19a, this_step * the_row + 0x2b, 2, 0x2d, 0xe, 0, 0x10);
            add_panel_control(2, "", 0x1fe, this_step * the_row + 0x2b, 2, 0x3d, 0xe, 0, 8);
        }
    LOOP1_DONE:
        ;
    }
    else {
        for (the_row = 0; the_row < count_8; the_row = the_row + 1) {
            add_panel_control(1, "", 0x136, this_step * the_row + 0x2b, 2, 0x2d, 0xe, 0, 0x10);
            add_panel_control(2, "", 0x19a, this_step * the_row + 0x2b, 2, 0x3d, 0xe, 0, 8);
        }
    }
LOOP2_DONE:
    show_panel(0);
}
