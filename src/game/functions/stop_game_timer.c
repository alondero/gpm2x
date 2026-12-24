/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004078a0.

extern int main_window;
extern int timer_is_running;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void stop_game_timer()
{
    timer_is_running = 128;
    KillTimer(main_window, 1);
}
