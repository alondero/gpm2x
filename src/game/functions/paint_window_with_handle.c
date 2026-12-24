/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f6020.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int window_handle;
int window_with_handle(int handle);
int paint_window(int window, int x, int y, int width, int height, unsigned char flags);
int push_window(int window);
int pop_window(void);

void paint_window_with_handle(int handle)
{
    int flag;
    RECT rect;
    int window_2;

    window_2 = window_with_handle(handle);
    flag = 1;
    if (window_2 != -1) {
        GetClientRect(window_handle, &rect);
        if (push_window(0) == -1) {
            flag = 0;
        }
        paint_window(window_2, rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top, 2);
        if (flag != 0) {
            pop_window();
        }
    }
}
