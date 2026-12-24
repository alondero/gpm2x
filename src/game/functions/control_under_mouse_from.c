/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044fd80.

#include "control.h"

extern int unused_0;
extern int unused_1;
extern int control_count;
char mouse_is_inside(int left, int top, int right, int bottom);

int control_under_mouse_from(int first)
{
    int index;

    for (index = first; index < control_count; index = index + 1) {
        if ((((page_controls[index].flags & 1) == 1) == 0)) {
            if (mouse_is_inside(page_controls[index].left,
                page_controls[index].top,
                page_controls[index].right,
                page_controls[index].bottom) == 1) {
                return index;
            }
        }
    skip_region_body:
        ;
    }
    return 9999;
}
