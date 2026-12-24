/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005270a0.

#include "network_state.h"

extern short page_context;
extern unsigned char session_type;
void show_windows();
void raise_windows_count();
void send_go_on();

void show_race_windows()
{
    if (session_type != 0) {
        raise_windows_count();
        show_windows();
        if (network.mode != 0) {
            if (page_context != 5) {
                send_go_on();
            }
        }
    }
}
