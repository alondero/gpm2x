/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411780.

void stop_link_timer();
void release_input();
void set_cursor();
void confirm_restart();

void __stdcall ask_to_restart_timer(int window, int message, int timer, int time)
{
    stop_link_timer();
    release_input();
    set_cursor(0x7f00);
    confirm_restart();
}
