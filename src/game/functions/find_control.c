/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044ff50.

#include "control.h"

extern int control_count;

int find_control(int value)
{
    int control;

    for (control = 0; control < control_count; control = control + 1) {
        if (page_controls[control].value == value) {
            return control;
        }
    }
    return -1;
}
