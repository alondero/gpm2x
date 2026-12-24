/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407980.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int main_window;
extern unsigned int timer_periods;
extern unsigned int timer_is_held;
extern unsigned int timer_is_running;
int restart_timer(int slot);

void resume_page_timer(void)
{
    timer_is_held = 0;
    KillTimer(main_window, 1);
    if (timer_periods != 0) {
        restart_timer(0);
    }
    else {
        timer_is_running = 0;
    }
}
