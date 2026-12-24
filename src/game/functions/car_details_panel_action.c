/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00485b50.

#include "car.h"

extern int unused_0;
extern int unused_1;
extern int shown_car;
extern short car_count;
extern int panel_control;
extern int active_control;
int close_panel(unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int pick_car_with_mouse(void);
int show_car_details_panel(unsigned int car);
unsigned int car_is_drawn(int car);
int redraw_window(int window);
int find_window(int kind);
int push_window(int window);
int pop_window(void);
int car_number(int car);

void car_details_panel_action(void)
{
    int selection_2;
    int threshold;
    int number;
    int this_original;

    this_original = shown_car > 0 ? shown_car : 0;
    selection_2 = 0;
    threshold = 0;
    push_window(0);
    close_panel(4);
    if (panel_control == 0) {
        shown_car = -1;
        active_control = 1;
        pick_car_with_mouse();
    }
    else if (panel_control == 0x3df) {
        number = car_number(this_original);
        threshold = -1;
        for (shown_car = 0; shown_car < car_count; shown_car = shown_car + 1) {
            if (car_is_drawn(shown_car) != 0) {
                if (car_number(shown_car) < number) {
                    if (threshold < car_number(shown_car)) {
                        selection_2 = shown_car;
                        threshold = (int)cars[shown_car].position;
                    }
                }
            }
        }
        if (threshold == -1) {
            selection_2 = this_original;
        }
        show_car_details_panel(selection_2);
    }
    else if (panel_control == 0x3e0) {
        threshold = 9999;
        number = car_number(this_original);
        for (shown_car = 0; shown_car < car_count; shown_car = shown_car + 1) {
            if (car_is_drawn(shown_car) != 0) {
                if (number < car_number(shown_car)) {
                    if (car_number(shown_car) < threshold) {
                        selection_2 = shown_car;
                        threshold = (int)cars[shown_car].position;
                    }
                }
            }
        }
        if (threshold == 9999) {
            selection_2 = this_original;
        }
        show_car_details_panel(selection_2);
    }
    else if (panel_control == 3) {
        threshold = -1;
        for (shown_car = 0; shown_car < car_count; shown_car = shown_car + 1) {
            if (((car_is_drawn(shown_car) != 0) &&
                ((cars[shown_car].position) <
                cars[this_original].position)) &&
                (threshold < cars[shown_car].position)) {
                selection_2 = shown_car;
                threshold = cars[shown_car].position;
            }
        }
        if (threshold == -1) {
            selection_2 = this_original;
        }
        show_car_details_panel(selection_2);
    }
    else if (panel_control == 4) {
        threshold = 9999;
        for (shown_car = 0; shown_car < car_count; shown_car = shown_car + 1) {
            if (((car_is_drawn(shown_car) != 0) &&
                (cars[this_original].position <
                (cars[shown_car].position))) &&
                (cars[shown_car].position < threshold)) {
                selection_2 = shown_car;
                threshold = cars[shown_car].position;
            }
        }
        if (threshold == 9999) {
            selection_2 = this_original;
        }
        show_car_details_panel(selection_2);
    }
    if (shown_car == -1) {
        show_area(0, 0, 0x280, 0x1cc);
        redraw_window(find_window(1));
    }
    pop_window();
}
