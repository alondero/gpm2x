/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00505210.

#include "network_state.h"

extern int send_chat_line();
__declspec(dllimport) int __stdcall CallWindowProcA(int, int, int, int, int);
extern int __stdcall DragFinish(int);
extern int __stdcall DragQueryFileA(int, int, int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int _stricmp();
extern int fclose();
extern int fgets();
extern int fopen();
extern int strlen();

int __stdcall chat_edit_proc(int handle, int message, int wparam, int lparam)
{
    int length;
    char other_name[200];
    int this_stream;
    int line_read;
    char text[200];
    int wparam_2;

    switch (message) {
    case 0x100:
        if (wparam == 0xd) {
            SendMessageA(network.chat_send_button, 0xf3, 1, 0);
            send_chat_line();
            SendMessageA(network.chat_edit_box, 0xb1, 0, -1);
            SendMessageA(network.chat_send_button, 0xf3, 0, 0);
            return 0;
        }
    default:
        return CallWindowProcA(network.old_edit_proc, handle, message, wparam, lparam);
    case 0x233:
        wparam_2 = wparam;
        DragQueryFileA(wparam_2, 0, (int)other_name, 0xc8);
        length = strlen((int)other_name) - 4;
        if (_stricmp((int)(&other_name[length]), ".txt") == 0 || _stricmp((int)(&other_name[length + 2]), ".c") == 0) {
            this_stream = fopen((int)other_name, "r");
            do {
                line_read = fgets((int)text, 0xc7, this_stream);
                if (line_read != 0) {
                    SetWindowTextA(network.chat_edit_box, (int)text);
                    send_chat_line();
                }
            } while (line_read != 0);
            fclose(this_stream);
        }
        return DragFinish(wparam_2);
    }
}
