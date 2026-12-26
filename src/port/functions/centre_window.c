/* Replaces src/game/functions/centre_window.c.
 *
 * Changed: a message appears in the middle of the game and not of the first screen, unless the game has its original size.
 */
#include "../../platform/options.h"
struct rect16 {
    int left;
    int top;
    int right;
    int bottom;
};

__declspec(dllimport) int __stdcall GetClientRect(int, struct rect16 *);
__declspec(dllimport) int __stdcall GetWindowRect(int, struct rect16 *);
__declspec(dllimport) int __stdcall GetSystemMetrics(int);
__declspec(dllimport) int __stdcall GetDesktopWindow();
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

void centre_window(int handle, int other_handle)
{
    struct rect16 rect;
    struct rect16 the_rect;

    GetClientRect(other_handle, &rect);
    GetClientRect(handle, &the_rect);
    the_rect.bottom += GetSystemMetrics(8) * 2;
    the_rect.bottom += GetSystemMetrics(4);
    the_rect.right += GetSystemMetrics(7) * 2;
    if (other_handle != 0 && option(OPTION_SCALE) != 100) {
        /* On the game, which may be on another screen than the first. */
        GetWindowRect(other_handle, &rect);
        SetWindowPos(handle, 0, rect.left + (rect.right - rect.left - the_rect.right) / 2,
            rect.top + (rect.bottom - rect.top - the_rect.bottom) / 3, 0, 0, 1);
        return;
    }
    GetClientRect(GetDesktopWindow(), &rect);
    SetWindowPos(handle, 0, (rect.right - the_rect.right) / 2, (rect.bottom - the_rect.bottom) / 3, 0, 0, 1);
}
