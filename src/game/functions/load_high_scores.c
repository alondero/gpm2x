/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e5490.

#include "score.h"

int load_file();
void clear_high_scores();

void load_high_scores()
{
    if (load_file("records.dat", &high_scores, 0x3c2) == 0) {
        clear_high_scores();
    }
}
