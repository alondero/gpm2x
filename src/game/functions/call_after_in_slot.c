/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407700.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int delayed_call[];
extern unsigned int main_window;

void call_after_in_slot(unsigned int callback, UINT milliseconds, int slot)
{
    SetTimer(main_window, 3, milliseconds, (TIMERPROC)0x0);
    delayed_call[slot] = callback;
}
