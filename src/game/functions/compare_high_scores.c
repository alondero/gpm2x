/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e5610.

#include "score.h"

unsigned int compare_high_scores(struct high_score *first, struct high_score *second)
{
    struct high_score *one;
    struct high_score *other;

    one = first;
    other = second;
    if (other->position > one->position) {
        return 0xffffffff;
    }
    if (other->position < one->position) {
        return 1;
    }
    if (other->points < one->points) {
        return 0xffffffff;
    }
    if (other->points > one->points) {
        return 1;
    }
    if (other->wins < one->wins) {
        return 0xffffffff;
    }
    if (other->wins > one->wins) {
        return 1;
    }
    return 0;
}
