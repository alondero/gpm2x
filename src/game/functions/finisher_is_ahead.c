/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c33b0.

#include "result.h"

unsigned int finisher_is_ahead(struct finisher *other, struct finisher *finisher)
{
    if (finisher->hours > other->hours) {
        return 1;
    }
    else {
        if (finisher->hours < other->hours) {
            return 0;
        }
    }
    if (finisher->minutes > other->minutes) {
        return 1;
    }
    else {
        if (finisher->minutes < other->minutes) {
            return 0;
        }
    }
    if (finisher->seconds > other->seconds) {
        return 1;
    }
    else {
        if (finisher->seconds < other->seconds) {
            return 0;
        }
    }
    if (finisher->fraction > other->fraction) {
        return 1;
    }
    return 0;
}
