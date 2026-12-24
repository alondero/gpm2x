/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044ea10.

#include "control.h"

extern unsigned int control_count;
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);

void add_box_control(unsigned int value, unsigned int x, unsigned int y, unsigned int right,
    unsigned int bottom)
{
    add_control(value, "", x, y, 0, 0, 0, 0, 4);
    page_controls[control_count - 1].left = x;
    page_controls[control_count - 1].top = y;
    page_controls[control_count - 1].right = right;
    page_controls[control_count - 1].bottom = bottom;
}
