/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00485790.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "car.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern unsigned char session_type;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int app_instance;
extern unsigned int shown_car;
int draw_text();
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
unsigned char * driver_name(int driver);
int shade_area(int x, int y, int width, int height, int shade);
int car_number(int car);
int sprintf();

void draw_car_details_panel(void)
{
    int i;
    int k;
    char this_text[100];
    int this_height;
    int the_width;

    the_width = 0x6e;
    this_height = 0x44;
    i = (int)cars[shown_car].x + 0x14;
    k = (int)cars[shown_car].y + 0x14;
    if (i + the_width >= 0x27f) {
        i = 0x27f - the_width;
    }
    if (k + this_height >= 0x19a) {
        k = 0x19a - this_height;
    }
    if (session_type != 5) {
        this_height = this_height - 0x10;
    }
    shade_area(i, k, the_width, this_height, 0x700);
    draw_bevel(i, k, i + the_width, k + this_height, 10, 10, 0);
    i = i + 3;
    if (teams[cars[shown_car].team].control == 1) {
        text_colour = 0x19;
    }
    else {
        text_colour = 0xa;
    }
    if (teams[cars[shown_car].team].control == 1) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    k = k + 3;
    draw_text(driver_name((int)cars[shown_car].driver), i, k, 0);
    k = k + 0x10;
    draw_text(&team_names +
        (unsigned int)teams[cars[shown_car].team].name * 0x14,
        i, k, 0);
    sprintf(this_text, load_text(0x25e6), car_number(shown_car));
    k = k + 0x10;
    draw_text(this_text, i, k, 0);
    if (session_type == 5) {
        if (((cars[shown_car].state == CAR_IN_PIT_LANE) ||
            (cars[shown_car].state == CAR_IN_PIT)) ||
            (cars[shown_car].state == CAR_IN_PITS_UNUSED)) {
            sprintf(this_text, load_text(0x3b99));
        }
        else {
            sprintf(this_text, load_text(0x25e7), cars[shown_car].position + 1);
        }
        k = k + 0x10;
        draw_text(this_text, i, k, 0);
    }
}
