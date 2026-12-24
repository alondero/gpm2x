/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00507c60.

#include "text.h"

extern char text_buffer[];
extern char ui_mode;
extern int app_instance;
int show_notice();
void stop_notice_timer();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_waiting_notice()
{
    int this_ui_mode;

    this_ui_mode = ui_mode;
    ui_mode = 0xb;
    show_notice(load_text(0x3b58), 1, 0);
    stop_notice_timer();
    ui_mode = this_ui_mode;
}
