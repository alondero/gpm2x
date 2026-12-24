/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00523150.

#include "text.h"

extern unsigned char text_buffer[];
extern int main_window;
extern int app_instance;
__declspec(dllimport) int __stdcall GetSystemMenu(int handle, int revert);
__declspec(dllimport) int __stdcall InsertMenuA(int menu, int position, int flags, int id, int value);
__declspec(dllimport) int __stdcall LoadMenuA(int instance, int name);
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void add_system_menu(void)
{
    int menu_8;
    int submenu;

    menu_8 = GetSystemMenu(main_window, 1);
    menu_8 = GetSystemMenu(main_window, 0);
    InsertMenuA(menu_8, 6, 0xc00, 0, "");
    submenu = LoadMenuA(app_instance, 0x84);
    InsertMenuA(menu_8, 6, 0x410, submenu, load_text(0x2524));
    submenu = LoadMenuA(app_instance, 0x81);
    InsertMenuA(menu_8, 6, 0x410, submenu, load_text(0x2523));
    submenu = LoadMenuA(app_instance, 0x83);
    InsertMenuA(menu_8, 6, 0x410, submenu, load_text(0x2522));
}
