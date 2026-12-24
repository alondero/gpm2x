/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411980.

extern int main_window;
void stop_link_timer();
void leave_network_game();
__declspec(dllimport) int __stdcall DestroyWindow(int);

void __stdcall exit_after_leaving(int window, int message, int timer, int time)
{
    stop_link_timer();
    leave_network_game();
    DestroyWindow(main_window);
}
