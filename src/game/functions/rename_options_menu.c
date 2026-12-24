/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00523290.

#include "text.h"

extern char text_buffer[];
extern int main_window;
extern int app_instance;
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);
__declspec(dllimport) int __stdcall ModifyMenuA(int, int, int, int, int);

void rename_options_menu()
{
    int menu_8;
    int menu;

    menu_8 = GetSystemMenu(main_window, 0);
    ModifyMenuA(menu, 7, 0x401, 0, load_text(0x2523));
}
