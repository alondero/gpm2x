/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005094c0.

extern int baton_hold_ticks;
extern int baton_wait_ticks;

void set_baton_times(int hold_milliseconds, int wait_milliseconds)
{
    baton_hold_ticks = hold_milliseconds / 10;
    baton_wait_ticks = wait_milliseconds / 10;
}
