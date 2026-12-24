/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051a3e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "result.h"
#include "team.h"
#include "car.h"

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
extern int unused_12;
extern char text_colour;
extern short page_context;
extern char car_incident[];
extern char session_started;
extern int app_instance;
extern char text_buffer[];
extern char team_names;
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width(int text, unsigned int font);
unsigned char * driver_name(int driver);
int retirement_reason(unsigned int incident, char *text);
int sprintf();
int strcpy();

void draw_retirements_list(void)
{
    int the_inner;
    int order_k[39];
    int the_car;
    int zero_2;
    char text_j[152];
    int car;
    int positions_l[39];
    int count_8;
    int r;
    int times_8[39];
    int b;
    int swap_3;
    int time_swap_9;

    car = 0;
    zero_2 = 0;
    count_8 = 0;
    if (page_context == 10) {
        strcpy(text_j, load_text(0x23ae));
    }
    else {
        strcpy(text_j, load_text(0x2323));
    }
    text_colour = 10;
    draw_centred_text(text_j, 0x140, 0x3f, 9);
    text_colour = 0xe0;
    draw_centred_text(text_j, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    draw_text(load_text(0x1b99), 7, 0x88, 0);
    draw_text(load_text(0x1b99), 0x145, 0x88, 0);
    draw_text(load_text(0x1b9a), 0x8e, 0x88, 0);
    draw_text(load_text(0x1b9a), 0x1cc, 0x88, 0);
    draw_text(load_text(0x1b9b), 0xe4, 0x88, 0);
    draw_text(load_text(0x1b9b), 0x223, 0x88, 0);
    draw_text(load_text(0x1b9c), 0x125, 0x88, 0);
    draw_text(load_text(0x1b9c), 0x263, 0x88, 0);
    for (car = 0; car < 0x27; car = car + 1) {
        order_k[car] = car;
        if (((cars[car].status == STATUS_RACE) ||
            (cars[car].status == STATUS_OUT_OF_RACE)) == 0) {
            times_8[car] = -3;
            positions_l[car] = -3;
        }
        else {
            count_8 = count_8 + 1;
            times_8[car] =
                (race_times[car].time[SECONDS] * 100) +
                race_times[car].time[HOURS] * 360000 +
                race_times[car].time[MINUTES] * 6000 +
                (int)race_times[car].time[FRACTION] / 100;
            positions_l[car] = (int)race_times[car].laps;
        }
    }
    for (car = 0; car < 0x26; car = car + 1) {
        the_inner = 0;
        goto inner_test;
    inner_increment:
        the_inner = the_inner + 1;
    inner_test:
        if (the_inner < 0x26) {
            if (positions_l[the_inner] < positions_l[the_inner + 1]) {
                time_swap_9 = times_8[the_inner + 1];
                times_8[the_inner + 1] = times_8[the_inner];
                times_8[the_inner] = time_swap_9;
                swap_3 = positions_l[the_inner + 1];
                positions_l[the_inner + 1] = positions_l[the_inner];
                positions_l[the_inner] = swap_3;
                swap_3 = order_k[the_inner + 1];
                order_k[the_inner + 1] = order_k[the_inner];
                order_k[the_inner] = swap_3;
                goto inner_increment;
            }
            if ((positions_l[the_inner + 1] == positions_l[the_inner]) &&
                (times_8[the_inner + 1] < times_8[the_inner])) {
                time_swap_9 = times_8[the_inner + 1];
                times_8[the_inner + 1] = times_8[the_inner];
                times_8[the_inner] = time_swap_9;
                swap_3 = positions_l[the_inner + 1];
                positions_l[the_inner + 1] = positions_l[the_inner];
                positions_l[the_inner] = swap_3;
                swap_3 = order_k[the_inner + 1];
                order_k[the_inner + 1] = order_k[the_inner];
                order_k[the_inner] = swap_3;
                goto inner_increment;
            }
        inner_bottom:
            goto inner_increment;
        }
    }
    if (session_started == 0) {
        for (car = 0; qualifying_times.count > car; car = car + 1) {
            order_k[car] = (int)qualifying_times.rows[car].car;
        }
    }
    for (car = 0; car < count_8; car = car + 1) {
        if (car >= 0xd) {
            b = 0x145;
        }
        else {
            b = 7;
        }
        r = (car >= 0xd ? (car - 0xd) << 4 : car << 4) + 0x98;
        the_car = order_k[car];
        text_colour = 0xb;
        if (cars[the_car].state == CAR_OUT) {
            text_colour = 100;
        }
        if (teams[cars[the_car].team].control == 1) {
            text_colour = 0xdc;
        }
        sprintf(text_j, "%.2d.", car + 1);
        draw_text(text_j, b, r, 0);
        draw_text(driver_name((int)race_times[the_car].driver), b + 0x16, r, 0);
        draw_text(&team_names +
            (unsigned int)teams[race_times[the_car].team].name * 0x14
            , b + 0x87, r, 0);
        if (cars[the_car].state == CAR_OUT) {
            retirement_reason((int)(char)car_incident[the_car], text_j);
        }
        else {
            sprintf(text_j, load_text(0x2333));
        }
        draw_text(text_j, b + 0xdf, r, 0);
        sprintf(text_j, "%d", (unsigned int)cars[the_car].lap);
        draw_text(text_j, b + 0x12e - text_width(text_j, 0), r, 0);
    }
}
