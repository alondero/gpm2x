/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411700.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"

extern unsigned char session_type;
extern int link_timer_procedure;
extern int link_timer;
int ask_to_restart_timer();
int confirm_restart();
int stop_link_timer();
int stop_race_clock();
int set_cursor();
int hold_input();

void ask_to_restart(void)
{
    if (session_type != 0) {
        stop_race_clock();
    }
    if (network.mode != 0) {
        set_cursor(0x7f02);
        hold_input();
        stop_link_timer();
        link_timer_procedure = (int)ask_to_restart_timer;
        link_timer = (int)SetTimer((HWND)0, 0, 0x7d0, (TIMERPROC)link_timer_procedure);
    }
    else {
        confirm_restart();
    }
}
