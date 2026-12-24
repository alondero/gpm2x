/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044ad40.

#include "control.h"

extern char ui_mode;
int draw_box(int x, int y, int width, int height, int style);

void frame_controls(int first, int last, unsigned int flags)
{
    int the_width;
    int k;
    int this_height;
    int n;

    if (ui_mode == '\n') {
        k = panel_controls[first].left - 2;
        n = panel_controls[first].top - 2;
        the_width = panel_controls[last].right - (panel_controls[first].left - 2);
        this_height = panel_controls[last].bottom - (panel_controls[first].top - 2);
    }
    else {
        k = page_controls[first].left - 2;
        n = page_controls[first].top - 2;
        the_width = page_controls[last].right -
            (page_controls[first].left - 2);
        this_height = page_controls[last].bottom -
            (page_controls[first].top - 2);
    }
    if ((flags & 2) != 0) {
        flags = flags & 0xfffffffd;
        if (ui_mode == '\n') {
            the_width = panel_controls[last].right <= panel_controls[first].right ?
                panel_controls[first].right : panel_controls[last].right;
            this_height = panel_controls[last].bottom <= panel_controls[first].bottom ?
                panel_controls[first].bottom : panel_controls[last].bottom;
        }
        else {
            the_width = page_controls[last].right <= page_controls[first].right ?
                page_controls[first].right : page_controls[last].right;
            this_height = page_controls[last].bottom <= page_controls[first].bottom ?
                page_controls[first].bottom : page_controls[last].bottom;
        }
        the_width = the_width - k;
        this_height = this_height - n;
    }
    draw_box(k, n, the_width, this_height, flags);
}
