/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044e7c0.

#include "control.h"

extern unsigned int control_count;
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);

void add_hotspot_key(unsigned int value, unsigned int x, unsigned int y, unsigned int width,
    unsigned int height, unsigned int key)
{
    add_hotspot(value, x, y, width, height);
    page_controls[control_count - 1].key = key;
}
