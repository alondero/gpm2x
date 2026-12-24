/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044e780.

#include "control.h"

extern int control_count;
void add_hotspot_key();

void add_menu_button_hotspot(int value, int x, int y, int width, int height, int key)
{
    add_hotspot_key(value, x, y, width, height, key);
    page_controls[control_count - 1].type = 0xb;
}
