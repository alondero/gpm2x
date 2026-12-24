/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8990.

#include "window.h"

extern int main_window;
int store_window();

void set_up_main_window_entry()
{
    windows[0].kind = 4294967295;
    windows[0].unread_04 = 0;
    windows[0].flags = 0;
    windows[0].previous = 0;
    store_window(0, main_window);
}
