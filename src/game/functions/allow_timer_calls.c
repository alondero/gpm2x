/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00402aa0.

extern char timer_call_is_running;

void allow_timer_calls()
{
    timer_call_is_running = 0;
}
