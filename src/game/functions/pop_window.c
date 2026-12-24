/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8830.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern int window_stack[];
extern unsigned int window_stack_dc[];
extern unsigned int window_stack_framebuffer[];
extern unsigned int window_stack_saved_screen[];
extern unsigned int window_stack_handle[];
extern unsigned int saved_screen;
extern unsigned int framebuffer;
extern unsigned int memory_dc;
extern unsigned int window_handle;
extern unsigned int current_window;
extern unsigned char window_stack_depth;
int activate_window(int window);
int restore_window(int window);

int pop_window(void)
{
    int window;

    if (window_stack_depth != 0) {
        --window_stack_depth;
        if (window_stack_saved_screen[(unsigned int)window_stack_depth] == 0) {
            MessageBeep(0);
            return current_window;
        }
        window = window_stack[(unsigned int)window_stack_depth];
        if ((IsWindowVisible(*(HWND *)((int)&windows[window].handle)) != 0) || (window == 0)) {
            current_window = window;
            window_handle = window_stack_handle[(unsigned int)window_stack_depth];
            memory_dc = window_stack_dc[(unsigned int)window_stack_depth];
            framebuffer = window_stack_framebuffer[(unsigned int)window_stack_depth];
            saved_screen = window_stack_saved_screen[(unsigned int)window_stack_depth];
            restore_window(current_window);
        }
        else {
            activate_window(0);
        }
    }
    else {
        MessageBeep(0x30);
    }
    return current_window;
}
