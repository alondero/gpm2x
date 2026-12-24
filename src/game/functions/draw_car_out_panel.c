/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00527690.

#include "text.h"
#include "popup.h"
#include "engine.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern char car_out_text[];
extern int car_out_shown;
extern char engine_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int component_names[];
extern int draw_text();
extern int driver_name();
extern int load_backdrop();
extern int trim_name();
extern int part_can_be_changed();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();
extern int strcpy();

void draw_car_out_panel(void)
{
    char trimmed_4[52];
    char other_name[200];
    int car_2;
    int driver_a;
    int unread_9;
    int team_2;
    int seat_3;
    int the_component;
    int the_kind;
    char text_j[200];

    car_2 = cars_out[car_out_shown].car;
    the_kind = cars_out[car_out_shown].kind;
    unread_9 = cars_out[car_out_shown].value;
    if (car_2 >= 0) {
        driver_a = cars[car_2].driver;
        team_2 = cars[car_2].team;
        seat_3 = cars[car_2].seat;
    }
    strcpy((int)other_name, "outrace.pcx");
    switch (the_kind) {
    case 0x1c:
        strcpy((int)other_name, "pit_boy.pcx");
        break;
    case 0x19:
        sprintf((int)text_j, load_text(0x26d8), driver_name(driver_a));
        break;
    case 0x18:
        sprintf((int)text_j, load_text(0x26e4), driver_name(driver_a), driver_name(driver_a));
        break;
    case 0x1a:
        sprintf((int)text_j, load_text(0x26e5), driver_name(driver_a));
        break;
    case 0x17:
        sprintf((int)text_j, load_text(0x26d9), driver_name(driver_a), driver_name(driver_a));
        break;
    case 0x15:
        trim_name((int)(engine_names + engines[teams[team_2].engine].name * 0x14), (int)trimmed_4);
        if (engines[teams[team_2].engine].price == 0) {
            sprintf((int)text_j, load_text(0x26d6), driver_name(driver_a), (int)trimmed_4);
        }
        else {
            sprintf((int)text_j, load_text(0x26d7), driver_name(driver_a), (int)trimmed_4);
            chassis[team_2][seat_3].engine_fitted = 0;
        }
        break;
    case 0x1b:
        strcpy((int)text_j, (int)car_out_text);
        break;
    default:
        sprintf((int)text_j, load_text(0x26de), driver_name(driver_a));
        switch (the_kind) {
        case 0xc:
            sprintf(strchr((int)text_j, 0), load_text(0x26db), driver_name(driver_a));
            break;
        case 0xa:
        case 0xb:
            sprintf(strchr((int)text_j, 0), load_text(0x26dc), driver_name(driver_a));
            break;
        case 3:
        case 6:
            sprintf(strchr((int)text_j, 0), load_text(0x26df), driver_name(driver_a));
            break;
        case 2:
            sprintf(strchr((int)text_j, 0), load_text(0x26e0), driver_name(driver_a));
            break;
        case 1:
            sprintf(strchr((int)text_j, 0), load_text(0x26e1), driver_name(driver_a));
            break;
        case 0xd:
            sprintf(strchr((int)text_j, 0), load_text(0x26e3), driver_name(driver_a));
            break;
        case 0xe:
            sprintf(strchr((int)text_j, 0), load_text(0x26e2), driver_name(driver_a));
            break;
        case 0x11:
            sprintf(strchr((int)text_j, 0), load_text(0x276f));
            break;
        default:
            switch (the_kind) {
            case 0xf:
                the_component = 4;
                break;
            case 9:
                the_component = 2;
                break;
            case 7:
                the_component = 0;
                break;
            case 5:
                the_component = 3;
                break;
            case 8:
                the_component = 7;
                break;
            case 4:
                for (the_component = 0; the_component < 0x13; the_component++) {
                    if (part_can_be_changed(team_2, seat_3, the_component) != 0 && chassis[team_2][seat_3].condition[the_component] == 0) {
                        break;
                    }
                }
                break;
            }
            sprintf(strchr((int)text_j, 0), load_text(0x26dd), component_names[the_component]);
            break;
        }
    }
    load_backdrop((int)other_name, 0x34);
    text_colour = 0xb;
    draw_text((int)text_j, 0xb4, 0xd9, 0);
}
