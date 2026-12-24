/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00523390.

extern int main_window;
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);
__declspec(dllimport) int __stdcall GetSubMenu(int, int);
__declspec(dllimport) int __stdcall EnableMenuItem(int, int, int);

void enable_race_menus()
{
    int the_menu;
    int the_submenu;

    the_menu = GetSystemMenu(main_window, 0);
    if (GetSubMenu(the_menu, 8) != 0) {
        the_submenu = GetSubMenu(the_menu, 7);
        EnableMenuItem(the_submenu, 0x9c4b, 0);
        EnableMenuItem(the_submenu, 0x9c4c, 0);
        EnableMenuItem(the_submenu, 0x9c4d, 0);
        the_submenu = GetSubMenu(the_menu, 8);
        EnableMenuItem(the_submenu, 0x9c4f, 0);
        EnableMenuItem(the_submenu, 0x9c5f, 0);
    }
}
