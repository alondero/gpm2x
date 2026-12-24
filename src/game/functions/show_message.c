/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044d760.

#include "network_state.h"

extern int old_message_box_proc;
extern int main_window;
extern int open_message_box;
extern int show_message_box();
extern int show_message_window();
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowLongA(int, int, int);
extern int malloc();
extern int strchr();
extern int strcpy();
extern int strlen();

int show_message(int handle, int text, int title, int flags)
{
    int lparam;

    if (open_message_box != 0) {
        SetWindowLongA(open_message_box, -4, old_message_box_proc);
        SendMessageA(open_message_box, 0x112, 0xf060, 0);
        open_message_box = 0;
    }
    if (network.mode != 0 && ((unsigned short)flags & 0xf) == 0) {
        lparam = malloc(strlen(title) + strlen(text) + 2);
        strcpy(lparam, text);
        strcpy(strchr(lparam, 0) + 1, title);
        PostMessageA(main_window, 0x46b, 0, lparam);
        return 1;
    }
    else {
        if (((unsigned short)flags & 0xf) == 0) {
            show_message_window(text, title);
            return 1;
        }
        else {
            return show_message_box(handle, text, title, flags);
        }
    }
}
