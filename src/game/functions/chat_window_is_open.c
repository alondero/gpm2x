/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005051e0.


#include "network_state.h"

int chat_window_is_open()
{
    if (network.chat_window != 0) {
        return 1;
    } else {
        return 0;
    }
}
