/* Replaces src/game/functions/open_window.c.
 *
 * Changed: the paint layer watches the framebuffer of the new window, so that a livery of the player's own is shown
 * there as well (src/port/livery.c).
 */
#define WIN32_LEAN_AND_MEAN
#define WinGGetDIBPointer WinGGetDIBPointer_hidden
#include <windows.h>
#undef WinGGetDIBPointer
#include "window.h"
#include "../../platform/options.h"
#include "../../platform/paint.h"

extern unsigned int framebuffer;
extern unsigned int memory_dc;
extern unsigned int palette;
extern unsigned int window_handle;
extern unsigned int old_bitmap;
extern unsigned char windows_are_shown;
extern unsigned int current_window;
int set_dib_colours(void);
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
HDC create_memory_dc(void);
int start_page(unsigned int draw, unsigned int handler, unsigned int key_handler, int stop_timer);
unsigned int create_window();
int activate_window(int window);
int destroy_window(int window);
int store_window(int window, unsigned int handle);
int restore_window(int window);
int show_whole_window(void);
int FUN_004f8620(void);
int __stdcall WinGGetDIBPointer(int, int);

unsigned int
open_window(int kind, unsigned int place, char *title, unsigned int flags, unsigned int draw,
    unsigned int handler, unsigned int key_handler)
{
    int flag_9;
    int handle_k;
    int other_window;
    HGDIOBJ old_object_2;
    int window_3;
    unsigned char bitmap_details[1064];
    int this_other_window;
    HDC dc_2;

    other_window = 0;
    flag_9 = 1;
    window_3 = current_window;
    for (; other_window < 7; other_window = other_window + 1) {
        if (windows[other_window].in_use == 0) {
            current_window = other_window;
            flag_9 = 0;
            break;
        }
    }
    if (flag_9 != 0) {
        return 0;
    }
    this_other_window = current_window;
    for (other_window = 0; other_window < 7; other_window = other_window + 1) {
        if ((windows[other_window].in_use != 0) &&
            (windows[other_window].kind == kind)) {
            current_window = other_window;
            activate_window(other_window);
            return 0;
        }
    }
    if (current_window == 0) {
        return 0;
    }
    dc_2 = (HDC)create_memory_dc();
    old_object_2 = SelectObject(dc_2, old_bitmap);
    SelectObject(dc_2, old_object_2);
    use_palette(dc_2, palette, 0);
    window_handle = 0;
    memory_dc = dc_2;
    framebuffer = WinGGetDIBPointer(old_object_2, bitmap_details);
    if (option(OPTION_LIVERY_EDITOR)) {
        paint_open((unsigned char *)framebuffer);
    }
    if ((flags & 4) != 0) {
        start_page(draw, handler, key_handler, 0);
    }
    store_window(current_window, 0);
    if (title == (char *)0x0) {
        title = "GPM 2";
    }
    if ((flags & 4) != 0) {
        handle_k = create_window(current_window, kind, place, flags, title, (void *)show_whole_window,
            (void *)FUN_004f8620);
    }
    else if ((flags & 2) != 0) {
        handle_k = create_window(current_window, kind, place, flags, title, draw, handler);
    }
    windows[current_window].kind = kind;
    *(HDC *)((int)&windows[current_window].memory_dc) = dc_2;
    windows[current_window].handle = handle_k;
    windows[current_window].framebuffer = framebuffer;
    windows[current_window].flags = flags;
    windows[current_window].previous = window_3;
    if ((flags & 4) != 0) {
        windows[current_window].control_count = 1;
    }
    else {
        windows[current_window].control_count = 0;
    }
    *(HGLOBAL *)(&windows[current_window].saved_screen_memory) = GlobalAlloc(0, 0x47b80);
    *(LPVOID *)(&windows[current_window].saved_screen) =
        GlobalLock(*(HGLOBAL *)(&windows[current_window].saved_screen_memory));
    set_dib_colours();
    if ((handle_k != 0) && (windows[current_window].memory_dc != 0) &&
        (windows[current_window].framebuffer != 0) &&
        (windows[current_window].saved_screen != 0)) {
        restore_window(current_window);
        if ((flags & 0x100) != 0) {
            windows_are_shown = 0;
        }
        else {
            windows_are_shown = 1;
        }
    }
    else {
        destroy_window(current_window);
        current_window = 0;
    }
    return 1;
}
