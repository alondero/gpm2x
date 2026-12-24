/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c1580.

#include "staff.h"

int mechanics_capacity(int mechanic)
{
    int the_assistant;
    int result;

    the_assistant = 0;
    if ((mechanic < 0) || (mechanic >= 0x20)) {
        mechanic = 0;
    }
    result = mechanics[mechanic].ability * 0x32;
    for (; the_assistant < 5; the_assistant = the_assistant + 1) {
        result = result + (int)mechanics[mechanic].assistants[the_assistant] *
            (the_assistant + 1) * 0x14;
    }
    return result;
}
