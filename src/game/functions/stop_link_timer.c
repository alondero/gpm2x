/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004119f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int link_timer_procedure;
extern unsigned int link_timer;

void stop_link_timer(void)
{
    if (link_timer_procedure != 0) {
    }
    link_timer_procedure = 0;
    if ((link_timer != 0) && (KillTimer((HWND)0x0, link_timer) != 0)) {
        link_timer = 0;
    }
}
