/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538a00.

#include "network_state.h"

extern int link_poll_thread;
void no_action();
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall TerminateThread(int, int);

void stop_link_poll_timer()
{
    KillTimer(network.window, 0x11);
    no_action("timer kill!");
    if (link_poll_thread != 0) {
        TerminateThread(link_poll_thread, 0);
        no_action("Thread destroyed!");
    }
}
