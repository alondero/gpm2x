/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f700.

#include "control.h"

extern int mouse_x;
extern int mouse_y;
extern int panel_control;
extern int last_text_field;
int edit_panel_text_field(int control);

void next_panel_text_field(int first, int last)
{
    unsigned int old_mouse_x;
    unsigned int old_mouse_y;

    old_mouse_x = mouse_x;
    old_mouse_y = mouse_y;
    if (last + 1 == last_text_field) {
        last_text_field = first;
    }
    while ((panel_controls[last_text_field].flags & 1) == 1) {
        last_text_field = last_text_field + 1;
        if (last + 1 == last_text_field) {
            last_text_field = first;
        }
    }
    panel_control = last_text_field;
    mouse_x = panel_controls[last_text_field].left + 2;
    mouse_y = panel_controls[last_text_field].top + 2;
    edit_panel_text_field(last_text_field);
    mouse_x = old_mouse_x;
    mouse_y = old_mouse_y;
}
