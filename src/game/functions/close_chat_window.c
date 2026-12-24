/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005066c0.

#include "network_state.h"

__declspec(dllimport) int __stdcall DestroyWindow(int);

int close_chat_window()
{
    if (network.chat_window != 0) {
        DestroyWindow(network.chat_window);
        return 1;
    } else {
        return 0;
    }
}
