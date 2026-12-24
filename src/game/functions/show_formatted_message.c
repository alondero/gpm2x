/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00402cb0.
#include <windows.h>

extern char app_title[];
extern HWND main_window;
int show_message();

int show_formatted_message(char *format, ...)
{
    char text[128];

    wvsprintfA(text, format, (va_list)(&format + 1));
    show_message(main_window, text, app_title, 0x2030);
    return 0;
}
