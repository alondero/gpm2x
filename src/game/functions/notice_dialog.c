/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00507650.

#include "rect.h"
#include "text.h"

extern int notice_dialog_parameter;
extern int app_instance;
extern int notice_kind;
extern char notice_dialog_call[];
extern int main_window;
extern int notice_window;
extern char text_buffer[];
extern int transfer_was_cancelled;
extern int notice_was_cancelled;
extern int centre_window();
extern int close_notice();
extern int poll_serial_link();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall DrawTextA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lopen(int, int);
extern int strlen();

int __stdcall notice_dialog(int handle, int message, int wparam, int lparam)
{
    struct rect area;
    int dc_9;
    char paint_7[64];
    int file_2;

    switch ((unsigned int)message) {
    case 0x110:
        centre_window(handle, main_window);
        notice_dialog_parameter = lparam;
        switch (lparam) {
        case 1:
            SetWindowTextA(handle, load_text(0x3e86));
            SetWindowTextA(GetDlgItem(handle, 2), load_text(0x12f9));
            break;
        case 0:
            SetWindowTextA(handle, load_text(0x3e87));
            SetWindowTextA(GetDlgItem(handle, 2), load_text(0x12f9));
            break;
        case 2:
            SetWindowTextA(handle, load_text(0x3a9f));
            break;
        }
        file_2 = _lopen("c:\\gpm2\\clear.bat", 0);
        if (file_2 == -1 && notice_kind == 1) {
            ShowWindow(GetDlgItem(handle, 2), 0);
        }
        _lclose(file_2);
        ShowWindow(handle, 5);
        return 1;
    case 0x111:
        switch (wparam & 0xffff) {
        case 2:
            transfer_was_cancelled = 1;
            notice_was_cancelled = 1;
            close_notice();
            return 1;
        default:
            break;
        }
        break;
    case 0x44:
        poll_serial_link();
        break;
    case 0xf:
        dc_9 = BeginPaint(handle, (int)paint_7);
        GetClientRect(handle, (int)&area);
        if (notice_window == handle) {
            area.left += 0xa;
            area.right -= 0x14;
            area.top += 0x14;
            area.bottom -= 0x28;
            DrawTextA(dc_9, (int)(notice_dialog_call + 0x14), strlen((int)(notice_dialog_call + 0x14)), (int)&area, 0x110);
        }
        EndPaint(handle, (int)paint_7);
        return 0;
    default:
        break;
    }
    return 0;
}
