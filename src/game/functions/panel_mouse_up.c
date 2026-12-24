/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407030.

#include "control.h"

extern int (*panel_handler)();
extern unsigned int pressed_key;
extern unsigned int panel_flags;
extern unsigned int panel_control;
extern unsigned int panel_event;
int draw_panel_control(int control, unsigned char flags);
int panel_control_under_mouse(void);
int stop_page_key_timers(void);

void panel_mouse_up(void)
{
    panel_flags = panel_flags & 0xfffffffb;
    if ((pressed_key != 0) || (panel_control == 9999)) {
    }
    else {
        draw_panel_control(panel_control, 0);
        if ((panel_control_under_mouse() == panel_control) &&
            ((panel_controls[panel_control].type != 8 &&
            (panel_controls[panel_control].type != 0x10)))) {
            panel_event = 4;
            (*panel_handler)();
        }
        stop_page_key_timers();
        panel_control = 9999;
        panel_flags = panel_flags & 0xfd;
    }
}
