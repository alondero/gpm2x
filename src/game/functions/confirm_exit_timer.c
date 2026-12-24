/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411b50.

void stop_link_timer();
void set_cursor();
void release_input();
void confirm_exit();

void __stdcall confirm_exit_timer(int window, int message, int timer, int time)
{
    stop_link_timer();
    set_cursor(0x7f00);
    release_input();
    confirm_exit();
}
