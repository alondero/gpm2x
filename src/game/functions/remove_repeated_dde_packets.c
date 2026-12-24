/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537b70.

#include "network_state.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int dde_queue_data[];
extern int dde_queue_size[];
extern int dde_queue_type[];
extern int dde_queue_machine[];
extern int dde_queue[];
extern int dde_queue_length[];

void remove_repeated_dde_packets(void)
{
    struct pair {
        int repeat;
        int i;
    } pp;
    int i;

    if (0) {
        if (network.player != 0) {
            goto done;
        }
        for (i = 0; dde_queue_length[0] > i; i++) {
            if (dde_queue[i] != 0) {
                pp.repeat = i;
                for (pp.i = i + 1; pp.i < dde_queue_length[0]; pp.i++) {
                    if (dde_queue[0 + i] == dde_queue[pp.i]) {
                        dde_queue[pp.repeat] = 0;
                        pp.repeat = pp.i;
                    }
                }
            }
        }
        for (i = 0; dde_queue_length[0] > i; i++) {
            if (dde_queue[i] == 0) {
                for (pp.i = i; pp.i < dde_queue_length[0]; pp.i++) {
                    dde_queue_type[pp.i] = dde_queue_type[pp.i + 1];
                    dde_queue[pp.i] = dde_queue[pp.i + 1];
                    dde_queue_machine[pp.i] = dde_queue_machine[pp.i + 1];
                    dde_queue_data[pp.i] = dde_queue_data[pp.i + 1];
                    dde_queue_size[pp.i] = dde_queue_size[pp.i + 1];
                }
                i--;
                dde_queue_length[0]--;
            }
        }
    done:;
    }
}
