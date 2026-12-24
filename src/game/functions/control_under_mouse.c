/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044fce0.

#include "control.h"

extern int control_count;
char mouse_is_inside(unsigned int left, int top, unsigned int right, int bottom);

int control_under_mouse(void)
{
    int index;

    for (index = 0; control_count > index; index = index + 1) {
        if ((((page_controls[index].flags & 1) == 1) == 0)) {
            if (mouse_is_inside(page_controls[index].left,
                page_controls[index].top,
                page_controls[index].right,
                page_controls[index].bottom) == 1) {
                return index;
            }
        }
    skip_control_body:
        ;
    }
    return 9999;
}
