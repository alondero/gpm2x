/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535a00.

#include "network_state.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int dde_queue[];
extern int dde_queue_size[];
extern int dde_queue_type[];
extern int dde_queue_data[];
extern int dde_queue_machine[];
extern int dde_queue_length;
void cull_packets();
int packet_must_be_kept();
void remove_repeated_dde_packets();

void cull_dde_packets(void)
{
    int i;
    int p;
    int message;

    if (network.mode != 0) {
        if (network.mode == 0x63 || network.mode == 1) {
            cull_packets();
        }
    } else {
        return;
    }
    for (i = 0; dde_queue_length > i; i++) {
        message = dde_queue_type[i];
        if (packet_must_be_kept(message) != 0) {
        } else {
            dde_queue_length--;
            for (p = i; dde_queue_length > p; p++) {
                dde_queue_type[p] = dde_queue_type[p + 1];
                dde_queue[p] = dde_queue[p + 1];
                dde_queue_machine[p] = dde_queue_machine[p + 1];
                dde_queue_data[p] = dde_queue_data[p + 1];
                dde_queue_size[p] = dde_queue_size[p + 1];
            }
            dde_queue[dde_queue_length] = 0;
            i--;
        }
    }
    remove_repeated_dde_packets();
}
