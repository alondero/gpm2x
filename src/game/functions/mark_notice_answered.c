/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a8c0.

#include "network_state.h"

extern int notice_stack[];
extern int notice_stack_count;

void mark_notice_answered(int answer, int player)
{
    int *notice;

    if (0) {
        if (notice_stack_count != 0) {
            if (notice_stack_count >= 0x32) {
                notice_stack_count = 0;
            }
            notice = (int *)&notice_stack[(notice_stack_count - 1) * 7];
            *notice = (int *)answer;
            notice[1] = notice[1] + 1;
            notice[2] = notice[2] + 1;
            if (network.player == player) {
                notice[player + 3] = 2;
            } else {
                notice[player + 3] = 1;
            }
        }
    }
}
