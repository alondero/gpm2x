/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044ffb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern int control_count;
int enable_control(int control, int redraw);

void enable_control_with_value(int value, unsigned int redraw)
{
    int control;

    for (control = 0; control < control_count; control = control + 1) {
        if (page_controls[control].value == value) {
            enable_control(control, redraw);
        }
    }
}
