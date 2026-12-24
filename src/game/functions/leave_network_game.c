/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504cf0.

#include "network_state.h"

extern int main_window;
int stop_link_timer();
int close_chat_window();
int close_link_play();
void stop_notice_timer();
__declspec(dllimport) int __stdcall KillTimer(int, int);

int leave_network_game()
{
    close_chat_window();
    stop_link_timer();
    stop_notice_timer();
    KillTimer(network.window, 0x11);
    KillTimer(network.window, 1);
    if (network.mode == 2 && network.player != 0) {
        KillTimer(main_window, 0x1e);
    }
    close_link_play();
    network.mode = 0;
    return 1;
}
