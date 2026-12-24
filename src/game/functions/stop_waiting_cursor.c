/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050ac70.

#include "network_state.h"

extern int waiting_cursor_proc;
extern int waiting_cursor_timer;
extern int waiting_cursor_shown;
void set_window_title();
void set_cursor();
int notice_is_open();
void release_input();
__declspec(dllimport) int __stdcall KillTimer(int, int);

void stop_waiting_cursor()
{
    if (waiting_cursor_proc != 0) {
    }
    waiting_cursor_proc = 0;
    if (waiting_cursor_timer != 0) {
        if (KillTimer(0, waiting_cursor_timer) != 0) {
            waiting_cursor_timer = 0;
        }
    }
    if (network.mode != 0) {
        if (waiting_cursor_shown != 0) {
            set_window_title(0);
        }
        set_cursor(0x7f00);
        if (notice_is_open() == 0) {
            release_input();
        }
    }
    waiting_cursor_shown = 0;
}
