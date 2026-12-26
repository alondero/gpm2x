/* Replaces src/game/functions/create_window.c.
 *
 * Changed: the inside of the window gets the size that the caller asked for. The original worked with the frames of
 * Windows 95, and those of today would cover the edges of the picture. src/platform/view.c then shows it in any size.
 */

#include "window.h"
#include "window_place.h"

extern char child_class_name[];
extern int window_draw_calls[];
extern int main_window_x;
extern int main_window_y;
extern int main_window_width;
extern int main_window_height;
extern int class_instance;
extern int main_window;
extern int current_window;
extern int activate_window();
extern int find_window_place();
extern int windows_has_new_shell();
extern void view_open(int window, int kind, int width, int height);
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall GetSystemMetrics(int);
__declspec(dllimport) int __stdcall GetVersion(void);
__declspec(dllimport) int __stdcall ShowWindow(int, int);

int create_window(int window, int kind, struct place *place, int flags, int title, int draw)
{
    int window_x;
    int place_or_width_9;
    int windows_version_7;
    int window_y;
    int the_height;
    struct place *wanted_place;
    int style;
    int asked_width;
    int asked_height;
    struct place default_place;

    place_or_width_9 = 0xf0;
    the_height = 0xf0;
    window_x = -0x80000000;
    window_y = -0x80000000;
    default_place.x = -0x80000000;
    default_place.y = -0x80000000;
    default_place.width = 0xf0;
    default_place.height = 0xf0;
    if (windows[window].handle == 0) {
        asked_width = place != 0 ? place->width : default_place.width;
        asked_height = place != 0 ? place->height : default_place.height;
        place_or_width_9 = find_window_place(kind);
        if (place_or_width_9 != -1) {
            wanted_place = &window_places[place_or_width_9].place;
            windows_version_7 = GetVersion();
            if ((unsigned char)windows_version_7 >= 4 || (unsigned char)(((unsigned short)windows_version_7 >> 8) & 0xff) == 0x5f) {
                wanted_place->width += GetSystemMetrics(7) * 2;
                wanted_place->height += GetSystemMetrics(8) * 2;
            }
            else {
                wanted_place->width -= GetSystemMetrics(7);
                wanted_place->height -= GetSystemMetrics(8);
            }
            windows_version_7 = (unsigned int)(windows_version_7 & 0xffff) >> 8 & 0xff;
        }
        else {
            wanted_place = &default_place;
            if (place != 0) {
                wanted_place->x = place->x;
                wanted_place->y = place->y;
                wanted_place->width = place->width;
                wanted_place->height = place->height;
            }
            if (windows_has_new_shell() == 0) {
                wanted_place->width -= 4;
                wanted_place->height -= 2;
            }
        }
        window_x = wanted_place->x;
        window_y = wanted_place->y;
        place_or_width_9 = wanted_place->width;
        the_height = wanted_place->height;
        main_window_x = window_x;
        main_window_y = window_y;
        main_window_width = place_or_width_9;
        main_window_height = the_height;
        if ((flags & 0x10) != 0) {
            place_or_width_9 += GetSystemMetrics(5) * 2;
            the_height += GetSystemMetrics(6);
        }
        else {
            place_or_width_9 += GetSystemMetrics(7) * 2;
            the_height += GetSystemMetrics(8) * 2;
            the_height -= GetSystemMetrics(6);
        }
        the_height += GetSystemMetrics(4);
        if ((flags & 0x20) != 0 && place != 0) {
            if ((flags & 0x10) != 0) {
                place->width += GetSystemMetrics(5) * 2;
                place->height += GetSystemMetrics(6);
            }
            else {
                place->width += GetSystemMetrics(7) * 2;
                place->height += GetSystemMetrics(8) * 2;
                place->height -= GetSystemMetrics(6);
            }
            place->height += GetSystemMetrics(4);
            windows[window].width = place->width;
            windows[window].height = place->height;
        }
        else {
            windows[window].width = 0x27e;
            windows[window].height = 0x1cc;
        }
        style = 0xcf0000;
        if ((flags & 0x10) != 0) {
            style &= -0x50001;
        }
        if ((flags & 0x40) != 0) {
            style &= -0x80001;
        }
        if ((flags & 0x80) != 0) {
            style &= -0x20001;
        }
        windows[window].handle = CreateWindowExA(0, child_class_name, title, style, window_x, window_y, place_or_width_9, the_height, main_window, 0, class_instance, 0);
        windows[window].previous = current_window;
        view_open(windows[window].handle, kind, asked_width, asked_height);
        window_draw_calls[window] = draw;
    }
    if (windows[window].handle != 0) {
        windows[window].kind = kind;
        ShowWindow(windows[window].handle, 1);
        activate_window(window);
    }
    return windows[window].handle;
}
