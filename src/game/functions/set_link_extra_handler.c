/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00506770.


#include "network_state.h"

void set_link_extra_handler(int handler)
{
    network.extra_handler = handler;
}
