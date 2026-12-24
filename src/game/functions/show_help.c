/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040a750.
#include <windows.h>

extern char help_file_name[];
extern HWND main_window;

void show_help()
{
    WinHelpA(main_window, help_file_name, 3, 0);
}
