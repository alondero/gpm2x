/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044fe90.

#include "control.h"

void draw_control();

void undim_control(int control, int redraw)
{
    page_controls[control].flags &= -4;
    if (redraw != 0) {
        draw_control(control, 0);
    } else {
        draw_control(control, 4);
    }
}
