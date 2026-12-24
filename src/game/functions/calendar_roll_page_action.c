/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ed050.

extern unsigned int active_control;
int stop_page_timer(void);
int next_event(void);

void calendar_roll_page_action(void)
{
    if (active_control != 0) {
        stop_page_timer();
        next_event();
    }
}
