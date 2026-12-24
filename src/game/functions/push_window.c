/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f86d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern int window_stack[];
extern unsigned int window_stack_dc[];
extern unsigned int window_stack_framebuffer[];
extern unsigned int window_stack_saved_screen[];
extern unsigned int window_stack_handle[];
extern int saved_screen;
extern int framebuffer;
extern int memory_dc;
extern int window_handle;
extern int current_window;
extern unsigned char window_stack_depth;
int restore_window(int window);

int push_window(unsigned int window)
{
    if ((window_stack_depth == 10) || (window == -1)) {
        if (window_stack_depth == 10) {
            MessageBeep(0x10);
        }
        return -1;
    }
    window_stack_handle[(unsigned int)window_stack_depth] = window_handle;
    window_stack_dc[(unsigned int)window_stack_depth] = memory_dc;
    window_stack_framebuffer[(unsigned int)window_stack_depth] = framebuffer;
    window_stack_saved_screen[(unsigned int)window_stack_depth] = saved_screen;
    window_stack[(unsigned int)window_stack_depth] = current_window;
    current_window = window;
    window_handle = windows[window].handle;
    memory_dc = windows[window].memory_dc;
    framebuffer = windows[window].framebuffer;
    saved_screen = windows[window].saved_screen;
    restore_window(window);
    window_stack_depth++;

    return window;
}
