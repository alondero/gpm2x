/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411600.

#include "network_state.h"
#include "text.h"

extern char app_title[];
extern char unsaved_changes;
extern char text_buffer[];
extern char menus_are_on;
extern int main_window;
extern int app_instance;
extern int show_message();
extern int save_or_load();
extern int request_shared_save();
extern int open_notice();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void ask_to_save_or_load(int mode)
{
    char text[200];

    if (network.mode != 0) {
        if (network.player != 0) {
            show_message(main_window, load_text(0x3b20), app_title, 0);
            return;
            goto LAB_004116d0;
        }
        strcpy((int)text, load_text(0x3b22));
        open_notice((int)text, 1, 0);
        request_shared_save(mode);
    }
    else {
    LAB_004116d0:
        ;
        menus_are_on = 0;
        if (save_or_load(mode, "") == 0) {
            unsaved_changes = 0;
        }
    }
}
