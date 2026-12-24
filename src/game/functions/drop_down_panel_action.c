/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00449010.

#include "control.h"

extern unsigned int page_flags;
extern int page_event;
extern unsigned char drop_down_was_pressed;
extern int (*menu_chosen_call)(char, char);
extern unsigned char drop_down_is_from_icon;
extern unsigned char menu_row;
extern unsigned short menu_left;
extern unsigned short menu_top;
extern unsigned char drop_down_menu;
extern unsigned char panel_pictures;
extern char ui_mode;
extern unsigned int panel_flags;
extern int panel_control;
extern unsigned int panel_event;
extern unsigned short drop_down_menu_lines[];
extern int active_control;
int close_panel(int flags);
int panel_control_under_mouse(void);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int draw_drop_down_panel(void);
int show_area(int x, int y, int width, int height);

void drop_down_panel_action(void)
{
    int is_closing;

    if (event_is(1)) {
        panel_control = panel_control_under_mouse();
        if (panel_control < (int)(unsigned int)drop_down_menu_lines[(unsigned int)drop_down_menu]) {
            if (ui_mode == '\n') {
                menu_row = panel_controls[panel_control].value;
            }
            else {
                menu_row = page_controls[active_control].value;
            }
            if (event_is(5)) {
                drop_down_was_pressed = 1;
            }
        }
        else {
            menu_row = 0xff;
            if (drop_down_was_pressed != 0) {
                is_closing = 1;
            }
        }
    }
    else {
        if (event_is(3)) {
            menu_row = 0xff;
        }
    }
    if (flag_is_set(4) != 0) {
        drop_down_was_pressed = 1;
    }
    if ((event_is(4)) && (drop_down_was_pressed != 0)) {
        is_closing = 1;
    }
    draw_drop_down_panel();
    show_area(menu_left, menu_top, panel_controls[0].right - (unsigned int)menu_left,
        (unsigned int)drop_down_menu_lines[(unsigned int)drop_down_menu] << 4);
    if ((flag_is_set(4) == 0) && (is_closing == 1)) {
        close_panel(0);
        if (drop_down_is_from_icon != 0) {
            draw_shadowed_picture(0x16, menu_left, menu_top - 0x1c, 0x20, 0x20, &panel_pictures);
            show_area(menu_left, menu_top - 0x1c, 0x20, 0x20);
        }
        (*menu_chosen_call)(menu_row, drop_down_menu);
    }
}
