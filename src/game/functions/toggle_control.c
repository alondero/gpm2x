/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00472f60.

#include "control.h"

extern char ui_mode;

void toggle_control(int control, int style)
{
    int picture_sum;
    picture_sum = 0xb4;
    switch (style) {
    case 0:
        picture_sum = 0xb4;
        break;
    case 1:
        picture_sum = 0x18;
        break;
    case 2:
        picture_sum = 4;
        break;
    }
    if (ui_mode == '\n') {
        panel_controls[control].picture = picture_sum - panel_controls[control].picture;
        panel_controls[control].pressed_picture = panel_controls[control].picture - 1;
    }
    else {
        page_controls[control].picture = picture_sum - page_controls[control].picture;
        page_controls[control].pressed_picture = page_controls[control].picture - 1;
    }
}
