/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407920.

extern int main_window;
extern int timer_is_running;
extern int timer_periods;
extern int timer_is_held;
extern int movie;
int restart_timer();
int stop_movie();
__declspec(dllimport) int __stdcall KillTimer(int, int);

void stop_page_timer()
{
    timer_periods = 0;
    KillTimer(main_window, 1);
    if (movie != 0) {
        stop_movie(1);
    }
    if (timer_is_held != 0) {
        restart_timer(1);
    } else {
        timer_is_running = 0;
    }
}
