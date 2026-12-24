/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044f520.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int page_flags;
extern int (*page_handler)();
extern unsigned int page_event;
extern unsigned int window_handle;
extern unsigned int pressed_key;
extern unsigned int active_control;
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
int start_control_repeat(void);
int edit_page_text_field(int control);

void page_mouse_down(void)
{
    int selected;

    page_flags = page_flags | 4;
    if (((pressed_key == 0) && (active_control == 9999)) ||
        ((active_control != 9999 && (page_controls[active_control].type == 10)))) {
        active_control = control_under_mouse();
        if (active_control != 9999) {
            if ((page_controls[active_control].type == 4) ||
                (page_controls[active_control].type == 0xb)) {
                (*page_handler)();
                active_control = 9999;
            }
            else if (page_controls[active_control].type == 3) {
                if ((page_controls[active_control].pressed_picture & 0x400) == 0x400) {
                    selected = active_control;
                    active_control = 0xfffffffe;
                    (*page_handler)();
                    active_control = selected;
                }
                edit_page_text_field(active_control);
            }
            else if ((page_controls[active_control].type == 9) ||
                (page_controls[active_control].type == 10)) {
                page_event = 5;
                page_flags = page_flags | 1;
                (*page_handler)();
                page_flags = page_flags & 0xfffffffe;
            }
            else {
                draw_control(active_control, 0x40);
                if ((page_controls[active_control].type == 8) ||
                    (page_controls[active_control].type == 0x10)) {
                    start_control_repeat();
                }
            }
        }
        if (active_control != 9999) {
            SetCapture(window_handle);
        }
    }
}
