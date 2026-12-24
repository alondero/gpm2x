/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535760.

#include "network_state.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int dde_queue_type[];
extern int dde_queue[];
extern int dde_queue_size[];
extern int dde_queue_data[];
extern int dde_queue_machine[];
extern int dde_queue_length;
int make_dde_data();

int replace_dde_packet(int machine, int type, int data, int size)
{
    int i;
    int block;

    if (network.player != 0) {
        return 0;
    }
    for (i = 0; i < dde_queue_length; i++) {
        block = dde_queue[i];
        if (dde_queue_type[i] != type) {
            goto next;
        }
        if (dde_queue_machine[i] == machine) {
            dde_queue[i] = make_dde_data(i);
            if (dde_queue[i] != 0) {
                dde_queue_size[i] = size;
                dde_queue_data[i] = data;
                dde_queue_machine[i] = machine;
                dde_queue_type[i] = type;
            } else {
                dde_queue[i] = block;
                return 0;
            }
            return 1;
        }
    next:
        goto after;
    after:
        ;
    }
    return 0;
}
