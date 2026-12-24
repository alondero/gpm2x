/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c3c10.

#include "event.h"

extern char event_count;
extern int events_to_run;

void clear_events()
{
    event_count = 0;
    events_to_run = 0;
    events[0].next = 1;
}
