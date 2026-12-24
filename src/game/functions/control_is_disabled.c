/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00450060.

#include "control.h"

extern char ui_mode;

unsigned int control_is_disabled(int control)
{
    if (control == -1) {
        return 1;
    }
    if (ui_mode == 11) {
        if ((page_controls[control].flags & 1) == 1) {
            return 1;
        }
    }
    else if ((panel_controls[control].flags & 1) == 1) {
        return 1;
    }
    return 0;
}
