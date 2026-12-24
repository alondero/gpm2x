/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005039c0.

#include "text.h"
#include "link_settings.h"

extern int serial_dialog_kind;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int centre_window();
__declspec(dllimport) int __stdcall CheckRadioButton(int, int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall GetWindowTextA(int, int, int);
__declspec(dllimport) int __stdcall IsDlgButtonChecked(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);

int __stdcall serial_settings_dialog(int handle, int message, int wparam, int lparam)
{
    int j;
    int dc_2;

    switch (message) {
    case 0x110:
        centre_window(handle, main_window);
        serial_dialog_kind = lparam;
        switch (lparam) {
        case 0x63:
            SetWindowTextA(GetDlgItem(handle, 0x3e8), (int)link_settings.phone);
            break;
        case 1:
            SetWindowTextA(handle, load_text(0x3aa4));
            ShowWindow(GetDlgItem(handle, -1), 0);
            ShowWindow(GetDlgItem(handle, 0x3e8), 0);
            break;
        }
        CheckRadioButton(handle, 0x3eb, 0x3ee, link_settings.serial_port + 0x3eb);
        CheckRadioButton(handle, 0x3ef, 0x3f3, link_settings.serial_speed_choice + 0x3ef);
        return 1;
    case 0xf:
        dc_2 = GetDC(handle);
        ReleaseDC(handle, dc_2);
        return 0;
    case 0x111:
        switch ((unsigned int)wparam) {
        case 0x3eb:
        case 0x3ec:
        case 0x3ed:
        case 0x3ee:
            CheckRadioButton(handle, 0x3eb, 0x3ee, wparam);
            break;
        case 0x3ef:
        case 0x3f0:
        case 0x3f1:
        case 0x3f3:
            CheckRadioButton(handle, 0x3ef, 0x3f3, wparam);
            break;
        case 5:
            if (serial_dialog_kind == 0x63) {
                GetWindowTextA(GetDlgItem(handle, 0x3e8), (int)link_settings.phone, 0x14);
            }
            for (j = 0; j < 4; j++) {
                if (IsDlgButtonChecked(handle, j + 0x3eb) != 0) {
                    link_settings.serial_port = j;
                }
            }
            for (j = 0; j < 4; j++) {
                if (IsDlgButtonChecked(handle, j + 0x3ef) != 0) {
                    link_settings.serial_speed_choice = j;
                    switch (j) {
                    case 0:
                        link_settings.serial_speed = 0x2580;
                        break;
                    case 1:
                        link_settings.serial_speed = 0x3840;
                        break;
                    case 2:
                        link_settings.serial_speed = 0x4b00;
                        break;
                    case 3:
                        link_settings.serial_speed = 0x7080;
                        break;
                    }
                }
            }
        case 2:
            EndDialog(handle, 1);
            return 1;
        }
    }
    return 0;
}
