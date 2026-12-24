/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f6460.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

int find_window(int kind);
int helicopter_view_title(char *text);

void refresh_helicopter_title(void)
{
    int window;
    CHAR text [200];

    helicopter_view_title(text);
    window = find_window(1);
    if (window != -1) {
        SetWindowTextA(*(HWND *)((int)&windows[window].handle), text);
    }
}
