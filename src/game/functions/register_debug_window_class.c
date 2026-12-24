/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8f80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int main_window;
extern char debug_class_name[];
LRESULT debug_window_message();

unsigned int register_debug_window_class(HINSTANCE instance)
{
    WNDCLASSA window_class;

    if (instance == (HINSTANCE)0x0) {
        instance = (HINSTANCE)GetWindowLongA(main_window, -6);
    }
    window_class.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    window_class.hIcon = (HICON)GetClassLongA(main_window, -0xe);
    window_class.lpszMenuName = MAKEINTRESOURCE(0x6d);
    window_class.lpszClassName = debug_class_name;
    window_class.hbrBackground = (HBRUSH)0x6;
    window_class.hInstance = instance;
    window_class.style = 0x1003;
    window_class.lpfnWndProc = (void *)debug_window_message;
    window_class.cbWndExtra = 0;
    window_class.cbClsExtra = 0;
    return RegisterClassA(&window_class);
}
