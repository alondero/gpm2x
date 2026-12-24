/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c3dc0.

extern int events_to_run;
extern char event_count;
extern char event_index;
void release_input();
void next_event();

void start_events()
{
    release_input();
    event_count = events_to_run;
    events_to_run = 0;
    event_index = 0xff;
    next_event();
}
