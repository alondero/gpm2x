/* Replaces src/game/functions/show_help.c.
 *
 * Changed: shows the keys. The original opens GPMHELP.HLP, but Windows has had no program for such files since 2015.
 */
#include "../../platform/options.h"
#include "../../platform/shortcuts.h"
#include <windows.h>

extern char help_file_name[];
extern HWND main_window;

void show_help()
{
    if (option(OPTION_SHORTCUTS)) {
        MessageBoxA((HWND)main_window, shortcut_help, "Keys", MB_OK);
        return;
    }
    WinHelpA(main_window, help_file_name, 3, 0);
}
