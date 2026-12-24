/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00484ef0.

#include "car.h"

extern short race_team;
extern short focus_car;
extern short car_count;
extern unsigned char session_type;
extern char text_colour;
extern char track_clicks;
extern int draw_number();
extern int draw_text();
extern int draw_line();
extern int fill_rectangle();
extern int restore_area();
extern int team_car();
extern int car_is_running();
extern int car_number();

void draw_pick_car_on_track_page(void)
{
    int this_car;
    int x;
    int this_other_car;
    int the_number;
    int colour;
    int the_car;
    int car;
    int colour_4;
    int y;

    the_car = 0;
    car = team_car(0, race_team);
    this_other_car = team_car(1, race_team);
    this_car = team_car(2, race_team);
    if (track_clicks > 0 && session_type != 5) {
        track_clicks = 0;
    }
    restore_area(0, 0, 0x13a, 0xe6);
    for (; car_count > the_car; the_car++) {
        if (car_is_running(the_car) != 0) {
            y = cars[the_car].y;
            x = cars[the_car].x;
            restore_area(x, y, 8, 8);
            text_colour = 0xb;
            if (the_car == car) {
                colour = 0xe0;
            }
            else {
                if (the_car == this_other_car) {
                    colour = 0xdc;
                    text_colour = 0xa;
                }
                else {
                    if (the_car == this_car) {
                        colour = 0xb;
                        text_colour = 0xa;
                    }
                    else {
                        if (cars[focus_car].position < cars[the_car].position) {
                            colour = 0xb4;
                        }
                        else {
                            colour = 0x32;
                        }
                    }
                }
            }
            if (x + 0x13 >= 0x280) {
                x = 0x26d;
            }
            colour_4 = colour + 1;
            draw_line(x + 1, y, x + 0x11, y, colour_4);
            draw_line(x + 1, y + 0xd, x + 0x11, y + 0xd, colour_4);
            draw_line(x, y + 1, x, y + 0xd, colour_4);
            draw_line(x + 0x11, y + 1, x + 0x11, y + 0xd, colour_4);
            fill_rectangle(x + 1, y + 1, x + 0x11, y + 0xc, colour);
            the_number = car_number(the_car);
            if (the_number < 0xa) {
                x += 4;
            }
            draw_number(the_number, x + 3, cars[the_car].y, 0);
            goto LAB_0048531f;
            if (cars[the_car].state == CAR_IN_PIT_LANE || cars[the_car].state == CAR_IN_PIT || cars[the_car].state == CAR_IN_PITS_UNUSED) {
                draw_text("P", x + 7, cars[the_car].y, 0);
            }
            else {
                if (session_type == 5) {
                    if (cars[the_car].position < 9) {
                        x += 4;
                    }
                    draw_number(cars[the_car].position + 1, x + 3, cars[the_car].y, 0);
                }
                else {
                    draw_text("--", x + 3, cars[the_car].y, 0);
                }
            }
        }
    LAB_0048531f:
        ;
    }
}
