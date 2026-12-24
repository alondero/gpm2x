/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044d9a0.

#include "rect.h"

extern int main_window;
extern int open_message_box;
extern int message_box_state;
extern int message_box_is_active;
__declspec(dllimport) int __stdcall DefDlgProcA(int, int, int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

int __stdcall message_box_message(int handle, int message, int wparam, int lparam)
{
    struct rect main_area;
    struct rect the_area;
    int height_k;
    int result;
    int width;

    message_box_is_active = 1;
    switch (message & 0xffff) {
    case 0x84:
        result = DefDlgProcA(handle, message & 0xffff, wparam, lparam);
        if (result == 0x12) {
            return 0;
        }
        return 1;
    case 0x18:
        GetWindowRect(main_window, (int)&main_area);
        GetWindowRect(handle, (int)&the_area);
        width = the_area.right - the_area.left;
        height_k = the_area.bottom - the_area.top;
        SetWindowPos(handle, 0, (0x280 - width >> 1) + main_area.left, (0x1e0 - height_k >> 1) + main_area.top, 0, 0, 5);
        return 0;
    case 2:
        message_box_state = 2;
        open_message_box = 0;
        return 1;
    default:
        return DefDlgProcA(handle, message & 0xffff, wparam, lparam);
    }
}
