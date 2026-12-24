/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050ac20.

#include "network_state.h"

extern int waiting_cursor_proc;
extern int waiting_cursor_timer;
extern int waiting_cursor_shown;
int stop_waiting_cursor();
int show_waiting_cursor();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void start_waiting_cursor()
{
    if (network.mode != 0) {
        stop_waiting_cursor();
        waiting_cursor_proc = (int)show_waiting_cursor;
        waiting_cursor_timer = SetTimer(0, 0, 0xfa0, waiting_cursor_proc);
        waiting_cursor_shown = 0;
    }
}
