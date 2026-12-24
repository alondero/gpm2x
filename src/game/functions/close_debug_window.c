/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8ea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char debug_window_options;
extern int debug_window;

unsigned int close_debug_window(void)
{
    unsigned int result;

    result = 0;
    if (debug_window != (HWND)0x0) {
        if ((debug_window_options & 0x20) == 0x20) {
            MessageBoxA(debug_window, "The CloseDebugWindow function has been called. Please close the window manually.", "Debug Window", 0
                );
        }
        else {
            DestroyWindow(debug_window);
            result = 1;
        }
    }
    return result;
}
