/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00517340.

#include "text.h"
#include "coverage.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern char show_next_tv_report[];
extern char shown_tv_text[];
extern int shown_tv_event;
extern unsigned char tv_report;
extern int window_dc;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int memory_dc;
extern int draw_centred_text();
extern int driver_name();
extern int fill_area();
extern int play_commentary();
extern int play_movie();
extern int tv_events_waiting();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
extern int sprintf();
extern int strcmp();
extern int strcpy();

int choose_tv_event(void)
{
    char this_text[300];
    int car_4;
    int team_2;
    int other_car_8;
    int b;
    int this_other_team;
    char movie_picture_path[200];
    int flag_a;

    team_2 = -1;
    this_other_team = -1;
    flag_a = 0;
    do {
        flag_a = 0;
        tv_report = tv_events[shown_tv_event].kind;
        car_4 = tv_events[shown_tv_event].car;
        other_car_8 = tv_events[shown_tv_event].other_car;
        for (b = 0; shown_tv_event > b; b++) {
            if (tv_events[b].kind == tv_report && tv_events[b].car == car_4 && tv_events[b].other_car == other_car_8) {
                flag_a = 1;
            }
        }
        if (flag_a != 0) {
            shown_tv_event++;
            if (tv_events_waiting() <= shown_tv_event) {
                return 0;
            }
        }
    } while (flag_a == 1);
    if (other_car_8 != -1) {
        this_other_team = cars[other_car_8].team;
    }
    if (car_4 != -1) {
        team_2 = cars[car_4].team;
    }
    if (tv_events_waiting() <= shown_tv_event) {
        return 0;
    }
    if (tv_report == 3) {
        tv_report = 1;
    }
    switch (tv_report) {
    case 1:
    case 3:
        sprintf((int)movie_picture_path, "flis\\%c%cpal.fli", teams[team_2].livery + 0x41, teams[this_other_team].livery + 0x41);
        break;
    case 0xa:
        sprintf((int)movie_picture_path, "flis\\%c%cpal.fli", teams[team_2].livery + 0x41, teams[this_other_team].livery + 0x41);
        break;
    case 7:
        sprintf((int)movie_picture_path, "flis\\pits%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 8:
        sprintf((int)movie_picture_path, "flis\\tens%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 9:
        sprintf((int)movie_picture_path, "flis\\cheq%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 2:
        sprintf((int)movie_picture_path, "flis\\spin%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 4:
        sprintf((int)movie_picture_path, "flis\\engb%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 6:
        sprintf((int)movie_picture_path, "flis\\crsh%cpal.fli", teams[team_2].livery + 0x41);
        break;
    case 5:
        sprintf((int)movie_picture_path, "flis\\tyre%cpal.fli", teams[team_2].livery + 0x41);
        break;
    }
    if (strcmp((int)movie_picture_path, (int)shown_tv_text) == 0) {
        return 0;
    }
    if (play_movie((int)movie_picture_path, "NULL", 0xa, 0x9b, 0x53, 0, (int)show_next_tv_report) == 0) {
        return 0;
    }
    else {
        strcpy((int)shown_tv_text, (int)movie_picture_path);
        switch (tv_report) {
        case 6:
            sprintf((int)this_text, load_text(0x2420), driver_name(cars[car_4].driver), driver_name(cars[other_car_8].driver));
            break;
        case 1:
            sprintf((int)this_text, load_text(0x241e), driver_name(cars[other_car_8].driver));
            break;
        case 0xa:
            sprintf((int)this_text, load_text(0x2424), driver_name(cars[car_4].driver));
            break;
        case 7:
            sprintf((int)this_text, load_text(0x2421), driver_name(cars[car_4].driver));
            break;
        case 8:
            sprintf((int)this_text, load_text(0x2422), driver_name(cars[car_4].driver));
            break;
        case 9:
            sprintf((int)this_text, load_text(0x2423), driver_name(cars[car_4].driver));
            break;
        default:
            sprintf((int)this_text, load_text(0x241f), driver_name(cars[car_4].driver));
            break;
        }
        text_colour = 0xb;
        fill_area(0x9e, 0x15e, 0x13b, 0x10, 0xe);
        draw_centred_text((int)this_text, 0x140, 0x160, 0);
        WinGBitBlt(window_dc, 0x7d, 0x15e, 0x17f, 0x14, memory_dc, 0x7d, 0x15e);
        switch (tv_report) {
        case 6:
            play_commentary(0x3c, 1, 1, drivers[cars[car_4].driver].id, drivers[cars[other_car_8].driver].id, 0, 0);
            break;
        case 1:
            play_commentary(0x37, 1, 1, drivers[cars[other_car_8].driver].id, 0, 0, 0);
            break;
        case 0xa:
            play_commentary(0x38, 1, 1, drivers[cars[car_4].driver].id, 0, 0, 0);
            break;
        case 7:
            play_commentary(0x34, 1, 1, drivers[cars[car_4].driver].id, teams[cars[car_4].team].name, 0, 0);
            break;
        case 8:
            play_commentary(0x35, 1, 1, drivers[cars[car_4].driver].id, teams[cars[car_4].team].name, 0, 0);
            break;
        case 9:
            play_commentary(0x36, 1, 1, drivers[cars[car_4].driver].id, 0, 0, 0);
            break;
        case 4:
            play_commentary(0x3a, 1, 1, drivers[cars[car_4].driver].id, 0, 0, 0);
            break;
        case 5:
            play_commentary(0x3b, 1, 1, drivers[cars[car_4].driver].id, 0, 0, 0);
            break;
        default:
            play_commentary(0x39, 1, 1, drivers[cars[car_4].driver].id, 0, 0, 0);
            break;
        }
    }
    shown_tv_event++;
    return 1;
}
