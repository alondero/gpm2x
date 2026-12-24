/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c3d30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "event.h"
#include "message_type.h"

extern unsigned int events_to_run;
int start_events(void);
int send_numbered_block(unsigned int target, unsigned int type, unsigned int buffer_2, LPCCH buffer, UINT size);

void send_and_start_events(void)
{
    if ((network.mode != 0) && (network.player == 0)) {
        if (network.mode == 2) {
            send_numbered_block(TO_OTHERS, MSG_EVENTS, events_to_run, &events[0], 0xdc0);
            start_events();
        }
        else {
            send_numbered_block(TO_EVERYONE, MSG_EVENTS, events_to_run, &events[0], 0xdc0);
        }
    }
    else {
        start_events();
    }
}
