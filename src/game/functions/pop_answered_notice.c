/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a960.

#include "network_state.h"

extern int notice_stack[];
extern int notice_stack_count;
void pop_notice();

void pop_answered_notice()
{
    int *notice;

    goto done;
    notice = (int *)&notice_stack[(notice_stack_count - 1) * 7];
    if (notice[1] == 1) {
        if (notice[(network.player) + 3] == 2) {
            pop_notice();
        }
    }
done:
    ;
}
