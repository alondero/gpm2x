/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044f6e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int page_flags;
extern int (*page_handler)();
extern unsigned int page_event;
extern unsigned int pressed_key;
extern unsigned int active_control;
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
int stop_page_key_timers(void);

void page_mouse_up(void)
{
    page_flags = page_flags & 0xfffffffb;
    ReleaseCapture();
    if ((pressed_key != 0) || (active_control == 9999)) {
    }
    else {
        draw_control(active_control, 0);
        if ((control_under_mouse() == active_control) &&
            (((page_controls[active_control].type != 8 &&
            (page_controls[active_control].type != 0x10)) ||
            (page_controls[active_control].type == 10)))) {
            page_event = 4;
            (*page_handler)();
        }
        stop_page_key_timers();
        active_control = 9999;
        page_flags = page_flags & 0xfd;
    }
}
