/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f6650.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"
#include "car.h"

extern short focus_car;
extern unsigned short view_follows_focus;
extern short view_car;
extern int memory_dc;
int show_page(int flags);
int find_window(int kind);
int paint_window(int window, int x, int y, int width, int height, unsigned char flags);
int push_window(unsigned int window);
int pop_window(void);
int car_is_running(int car);

void draw_helicopter_view(void)
{
    int this_flag;
    int car;
    int width_9;
    RECT the_rect;
    int window_2;
    int y_3;
    int x_3;
    int height_2;

    this_flag = 1;
    window_2 = find_window(1);
    if ((0 < window_2) && (windows[window_2].in_use != 0)) {
        GetClientRect(*(HWND *)((int)&windows[window_2].handle), &the_rect);
        the_rect.right = the_rect.right - the_rect.left;
        the_rect.bottom = the_rect.bottom - the_rect.top;
        car = (int)focus_car;
        if ((view_follows_focus == 0) && (car_is_running((int)view_car) == 1)) {
            car = (int)view_car;
        }
        x_3 = (int)cars[car].x -
            (the_rect.right / 4);
        y_3 = (int)cars[car].y -
            (the_rect.bottom / 4);
        if (x_3 < 0) {
            x_3 = 0;
        }
        if (y_3 < 0) {
            y_3 = 0;
        }
        width_9 = the_rect.right / 2;
        height_2 = the_rect.bottom / 2;
        if (width_9 + x_3 >= 640) {
            x_3 = 0x280 - width_9;
        }
        if (height_2 + y_3 >= 400) {
            y_3 = 400 - height_2;
        }
        if (*(unsigned char *)windows[0].framebuffer == 0) {
            if (push_window(0) == -1) {
                this_flag = 0;
            }
            show_page(0);
            if (this_flag != 0) {
                pop_window();
            }
        }
        memory_dc = windows[0].memory_dc;
        paint_window(window_2, x_3, y_3, width_9, height_2, 6);
        memory_dc = windows[window_2].memory_dc;
    }
}
