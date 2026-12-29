/* Tests run side by side on one desktop, so a test must find only the windows of its own process. */
#ifndef GPM2X_OWN_WINDOW_H
#define GPM2X_OWN_WINDOW_H

#include <windows.h>

static HWND own_window(const char *kind)
{
    HWND window = NULL;
    DWORD process;

    while ((window = FindWindowExA(NULL, window, kind, NULL)) != NULL) {
        GetWindowThreadProcessId(window, &process);
        if (process == GetCurrentProcessId()) {
            return window;
        }
    }
    return NULL;
}

#endif
