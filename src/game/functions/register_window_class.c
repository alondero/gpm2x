/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f4a50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int window_place_count;
extern unsigned int class_instance;
extern unsigned int last_window_place;
extern char child_class_name[];
LRESULT child_window_message();

void register_window_class(void)
{
    WNDCLASSA window_class;

    window_class.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    window_class.hIcon = LoadIconA(class_instance, "APPICON");
    window_class.lpszMenuName = (LPCSTR)0x0;
    window_class.lpszClassName = child_class_name;
    window_class.hbrBackground = (HBRUSH)0x6;
    window_class.hInstance = class_instance;
    window_class.style = 0x1003;
    window_class.lpfnWndProc = (void *)child_window_message;
    window_class.cbWndExtra = 0;
    window_class.cbClsExtra = 0;
    RegisterClassA(&window_class);
    last_window_place = 0;
    window_place_count = 0;
}
