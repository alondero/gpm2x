/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a390.

#include "network_state.h"

void cull_dde_packets();
void cull_packets();

void cull_waiting_packets()
{
    if (network.mode != 0) {
        if (network.mode == 2) {
            cull_dde_packets();
        } else {
            cull_packets();
        }
    }
}
