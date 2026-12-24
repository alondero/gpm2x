/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00448b50.

#include "control.h"

extern char drop_down_was_pressed;
extern int menu_chosen_call;
extern unsigned char drop_down_is_from_icon;
extern char menu_row;
extern unsigned short menu_left;
extern short menu_top;
extern char toolbar_menu_was_entered;
extern char drop_down_menu;
extern char panel_pictures;
extern char ui_mode;
extern int panel_flags;
extern int panel_control;
extern unsigned short drop_down_menu_lines[];
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int show_panel(unsigned char flags);
int close_panel(unsigned char flags);
int add_panel_drag_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int draw_drop_down_panel(void);
int drop_down_panel_action(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void show_drop_down_panel(int control, unsigned char menu, unsigned int chosen_call)
{
    int i;
    int the_width;
    int line;
    int j;
    int the_dead;

    line = 0;
    i = page_controls[control].left;
    j = page_controls[control].top;
    the_width = page_controls[control].right - i;
    drop_down_is_from_icon = 0;
    if (ui_mode == '\n') {
        i = panel_controls[control].left;
        j = panel_controls[control].top;
        the_width = panel_controls[control].right - i;
        if (panel_controls[control].bottom - panel_controls[control].top == 0x20) {
            drop_down_is_from_icon = 1;
        }
        close_panel(4);
    }
    else if (page_controls[control].bottom - page_controls[control].top ==
        0x20) {
        drop_down_is_from_icon = 1;
    }
    drop_down_menu = menu;
    menu_row = 0xff;
    the_dead = 0x12f0;
    toolbar_menu_was_entered = 1;
    drop_down_was_pressed = 0;
    menu_chosen_call = chosen_call;
    if (drop_down_is_from_icon == 1) {
        draw_shadowed_picture(0x15, i, j, 0x20, 0x20, &panel_pictures);
        show_area(i, j, 0x20, 0x20);
    }
    open_panel("", 0, 0, 1, draw_drop_down_panel, drop_down_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_flags = panel_flags | 0x20;
    panel_flags = panel_flags | 4;
    menu_left = (unsigned short)i;
    if (drop_down_is_from_icon == 1) {
        menu_top = (short)0x1c + j;
        j = j - 4;
    }
    else {
        menu_top = (short)(j + 0x14);
        j = j - 0xc;
    }
    for (; line < (int)(unsigned int)drop_down_menu_lines[(unsigned int)menu];
        line = line + 1) {
        add_panel_drag_hotspot(line, menu_left - 0x10, j, the_width, 0x10);
        j = j + 0x10;
    }
    add_panel_drag_hotspot(0xffffffff, 0, 0, 0x280, 0x1cc);
    show_panel(0);
    panel_control = (unsigned int)drop_down_menu_lines[(unsigned int)menu];
}
