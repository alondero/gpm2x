/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f6ac0.

#include "window.h"

extern int course_mark_drawn;
extern short focus_car;
extern int current_window;
int fill_area(int x, int y, int width, int height, int colour);
int draw_race_name_bar(void);
int find_window(int kind);
int draw_course(void);
int draw_car_on_course(int car, int show);
int push_window(int window);
int pop_window(void);

void draw_course_window(void)
{
    int window_2;
    int flag;

    window_2 = find_window(7);
    flag = 1;
    if (window_2 != -1) {
        if (push_window(window_2) == -1) {
            flag = 0;
        }
        if ((windows[current_window].in_use != 0) &&
            (windows[current_window].handle != 0)) {
            draw_race_name_bar();
            fill_area(0x1a, 0x22, 0x108, 0x8a, 10);
            course_mark_drawn = 0;
            draw_course();
            draw_car_on_course((int)focus_car, 0xe0, 0);
        }
        if (flag != 0) {
            pop_window();
        }
    }
}
