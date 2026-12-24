/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00461fe0.

#include "team.h"

extern int page_choice_1;

int engineers_free_time(int team)
{
    int score_9;
    int this_dead;
    int this_loop;

    this_loop = 0;
    this_dead = page_choice_1;
    score_9 = 100;
    for (; this_loop < 0x13; this_loop = this_loop + 1) {
        score_9 -= teams[team].part_allocation[this_loop];
    }
    return score_9;
}
