/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004070e0.

#include "control.h"

extern int (*panel_handler)();
extern int panel_control;
extern int panel_control_count;
extern int pressed_key;
extern int panel_flags;
extern int panel_event;
extern int drawn_panel_control_state;
int draw_panel_control(int control, unsigned char flags);
int panel_control_under_mouse(void);

void panel_mouse_move(void)
{
    int control;

    control = panel_control_under_mouse();
    if (((panel_control < panel_control_count) && (panel_controls[panel_control].type == 10)) &&
        (panel_control != control)) {
        panel_event = 3;
        (*panel_handler)();
        panel_control = 9999;
    }
    else if (((panel_control > panel_control_count) && (control < panel_control_count)) &&
        (((panel_flags & 0x10) == 0x10) && (panel_controls[control].type == 10))) {
        if ((panel_event == 3) || (panel_event == 0)) {
            panel_event = 1;
        }
        else {
            panel_event = 2;
        }
        panel_control = control;
        (*panel_handler)();
    }
    else {
        if (!(((pressed_key == 0) && (panel_control != 0x270f)) && (panel_control != -1))) {
        }
        else {
            if (panel_control == control) {
                if (panel_controls[panel_control].type == 9) {
                    panel_flags = panel_flags | 2;
                    panel_flags = panel_flags & 0xfe;
                    (*panel_handler)();
                }
                else if (drawn_panel_control_state != 0x40) {
                    drawn_panel_control_state = 0x40;
                    draw_panel_control(panel_control, drawn_panel_control_state);
                }
            }
            else if (drawn_panel_control_state != 0) {
                drawn_panel_control_state = 0;
                draw_panel_control(panel_control, drawn_panel_control_state);
            }
        }
    }
}
