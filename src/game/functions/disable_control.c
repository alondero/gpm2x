/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00450010.

#include "control.h"

extern char ui_mode;

void disable_control(int control)
{
    if (control != -1) {
        if (ui_mode == 0xb) {
            page_controls[control].flags |= 1;
        } else {
            panel_controls[control].flags |= 1;
        }
    }
}
