/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f7d0.

#include "control.h"

extern int mouse_x;
extern int mouse_y;
extern int pressed_key;
extern int active_control;
extern int last_text_field;
int edit_page_text_field(int control);

void next_page_text_field(int first, int last)
{
    unsigned int old_mouse_x;
    unsigned int old_mouse_y;

    old_mouse_x = mouse_x;
    old_mouse_y = mouse_y;
    if (last + 1 == last_text_field) {
        last_text_field = first;
    }
    while ((page_controls[last_text_field].flags & 1) == 1) {
        last_text_field = last_text_field + 1;
        if (last + 1 == last_text_field) {
            last_text_field = first;
        }
    }
    active_control = last_text_field;
    mouse_x = page_controls[last_text_field].left + 2;
    mouse_y = page_controls[last_text_field].top + 2;
    edit_page_text_field(last_text_field);
    mouse_x = old_mouse_x;
    mouse_y = old_mouse_y;
    active_control = 9999;
    pressed_key = 0;
}
