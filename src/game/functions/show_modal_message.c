/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a140.

#include "network_state.h"

extern char modal_text[];
extern int modal_dialog_proc;
extern int modal_dialog_is_open;
extern char modal_title[];
extern int main_window;
int modal_message_proc();
int strcpy();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_modal_message(int text, int text_2)
{
    int the_link_instance;
    int unread;

    unread = network.window;
    the_link_instance = network.instance;
    if (modal_dialog_is_open != 0) {
    } else {
        strcpy(modal_text, text);
        strcpy(modal_title, text_2);
        modal_dialog_proc = (int)modal_message_proc;
        DialogBoxParamA(the_link_instance, 0x88, main_window, modal_dialog_proc, 0);
        modal_dialog_is_open = 0;
    }
}
