/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00513170.

#include "control.h"

extern int control_count[];

int control_with_value(int value)
{
    int control;

    control = 0;
    for (; control_count[0] > control; control++) {
        if (page_controls[control].value == value) {
            return control;
        }
    }
}
