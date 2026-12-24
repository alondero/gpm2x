/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00473090.

#include "control.h"

extern char ui_mode;

void set_controls_on(int first, int last, unsigned int on, int style)
{
    int this_control;
    int the_width;

    this_control = first;
    the_width = 0x59;
    switch (style) {
    case 0:
        the_width = 0x59;
        break;
    case 1:
        the_width = 0xb;
        break;
    case 2:
        the_width = 1;
        break;
    }
    if (ui_mode == 10) {
        for (; this_control <= last; this_control++) {
            panel_controls[this_control].picture = ((on < 1) ? 0 : 2) + the_width;
            panel_controls[this_control].pressed_picture = panel_controls[this_control].picture - 1;
        }
    }
    else {
        for (; this_control <= last; this_control++) {
            page_controls[this_control].picture = ((on < 1) ? 0 : 2) + the_width;
            page_controls[this_control].pressed_picture = page_controls[this_control].picture - 1;
        }
    }
}
