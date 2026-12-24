/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004066f0.

#include "control.h"

extern unsigned int panel_control_count;
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);

void add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right,
    unsigned int bottom)
{
    add_panel_control(value, "", left, top, 0, 0, 0, 0, 4);
    panel_controls[panel_control_count - 1].left = left;
    panel_controls[panel_control_count - 1].top = top;
    panel_controls[panel_control_count - 1].right = right;
    panel_controls[panel_control_count - 1].bottom = bottom;
}
