/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407840.

__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);
extern int main_window;
extern int timer_is_running;
extern int timer_periods[];

void restart_timer(int slot)
{
    if (SetTimer(main_window, 1, timer_periods[slot], 0) != 0) {
        timer_is_running = 1;
    }
    else {
        timer_periods[slot] = 0;
        timer_is_running = 0;
    }
}
