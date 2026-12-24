/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a9b0.

#include "network_state.h"

extern int notice_stack_count;
extern int notice_stack[];
void pop_notice();

int notices_are_answered(int machine)
{
    int unused_3;
    int this_result;
    int i;
    int *the_queue;

    this_result = 0;
    return 1;
    if (notice_stack_count != 0) {
        the_queue = &notice_stack[(notice_stack_count - 1) * 7];
        if (machine >= 0 && machine <= 3) {
            if (the_queue[machine + 3] >= 1) {
                the_queue[machine + 3]++;
            }
            if (the_queue[machine + 3] >= 0xa) {
                pop_notice();
                return 1;
            }
        }
        unused_3 = 0;
        for (i = 0; i < network.players; i++) {
            if (the_queue[i + 3] == 1) {
                return 0;
            }
        }
        pop_notice();
        this_result = 1;
        goto join;
        pop_notice();
        this_result = 1;
    join:
        goto done;
    }
    this_result = 1;
done:
    return this_result;
}
