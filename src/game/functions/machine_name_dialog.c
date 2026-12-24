/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00536030.

#include "text.h"

extern char app_title[];
extern int connection_window;
extern int dde_instance_handle;
extern unsigned char typed_machine_name[];
extern int master_or_slave_dialog_proc;
extern unsigned char text_buffer[];
extern int app_instance;
void centre_window(int handle, int other_handle);
int master_or_slave_dialog();
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int handle, int item, int message, int wparam, int lparam);
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);
__declspec(dllimport) int __stdcall MessageBoxA(int handle, char *text, char *title, int flags);
__declspec(dllimport) int __stdcall EndDialog(int handle, int result);
__declspec(dllimport) int __stdcall DialogBoxParamA(int instance, int template, int handle, int proc, int lparam);

int __stdcall machine_name_dialog(int dialog, int message, int wparam, int lparam)
{
    unsigned short len;

    switch (message) {
    case 0x110:
        centre_window(dialog, connection_window);
        return 1;
    case 0x111:
        switch (wparam) {
        case 1:
            *(short *)typed_machine_name = 0x7f;
            len = SendDlgItemMessageA(dialog, 0x3ed, 0xc4, 0, (int)typed_machine_name);
            typed_machine_name[len] = 0;
            if (typed_machine_name[0] == 0) {
                MessageBoxA(dialog, load_text(0x3e93), app_title, 0x2000);
                break;
            }
            EndDialog(dialog, 0);
            master_or_slave_dialog_proc = (int)master_or_slave_dialog;
            DialogBoxParamA(dde_instance_handle, 0x66, connection_window, master_or_slave_dialog_proc, 0);
            return 1;
        case 2:
            EndDialog(dialog, 0);
            return 1;
        }
        break;
    }
    return 0;
}
