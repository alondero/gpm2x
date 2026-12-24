/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004731c0.

#include "control.h"

extern char ui_mode;

unsigned int control_is_on(int control, int kind)
{
    int picture;

    switch (kind) {
    case 0:
        picture = 0x5b;
        break;
    case 1:
        picture = 0xd;
        break;
    case 2:
        picture = 3;
        break;
    }
    if (ui_mode == '\n') {
        if (panel_controls[control].picture == picture) {
            return 1;
        }
        else {
            return 0;
        }
    }
    else if (page_controls[control].picture == picture) {
        return 1;
    }
    else {
        return 0;
    }
}
