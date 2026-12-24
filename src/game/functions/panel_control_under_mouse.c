/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004074b0.

#include "control.h"

extern int panel_control_count;
char mouse_is_inside(unsigned int left, int top, unsigned int right, int bottom);

int panel_control_under_mouse(void)
{
    int index;

    for (index = 0; panel_control_count > index; index = index + 1) {
        if (mouse_is_inside(panel_controls[index].left, panel_controls[index].top,
            panel_controls[index].right,
            panel_controls[index].bottom) == 1) {
            if ((((panel_controls[index].flags & 1) == 1) == 0)) {
                return index;
            }
        }
    skip_hit_body:
        ;
    }
    return 9999;
}
