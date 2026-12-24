/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8cd0.

#include "rect.h"

extern char app_title[];
extern char debug_class_name[];
extern int debug_kinds;
extern int debug_filter;
extern int debug_window_options;
extern int debug_window;
extern int main_window;
extern int clear_debug_lines();
extern int register_debug_window_class();
extern int hook_debug_mouse();
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall GetClassInfoA(int, int, int);
__declspec(dllimport) int __stdcall GetDesktopWindow(void);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);

int create_debug_window(int lines, int kinds, int options)
{
    int result_4;
    struct rect this_area;
    int height;
    int app;
    int left;
    int this_window_y;
    int width;
    char window_class[40];

    result_4 = 0;
    if (options == 0) {
        lines = 0x64;
        kinds = -1;
        options = 6;
        options = 0xa;
    }
    if ((options & 0x40) != 0) {
        result_4 = 0;
    }
    else {
        debug_window_options = options;
        app = GetWindowLongA(main_window, -6);
        if (GetClassInfoA(app, debug_class_name, (int)window_class) == 0) {
            result_4 = register_debug_window_class(0);
        }
        result_4 = 1;
        if (result_4 != 0) {
            GetWindowRect(GetDesktopWindow(), (int)&this_area);
            width = 0x96;
            height = 0x190;
            if ((options & 2) != 0) {
                left = this_area.right - width;
            }
            else {
                left = 0;
            }
            if ((options & 8) != 0) {
                this_window_y = this_area.bottom - height;
            }
            else {
                this_window_y = 0;
            }
            debug_window = CreateWindowExA(0, debug_class_name, app_title, 0xf0000, left, this_window_y, width, height, 0, 0, app, 0);
            if (debug_window != 0) {
                result_4 = 1;
                if ((options & 0x10) != 0) {
                    ShowWindow(debug_window, 6);
                }
                else {
                    ShowWindow(debug_window, 5);
                }
                debug_kinds = kinds;
                debug_filter = -1;
                if (lines > 1) {
                    lines = 1;
                }
                clear_debug_lines();
                if (hook_debug_mouse() == 0) {
                    MessageBoxA(main_window, "Message Hook failed to open", "DebugWin", 0);
                }
            }
        }
    }
    return result_4;
}
