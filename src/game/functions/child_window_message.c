/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5950.

#include "rect.h"
#include "window.h"

extern int mouse_x;
extern int mouse_y;
extern int palette;
extern int window_handle;
extern int message_box_state;
extern int page_is_opening;
extern int current_window;
extern int __stdcall main_window_message(int, int, int, int);
extern int use_palette();
extern int destroy_window();
extern int redraw_window_with_handle();
extern int window_with_handle();
extern int store_window();
extern int restore_window();
extern int remember_window_place();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall IsIconic(int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

int __stdcall child_window_message(int handle, int message, int wparam, int lparam)
{
    int the_other_window;
    struct rect the_client_rect;
    struct rect the_window_area;
    char the_paint[64];
    int this_window;
    int *the_lparam;
    int dc_2;

    switch (message & 0xffff) {
    case 0x200:
        if (handle == window_handle) {
            return main_window_message(handle, message, wparam, lparam);
        }
        else {
            return 0;
        }
    case 0x100:
    case 0x101:
        if (windows[current_window].handle != handle) {
            SendMessageA(handle, 6, 1, handle);
        }
        return main_window_message(handle, message, wparam, lparam);
    case 0x201:
    case 0x202:
    case 0x204:
    case 0x205:
        if (windows[current_window].handle != handle) {
            SendMessageA(window_handle, 6, 0, window_handle);
            SendMessageA(handle, 6, 1, handle);
        }
        mouse_x = lparam & 0xffff;
        mouse_y = (unsigned int)lparam >> 0x10 & 0xffff;
        return main_window_message(handle, message, wparam, lparam);
    case 0xf:
        dc_2 = BeginPaint(handle, (int)the_paint);
        if (palette != 0) {
            use_palette(dc_2, palette, 0);
        }
        redraw_window_with_handle(handle);
        EndPaint(handle, (int)the_paint);
        return 0;
    case 6:
        if (page_is_opening != 0) {
            return 0;
        }
        switch (message_box_state) {
        case 1:
            break;
        case 2:
            break;
        default:
            if (wparam == 1 || wparam == 2) {
                this_window = window_with_handle(handle);
                restore_window(this_window);
            }
            else {
                if (handle == window_handle) {
                    this_window = window_with_handle(handle);
                    store_window(this_window, handle);
                    window_handle = 0;
                    current_window = 0;
                }
            }
        }
        break;
        return 0;
        return 0;
    case 5:
        if (wparam == 1) {
            break;
        }
    case 3:
        if (IsIconic(handle) == 0) {
            the_other_window = window_with_handle(handle);
            GetWindowRect(windows[the_other_window].handle, (int)&the_window_area);
            GetClientRect(windows[the_other_window].handle, (int)&the_client_rect);
            the_window_area.right = the_client_rect.right;
            the_window_area.bottom = the_client_rect.bottom;
            remember_window_place(windows[the_other_window].kind, (int)&the_window_area);
        }
        break;
    case 0x24:
        the_other_window = window_with_handle(handle);
        if (the_other_window != -1) {
            the_lparam = (int *)lparam;
            the_lparam[8] = windows[the_other_window].width;
            the_lparam[9] = windows[the_other_window].height;
        }
        return 0;
    case 0x10:
        destroy_window(current_window);
        return 0;
    }
    return DefWindowProcA(handle, message & 0xffff, wparam, lparam);
}
