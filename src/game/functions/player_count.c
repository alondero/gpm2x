/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00539830.


#include "network_state.h"

char player_count(void)
{
    return network.players;
}
