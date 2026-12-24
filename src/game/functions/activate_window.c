/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f50e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern unsigned int old_message_box_proc;
extern unsigned int game_is_active;
extern unsigned int open_message_box;
int restore_window(int window);

void activate_window(int window)
{
    if ((windows[window].handle != 0) &&
        (windows[window].in_use != 0)) {
        if ((open_message_box != (HWND)0x0) && (game_is_active != 0)) {
            SetWindowLongA(open_message_box, -4, old_message_box_proc);
            SendMessageA(open_message_box, 0x112, 0xf060, 0);
            open_message_box = (HWND)0x0;
        }
        BringWindowToTop(*(HWND *)((int)&windows[window].handle));
        SetActiveWindow(*(HWND *)((int)&windows[window].handle));
        restore_window(window);
    }
}
