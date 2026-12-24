/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00406630.

#include "control.h"

extern unsigned int panel_control_count;
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);

void add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height)
{
    add_panel_control(value, "", x, y, 0, 0, 0, 0, 4);
    panel_controls[panel_control_count - 1].right =
        panel_controls[panel_control_count - 1].left + width;
    panel_controls[panel_control_count - 1].bottom =
        panel_controls[panel_control_count - 1].top + height;
}
