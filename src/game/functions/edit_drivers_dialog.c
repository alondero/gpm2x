/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d5040.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char edited_driver;
int read_driver_fields(HWND dialog, int index);
int fill_driver_fields(HWND dialog, int index);

unsigned int __stdcall edit_drivers_dialog(HWND handle, unsigned short message, unsigned short wparam, int lparam)
{
    HWND pHVar1_2;
    int i;

    switch (message) {
    case 0x110:
        pHVar1_2 = GetDlgItem(handle, 0x3ee);
        for (i = 0; i < 0x4e; i = i + 1) {
        }
        SendMessageA(pHVar1_2, 0x186, 0, 0);
        fill_driver_fields(handle, 0);
        return 1;
    case 0x111:
        switch (wparam) {
        case 1:
            EndDialog(handle, 0);
            return 1;
        case 0x3ee:
            pHVar1_2 = GetDlgItem(handle, 0x3ee);
            read_driver_fields(handle, edited_driver);
            edited_driver = SendMessageA(pHVar1_2, 0x188, 0, 0);
            fill_driver_fields(handle, edited_driver);
            return 1;
        }
        break;
    }
    return 0;
}
