/* Replaces src/game/functions/register_window_class.c.
 *
 * Changed: messages for the race windows pass through src/platform/view.c, which shows them in any size.
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int window_place_count;
extern unsigned int class_instance;
extern unsigned int last_window_place;
extern char child_class_name[];
#include "../../platform/view.h"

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
    window_class.lpfnWndProc = view_child_proc;
    window_class.cbWndExtra = 0;
    window_class.cbClsExtra = 0;
    RegisterClassA(&window_class);
    last_window_place = 0;
    window_place_count = 0;
}
