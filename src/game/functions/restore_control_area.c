/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00451620.

#include "control.h"

extern char ui_mode;
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void restore_control_area(int control, int redraw)
{
    int the_width;
    int this_height;
    int the_top;
    int left;

    if (ui_mode == '\n') {
        left = panel_controls[control].left;
        the_top = panel_controls[control].top;
        the_width = panel_controls[control].refresh_right - left;
        this_height = panel_controls[control].bottom - the_top;
    }
    else {
        left = page_controls[control].left;
        the_top = page_controls[control].top;
        the_width = page_controls[control].refresh_right - left;
        this_height = page_controls[control].bottom - the_top;
    }
    restore_area(left, the_top, the_width, this_height);
    if (redraw != 0) {
        show_area(left, the_top, the_width, this_height);
    }
}
