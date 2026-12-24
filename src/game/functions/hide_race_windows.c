/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00527040.

#include "network_state.h"

extern short page_context;
extern unsigned char session_type;
void hide_windows();
void lower_windows_count();
void close_notice();
void send_wait_for_player();

void hide_race_windows()
{
    if (session_type != 0) {
        lower_windows_count();
        hide_windows();
        close_notice();
        if (network.mode != 0) {
            if (page_context != 5) {
                send_wait_for_player(network.player);
            }
        }
    }
}
