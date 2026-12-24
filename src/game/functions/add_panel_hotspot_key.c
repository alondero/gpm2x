/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004066b0.

#include "control.h"

extern int panel_control_count;
void add_panel_hotspot();

void add_panel_hotspot_key(int value, int x, int y, int width, int height, int key)
{
    add_panel_hotspot(value, x, y, width, height);
    panel_controls[panel_control_count - 1].key = key;
}
