/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cbc60.

#include "event.h"

extern unsigned char event_count;
extern int events_to_run;

void receive_event(int buffer)
{
    events[event_count] = *(struct event *)buffer;
    events_to_run++;
    event_count++;
}
