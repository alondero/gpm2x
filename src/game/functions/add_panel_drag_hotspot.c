/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407420.

#include "control.h"

extern int panel_control_count;
extern int panel_flags;
void add_panel_hotspot();

void add_panel_drag_hotspot(int value, int x, int y, int width, int height)
{
    add_panel_hotspot(value, x, y, width, height);
    panel_controls[panel_control_count - 1].type = 0xa;
    panel_flags |= 0x10;
}
