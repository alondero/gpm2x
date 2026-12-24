/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00494590.

#include "network_state.h"
#include "window.h"
#include "car.h"

extern char draw_race_page[];
extern short car_count;
extern short race_view_on;
extern int show_area();
extern int draw_car_on_track();
extern int restore_track_area();
extern int restore_area();
extern int car_is_running();

void draw_cars_on_track(int clear_first, int redraw)
{
    int y_2;
    int the_right_edge;
    int the_count;
    int x_2;
    int bottom_edge;
    int this_car;
    int j;
    int i;

    the_count = 0;
    x_2 = 0x27f;
    the_right_edge = 0;
    y_2 = 0x1cb;
    bottom_edge = 0;
    if (race_view_on == 0 || windows[0].page_draw != (int)draw_race_page) {
    }
    else {
        if (network.mode != 0 && network.player != 0) {
            restore_track_area();
        }
        else {
            for (this_car = 0; car_count > this_car; this_car++) {
                if (clear_first != 0 && car_is_running(this_car) != 0 && cars[this_car].hidden == 0) {
                    i = cars[this_car].x - 4;
                    j = cars[this_car].y - 4;
                    i = (i < 0x26a ? i : 0x26a) > 0 ? (i < 0x26a ? i : 0x26a) : 0;
                    j = (j < 0x1ba ? j : 0x1ba) > 0 ? (j < 0x1ba ? j : 0x1ba) : 0;
                    restore_area(i, j, 0x16, 0x12);
                }
                else {
                    restore_area(cars[this_car].x, cars[this_car].y, 8, 8);
                }
            }
        }
        for (this_car = 0; car_count > this_car; this_car++) {
            if (draw_car_on_track(this_car) != 0) {
                x_2 = cars[this_car].x < x_2 ? cars[this_car].x : x_2;
                the_right_edge = cars[this_car].x + 8 > the_right_edge ? cars[this_car].x + 8 : the_right_edge;
                y_2 = cars[this_car].y < y_2 ? cars[this_car].y : y_2;
                bottom_edge = cars[this_car].y + 8 > bottom_edge ? cars[this_car].y + 8 : bottom_edge;
                the_count++;
            }
        }
        if (redraw != 0) {
            show_area(x_2, y_2, the_right_edge - x_2, bottom_edge - y_2);
        }
    }
}
