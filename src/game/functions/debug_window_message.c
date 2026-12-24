/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f9150.

#include "rect.h"

extern int new_debug_list;
extern int debug_kinds;
extern int debug_list;
extern int debug_window;
extern int unhook_debug_mouse();
extern int draw_debug_mouse_position();
extern int show_debug_options_dialog();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall DestroyWindow(int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetTextMetricsA(int, int);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveWindow(int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);

int __stdcall debug_window_message(int handle, int message, int wparam, int lparam)
{
    int high_word_6;
    int low_word_5;
    int this_metrics[14];
    int letter_height;
    struct rect client_area_2;
    int dc_2;
    char unread_2;
    char the_paint[64];

    unread_2 = 0x41;
    switch (message & 0xffff) {
    case 0xf:
        dc_2 = BeginPaint(handle, (int)the_paint);
        draw_debug_mouse_position(dc_2);
        EndPaint(handle, (int)the_paint);
        break;
    case 1:
        dc_2 = GetDC(handle);
        GetTextMetricsA(dc_2, (int)this_metrics);
        ReleaseDC(handle, dc_2);
        GetClientRect(handle, (int)&client_area_2);
        letter_height = this_metrics[0] + 2;
        if ((debug_kinds & 0x20) != 0) {
            client_area_2.bottom -= letter_height;
        }
        client_area_2.bottom = client_area_2.bottom / 2;
        client_area_2.bottom = 5;
        new_debug_list = CreateWindowExA(0, "listbox", 0, 0x50a00003, 0, 0, client_area_2.right - client_area_2.left, client_area_2.bottom, handle, 0, GetWindowLongA(handle, -6), 0);
        debug_list = new_debug_list;
        return 0;
    case 5:
        if (wparam == 0 || wparam == 2) {
            low_word_5 = lparam & 0xffff;
            high_word_6 = (unsigned int)lparam >> 0x10 & 0xffff;
            MoveWindow(new_debug_list, 0, 0, low_word_5, high_word_6, 1);
        }
        break;
    case 2:
        unhook_debug_mouse();
        debug_window = 0;
        return 0;
    case 0x111:
        if (wparam == 0x9c57) {
            show_debug_options_dialog();
            break;
        }
        else {
            if (wparam != 0x9c56) {
                break;
            }
        }
    case 0x10:
        if (MessageBoxA(handle, "This will close DebugWin! Continue?.", "Debug Win", 0x31) == 1) {
            DestroyWindow(handle);
        }
        return 0;
    }
    return DefWindowProcA(handle, message & 0xffff, wparam, lparam);
}
