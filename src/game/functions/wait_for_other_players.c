/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00509ed0.

#include "network_state.h"

void show_awaiting_data_notice();

void wait_for_other_players()
{
    if (network.mode == 0x63 || network.mode == 1) {
        show_awaiting_data_notice();
    }
}
