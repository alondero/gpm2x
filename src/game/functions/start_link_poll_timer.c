/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538980.

#include "network_state.h"

void no_action();
void stop_link_poll_timer();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void start_link_poll_timer(int fast)
{
    int unread;

    stop_link_poll_timer();
    if (fast == 1) {
        SetTimer(network.window, 0x11, 0x3c, 0);
    } else {
        SetTimer(network.window, 0x11, 0x3e8, 0);
    }
    no_action("timer started!");
}
