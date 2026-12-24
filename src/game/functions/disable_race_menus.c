/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005232f0.

extern int main_window;
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);
__declspec(dllimport) int __stdcall GetSubMenu(int, int);
__declspec(dllimport) int __stdcall EnableMenuItem(int, int, int);

void disable_race_menus()
{
    int the_menu;
    int menu;

    the_menu = GetSystemMenu(main_window, 0);
    menu = GetSubMenu(the_menu, 7);
    EnableMenuItem(menu, 0x9c4b, 1);
    EnableMenuItem(menu, 0x9c4c, 1);
    EnableMenuItem(menu, 0x9c4d, 1);
    menu = GetSubMenu(the_menu, 8);
    EnableMenuItem(menu, 0x9c4f, 1);
    EnableMenuItem(menu, 0x9c5f, 1);
}
