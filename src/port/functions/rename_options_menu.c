/* Replaces src/game/functions/rename_options_menu.c.
 *
 * Changed: the original reads the local variable menu before it has a value. It starts as 0 here, which leaves the
 * menu alone like any number that is no menu.
 */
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
    int menu = 0;

    menu_8 = GetSystemMenu(main_window, 0);
    ModifyMenuA(menu, 7, 0x401, 0, load_text(0x2523));
}
