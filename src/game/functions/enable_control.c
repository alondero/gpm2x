/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00450270.

#include "control.h"

extern char ui_mode;
int draw_panel_control(int control, unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);

void enable_control(int control, int redraw)
{
    int height;
    int the_top;
    int left;
    int width_9;

    left = page_controls[control].left;
    the_top = page_controls[control].top;
    width_9 = page_controls[control].right - left;
    height = page_controls[control].bottom - the_top;
    if (ui_mode == '\n') {
        left = panel_controls[control].left;
        the_top = panel_controls[control].top;
        width_9 = panel_controls[control].right - left;
        height = panel_controls[control].bottom - the_top;
        panel_controls[control].flags =
            panel_controls[control].flags & 0xfffffffe;
        draw_panel_control(control, 4);
    }
    else {
        page_controls[control].flags =
            page_controls[control].flags & 0xfffffffe;
        draw_control(control, 4);
    }
    if (redraw != 0) {
        show_area(left, the_top, width_9, height + 2);
    }
}
