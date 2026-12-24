/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e5540.

#define WIN32_LEAN_AND_MEAN
#define memmove memmove_hidden
#define qsort qsort_hidden
#include <windows.h>
#undef memmove
#undef qsort
#include "score.h"

unsigned int save_file(LPCSTR name, LPCCH buffer, UINT size);
unsigned int compare_high_scores();
int memmove();
int qsort();

void insert_high_score(struct high_score *data)
{
    int index;

    if (&high_scores.rows[15] != data) {
        memmove(&high_scores.rows[15], data, sizeof(struct high_score));
    }
    qsort(high_scores.rows, 0x10, sizeof(struct high_score), compare_high_scores);
    data = high_scores.rows;
    for (index = 0; index < 0xf; index = index + 1) {
        if (data->is_new != 0) {
            data->is_new = 0;
            if (high_scores.count < 0xf) {
                ++high_scores.count;
            }
        }
        else {
            data = data + 1;
        }
    }
    save_file("records.dat", &high_scores, 0x3c2);
}
