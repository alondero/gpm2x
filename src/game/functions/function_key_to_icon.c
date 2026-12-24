/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004088f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern unsigned char page_has_icon_bar;
int icon_bar_choice(int icon);

void function_key_to_icon(unsigned int wparam, unsigned int virtual_key)
{
    int control;
    unsigned int key;

    control = 0;
    key = 0x70;
    if (page_has_icon_bar != 0) {
    scan:
        control = control + 1;
        if (page_controls[control].value < 100) goto scan;
        while (key < virtual_key) {
            control = control + 1;
            key = key + 1;
        }
        if ((virtual_key == key) && (200 < page_controls[control].value)) {
            icon_bar_choice(page_controls[control].value - 200);
        }
    }
}
