/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049fa30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "car.h"
#include "team.h"

extern unsigned short race_flags;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
int text_width(int text, unsigned int font);
unsigned char * driver_name(int driver);
int car_in_place(int place);

void clear_team_times(void)
{
    int the_place;
    int this_row_count;
    int other_car;
    int b;

    the_place = 0;
    b = 0x20;
    if ((race_flags & 8) != 0) {
        this_row_count = 3;
    }
    else {
        this_row_count = 6;
    }
    text_colour = 10;
    goto row_loop_test;
row_loop_increment:
    the_place = the_place + 1;
row_loop_test:
    if (the_place < this_row_count) {
        {
            b = b + 0xf;
            other_car = car_in_place(the_place);
            draw_text(driver_name((int)cars[other_car].driver), 0x2e, b, 0);
            draw_text(load_text(0x1c02), 0x11c - text_width(load_text(0x1c02), 0), b, 0);
            draw_text(&team_names +
                (unsigned int)teams[cars[other_car].team].name * 0x14, 0x9f,
                b, 0);
            if (the_place != 0) {
                draw_text(load_text(0x1c03), 0x10e - text_width(load_text(0x1c03), 0), b, 0);
            }
            draw_number(the_place + 1, 0x21, b, 0);
        }
        goto row_loop_increment;
    }
row_loop_done:
    draw_text(load_text(0x1c04), 0x10e - text_width(load_text(0x1c04), 0), 0x2f, 0);
}
