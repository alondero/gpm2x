/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005050f0.

#include "network_state.h"
#include "text.h"

extern char chat_class_name[];
extern char text_buffer[];
extern int app_instance;
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);
__declspec(dllimport) int __stdcall InsertMenuA(int, int, int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
void __stdcall DragAcceptFiles(int, int);

int create_chat_window(void)
{
    int the_result;
    int y;
    int h;
    int menu_2;
    int i;
    int j;

    j = 10;
    y = 10;
    i = 0x12c;
    h = 0xc8;
    network.chat_window = CreateWindowExA(0, chat_class_name, network.title, 0xf0000, j, y, i, h, 0, 0, network.instance, 0);
    menu_2 = GetSystemMenu(network.chat_window, 0);
    the_result = InsertMenuA(menu_2, 6, 0xc00, 0, "");
    the_result = InsertMenuA(menu_2, 6, 0x400, 1, load_text(0x3b89));
    ShowWindow(network.chat_window, 5);
    DragAcceptFiles(network.chat_edit_box, 1);
    return network.chat_window;
}
