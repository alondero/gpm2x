/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005185e0.

#include "text.h"
#include "track.h"
#include "result.h"
#include "car.h"

extern short pit_board_minutes;
extern short car_count;
extern short pit_board_seconds;
extern short pit_board_fraction;
extern unsigned char session_type;
extern int page_choice_1;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int load_backdrop();
extern int draw_big_letters();
extern int car_number();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_pit_board_panel(void)
{
    int car_4;
    int other_car_7;
    int the_minutes;
    int q;
    int car_3;
    int a;
    int unread_9;
    int fraction_6;
    int position_6;
    char text_j[200];
    int this_seconds;

    a = 0x80;
    q = 0x15a;
    unread_9 = 0x15a;
    other_car_7 = 0;
    car_4 = -1;
    car_3 = -1;
    pit_board_minutes = last_lap_times[page_choice_1].time[MINUTES];
    pit_board_seconds = last_lap_times[page_choice_1].time[SECONDS];
    pit_board_fraction = last_lap_times[page_choice_1].time[FRACTION];
    load_backdrop("pitboard.pcx", 0x34);
    text_colour = 0xb;
    draw_big_letters((int)session_track.name, a, q);
    sprintf((int)text_j, load_text(0x23bd), car_number(page_choice_1));
    q += 0x19;
    draw_big_letters((int)text_j, a, q);
    if (session_type == 5) {
        position_6 = cars[page_choice_1].position + 1;
        sprintf((int)text_j, load_text(0x23be), position_6);
        q += 0x1b;
        draw_big_letters((int)text_j, a, q);
    }
    else {
        q += 0x1b;
    }
    the_minutes = last_lap_times[page_choice_1].time[MINUTES];
    this_seconds = last_lap_times[page_choice_1].time[SECONDS];
    fraction_6 = last_lap_times[page_choice_1].time[FRACTION];
    sprintf((int)text_j, load_text(0x23bf), the_minutes, this_seconds, fraction_6);
    q += 0x1a;
    draw_big_letters((int)text_j, a, q);
    position_6 = cars[page_choice_1].position;
    for (other_car_7 = 0; car_count > other_car_7; other_car_7++) {
        if (cars[other_car_7].position == position_6 - 1) {
            car_4 = other_car_7;
        }
        else {
            if (cars[other_car_7].position == position_6 + 1) {
                car_3 = other_car_7;
            }
        }
    }
    a = 0xd8;
    q = 0x158;
    if (car_4 != -1 && session_type == 5) {
        sprintf((int)text_j, load_text(0x23c0), car_number(car_4));
    }
    else {
        sprintf((int)text_j, load_text(0x23c2));
    }
    q += 0x1b;
    draw_big_letters((int)text_j, a, q);
    if (car_3 != -1 && session_type == 5) {
        sprintf((int)text_j, load_text(0x23c1), car_number(car_3));
    }
    else {
        sprintf((int)text_j, load_text(0x23c3));
    }
    q += 0x1b;
    draw_big_letters((int)text_j, a, q);
}
