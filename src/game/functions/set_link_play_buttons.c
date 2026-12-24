/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044b490.

#include "control.h"

extern unsigned int page_choice_1;
int draw_panel_control(int control, unsigned char flags);
int disable_control(int control);
int enable_control(int control, int redraw);
int restore_control_area(int control, int redraw);

void set_link_play_buttons(int redraw)
{
    int control;

    control = 0;
    if (page_choice_1 == 2) {
        panel_controls[0].picture = 1;
        panel_controls[1].picture = 7;
        panel_controls[2].picture = 7;
        panel_controls[0].key = 0x400d;
        panel_controls[1].key = 0x401b;
        disable_control(2);
    }
    else {
        panel_controls[0].picture = 7;
        panel_controls[1].picture = 3;
        panel_controls[2].picture = 5;
        panel_controls[0].key = 0x401b;
        panel_controls[1].key = 0x32;
        panel_controls[2].key = 0x31;
        enable_control(2, 0);
    }
    for (control = 0; control < 3; control = control + 1) {
        panel_controls[control].pressed_picture = panel_controls[control].picture - 1;
    }
    if (redraw != 0) {
        for (control = 0; control < 3; control = control + 1) {
            draw_panel_control(control, 0);
        }
        if (page_choice_1 == 2) {
            restore_control_area(2, redraw);
        }
    }
}
