/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504db0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "message_window.h"

extern unsigned int class_instance;
extern unsigned int main_window;
extern char message_class_name[];
extern char chat_class_name[];
int chat_edit_proc();
LRESULT message_window_proc();
int empty_window_proc();
LRESULT chat_window_message();

unsigned int register_chat_classes(HINSTANCE instance)
{
    LONG this_temp;
    unsigned int atom;
    WNDCLASSA the_window_class;
    HWND the_hWnd;

    if (instance == (HINSTANCE)0x0) {
        instance = (HINSTANCE)GetWindowLongA(network.window, -6);
    }
    the_hWnd = CreateWindowExA(0, "EDIT", " ", 0x40000000, 0, 0, 0, 0, main_window, (HMENU)0x0,
        class_instance, (LPVOID)0x0);
    this_temp = GetWindowLongA(the_hWnd, -4);
    network.old_edit_proc = this_temp;
    the_window_class.lpfnWndProc = (void *)chat_edit_proc;
    the_window_class.hInstance = class_instance;
    the_window_class.lpszMenuName = (LPCSTR)0x0;
    the_window_class.lpszClassName = "myedit";
    the_window_class.style = GetClassLongA(the_hWnd, -0x1a);
    the_window_class.cbClsExtra = GetClassLongA(the_hWnd, -0x14);
    the_window_class.cbWndExtra = GetClassLongA(the_hWnd, -0x12);
    the_window_class.hIcon = (HICON)GetClassLongA(the_hWnd, -0xe);
    the_window_class.hCursor = (HCURSOR)GetClassLongA(the_hWnd, -0xc);
    the_window_class.hbrBackground = (HBRUSH)GetClassLongA(the_hWnd, -10);
    DestroyWindow(the_hWnd);
    atom = RegisterClassA(&the_window_class);
    the_window_class.hIcon = (HICON)GetClassLongA(network.window, -0xe);
    the_window_class.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    the_window_class.lpszMenuName = (LPCSTR)0x0;
    the_window_class.lpszClassName = message_class_name;
    the_window_class.hbrBackground = GetStockObject(1);
    the_window_class.hInstance = instance;
    the_window_class.style = 0x1003;
    the_window_class.lpfnWndProc = (void *)message_window_proc;
    the_window_class.cbWndExtra = 0;
    the_window_class.cbClsExtra = 0;
    RegisterClassA(&the_window_class);
    message_window.window = 0;
    the_window_class.hIcon = (HICON)GetClassLongA(network.window, -0xe);
    the_window_class.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_WAIT);
    the_window_class.lpszMenuName = (LPCSTR)0x0;
    the_window_class.lpszClassName = "NullClass";
    the_window_class.hbrBackground = (HBRUSH)0x6;
    the_window_class.hInstance = instance;
    the_window_class.style = 0x1003;
    the_window_class.lpfnWndProc = (void *)empty_window_proc;
    the_window_class.cbWndExtra = 0;
    the_window_class.cbClsExtra = 0;
    RegisterClassA(&the_window_class);
    the_window_class.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    the_window_class.hIcon = (HICON)GetClassLongA(network.window, -0xe);
    the_window_class.lpszMenuName = (LPCSTR)0x0;
    the_window_class.lpszClassName = chat_class_name;
    the_window_class.hbrBackground = GetStockObject(1);
    the_window_class.hInstance = instance;
    the_window_class.style = 0x1003;
    the_window_class.lpfnWndProc = (void *)chat_window_message;
    the_window_class.cbWndExtra = 0;
    the_window_class.cbClsExtra = 0;
    return RegisterClassA(&the_window_class);
}
