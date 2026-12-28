/* Replaces src/game/functions/show_message_window.c.
 *
 * Changed: with the option modern_messages the message is a notice that goes by itself (src/platform/messages.h).
 */
#include "network_state.h"
#include "message_window.h"

extern char message_class_name[];
int strcpy();
int message_notice(const char *text, const char *title);
__declspec(dllimport) int __stdcall InvalidateRect(int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, char *);
__declspec(dllimport) int __stdcall CreateWindowExA(int, char *, char *, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

int show_message_window(char *copy, char *title)
{
    if (message_notice(copy, title)) {
        return 0; /* no caller does anything with the window */
    }
    strcpy(message_window.text, copy);
    if (message_window.window != 0) {
        InvalidateRect(message_window.window, 0, 1);
        SetWindowTextA(message_window.window, title);
    } else {
        message_window.window = CreateWindowExA(0, message_class_name, title, 0xc40000, 0, 0, 0x190, 0x64, 0, 0, network.instance, 0);
    }
    ShowWindow(message_window.window, 5);
    BringWindowToTop(message_window.window);
    SetWindowPos(message_window.window, -1, 0, 0, 0, 0, 3);
    return message_window.window;
}
