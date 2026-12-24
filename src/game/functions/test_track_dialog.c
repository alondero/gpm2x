/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a8840.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#include <windows.h>
#undef atoi

extern unsigned short grid_from_file;
extern unsigned char file_name_buffer;
extern unsigned short track_number;
extern unsigned short car_speeds_shown;
extern unsigned short default_car_data;
int fit_test_best_car(void);
int fit_test_worst_car(void);
int atoi();

unsigned int __stdcall test_track_dialog(HWND handle, short message, short wparam, unsigned int lparam)
{
    HWND control;

    switch ((unsigned short)message) {
    case 0x110:
        control = GetDlgItem(handle, 1000);
        CheckDlgButton(handle, 0x3f0, 1);
        CheckDlgButton(handle, 0x3f1, 1);
        CheckDlgButton(handle, 0x3eb, 0);
        CheckDlgButton(handle, 0x3ec, 0);
        CheckDlgButton(handle, 0x3ed, 1);
        SendMessageA(control, 0xc, 0, (int)&file_name_buffer);
        return 1;
    case 0x111:
        switch ((unsigned short)wparam) {
        case 1:
            control = GetDlgItem(handle, 1000);
            SendMessageA(control, 0xd, 0x28, (int)&file_name_buffer);
            track_number = (unsigned short)atoi(&file_name_buffer);
            default_car_data = (short)IsDlgButtonChecked(handle, 0x3f0);
            grid_from_file = (short)IsDlgButtonChecked(handle, 0x3f1);
            car_speeds_shown = (short)IsDlgButtonChecked(handle, 0x3f2);
            if (IsDlgButtonChecked(handle, 0x3eb) != 0) {
                fit_test_best_car();
            }
            else {
                if (IsDlgButtonChecked(handle, 0x3ec) != 0) {
                    fit_test_worst_car();
                }
            }
            EndDialog(handle, 0);
            return 1;
        }
        break;
    }
    return 0;
}
