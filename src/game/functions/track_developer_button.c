/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d3660.

#include "control.h"

extern int page_flags;
extern int page_event;
extern char ui_mode;
extern int scratch_buffer;
extern int panel_flags;
extern int panel_event;
extern int developer_button_is_held;
extern int draw_picture();
extern int show_main_page();
extern int show_area();

void track_developer_button(int is_over)
{
    if (flag_is_set(1) && is_over == 1) {
        developer_button_is_held = 1;
    }
    if (developer_button_is_held != 0) {
        if (is_over == 1 && flag_is_set(4) && (event_is(1) || event_is(2) || flag_is_set(1))) {
            draw_picture(1, 0x209, 0x181, 0x2a, 0x26, scratch_buffer);
        }
        else {
            draw_picture(0, 0x209, 0x181, 0x2a, 0x26, scratch_buffer);
        }
        show_area(0x209, 0x181, 0x2a, 0x26);
        if (!flag_is_set(4)) {
            developer_button_is_held = 0;
            if (is_over == 1) {
                show_main_page();
            }
        }
    }
}
