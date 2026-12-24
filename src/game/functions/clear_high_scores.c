/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e54c0.


#include "score.h"

void clear_high_scores(void)
{
    int i;

    high_scores.count = 0;
    for (i = 0; i <= 0xf; i = i + 1) {
        high_scores.rows[i].position = 0xff;
        high_scores.rows[i].points = 0;
        high_scores.rows[i].wins = 0;
        high_scores.rows[i].is_new = 0;
    }
}
