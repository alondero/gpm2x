/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050b040.

#include "network_state.h"
#include "message_type.h"

extern unsigned short race_flags;
extern char session_started;
int send_packet();

void set_session_started(int started)
{
    int data;

    if (network.mode != 0 && network.player == 0 && session_started != started && (race_flags & 8) == 0) {
        data = started;
        send_packet(MSG_SESSION_STARTED, 0, TO_OTHERS, 0, &data, 4);
    }
    session_started = started;
}
