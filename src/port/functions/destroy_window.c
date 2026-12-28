/* Replaces src/game/functions/destroy_window.c.
 *
 * Changed: the paint layer stops watching the framebuffer of the window before it is freed (src/port/livery.c).
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"
#include "race_action.h"
#include "../../platform/paint.h"

extern unsigned int page_draw;
extern unsigned int helicopter_view_on;
int free_memory_dc(HDC dc);
int play_race_tune(void);
int draw_race_page(void);
int draw_race_buttons(unsigned int unused_button, int redraw);
int activate_window(int window);
int close_window(int window);
int find_window(int kind);
int send_race_action(unsigned int must_be_kept, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);

void destroy_window(int window)
{
    if (window != 0) {
        paint_close((unsigned char *)windows[window].framebuffer);
        free_memory_dc(windows[window].memory_dc);
        GlobalFree(*(HGLOBAL *)(&windows[window].saved_screen_memory));
        windows[window].saved_screen_memory = 0;
        windows[window].saved_screen = 0;
        DestroyWindow(*(HWND *)((int)&windows[window].handle));
        windows[window].in_use = 0;
        windows[window].handle = 0;
        switch(windows[window].kind) {
        case 3:
            close_window(find_window(7));
            send_race_action(0, 0, ACTION_STOP_WATCHING, 1, 0);
            break;
        case 1:
            helicopter_view_on = 0;
            play_race_tune();
            send_race_action(0, 0, ACTION_STOP_WATCHING, 4, 0);
            break;
        case 6:
            send_race_action(0, 0, ACTION_STOP_WATCHING, 2, 0);
            break;
        case 5:
            send_race_action(0, 0, ACTION_STOP_WATCHING, 3, 0);
            break;
        case 7:
            close_window(find_window(3));
            send_race_action(0, 0, ACTION_STOP_WATCHING, 5, 0);
            break;
        case 2:
        case 4:
            break;
        }
        activate_window(0);
        if (((page_draw == draw_race_page) && (1 <= windows[window].kind)) &&
            (windows[window].kind <= 6)) {
            draw_race_buttons(0xff, 1);
        }
    }
}
