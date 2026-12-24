/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044fe20.

#include "control.h"

extern int control_count;
int draw_control(int control, unsigned int flags);
int disable_control(int control);

void dim_control(int control, int redraw)
{
    if ((control >= 0) && (control < control_count)) {
        disable_control(control);
        page_controls[control].flags = page_controls[control].flags | 2;
        if (redraw != 0) {
            draw_control(control, 0);
        }
        else {
            draw_control(control, 4);
        }
    }
}
