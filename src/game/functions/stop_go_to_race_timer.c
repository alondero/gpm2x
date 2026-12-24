/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a3e30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int going_to_race;
extern unsigned int go_to_race_timer_number;

void stop_go_to_race_timer(void)
{
    if (going_to_race != 0) {
    }
    going_to_race = 0;
    if (go_to_race_timer_number != 0) {
        KillTimer((HWND)0x0, go_to_race_timer_number);
    }
    go_to_race_timer_number = 0;
}
