/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00469930.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef strcpy
#undef strrchr
#include "text.h"
#include "window.h"
#include "control.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int seat_page_drivers[];
extern int page_choice_1;
extern char tick_cross_pictures;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern char page_background;
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int save_screen(void);
int find_driver(unsigned int team, unsigned int seat);
int draw_team_car(int team, int seat, int place, unsigned int flags);
int car_is_legal(int team, int seat, unsigned int *problems);
unsigned int part_can_be_changed(unsigned int team, unsigned int seat, int component);
char * last_name(char *name);
int strcpy();
int strrchr();

void draw_seat_and_car_page(void)
{
    int the_driver;
    unsigned int problem_4[1];
    int the_seat;
    int m;
    int other_component;
    char *space_4;
    int modeflag_7;
    char the_text[52];
    char *the_name;
    int total_4;
    int picture_a;
    int iconx_5;
    int the_rowcopy;
    int this_scan;
    int the_target;

    iconx_5 = 0x8b;
    m = 0x10;
    modeflag_7 = 0;
    if (page_background != ']') {
        modeflag_7 = 1;
    }
    draw_page_background(0x5d);
    if (modeflag_7 != 0) {
        for (the_seat = 0; the_seat < 3; the_seat = the_seat + 1) {
            if (*(short *)((&chassis[player_team][the_seat].season_built)) >= 0) {
                draw_team_car((int)player_team, the_seat, the_seat, 0x7fff);
            }
        }
        for (the_seat = 0; the_seat < 3; the_seat = the_seat + 1) {
            if (*(short *)((&chassis[player_team][the_seat].season_built)) >= 0) {
                if (!((unsigned int)teams[player_team].absent == 0 &&
                    (car_is_legal((int)player_team, the_seat, problem_4) != 0))) {
                    picture_a = 3;
                }
                else {
                    the_target = 0;
                    total_4 = 0;
                    for (other_component = 0; other_component < 0x13; other_component = other_component + 1) {
                        if (part_can_be_changed(page_choice_1, the_seat, other_component) != 0) {
                            the_target = the_target + 100;
                            total_4 = total_4 + chassis[page_choice_1][the_seat].condition[other_component];
                        }
                    }
                    if (total_4 == the_target) {
                        picture_a = 0;
                    }
                    else if (total_4 < the_target / 2) {
                        picture_a = 2;
                    }
                    else {
                        picture_a = 1;
                    }
                }
            PIT_DRAW:
                draw_picture(picture_a, the_seat * 0xd7 + 10, 0x14d, 0x28, 0x2c, graphics_buffer + 15000);
            }
        SECOND_ROW_DONE:
            ;
        }
        save_screen();
    }
    for (the_seat = 0; the_seat < 3; the_seat = the_seat + 1) {
        the_driver = find_driver((int)player_team, the_seat);
        if (the_driver != 0) {
            the_driver = the_driver - 1;
            the_rowcopy = the_seat;
            draw_picture(the_rowcopy, m, 0xfd, 0x21, 0x21, scratch_buffer);
            for (this_scan = 0; this_scan < 3; this_scan = this_scan + 1) {
                if (seat_page_drivers[this_scan] == the_driver) break;
            }
            draw_picture(this_scan, iconx_5, 0xdd, 0x40, 0x40, graphics_buffer);
            if (drivers[the_driver].absence_races != 0) {
                draw_picture(0, iconx_5 + 0xc, 0xeb, 0x28, 0x24, &tick_cross_pictures);
            }
            text_colour = 0xb;
            strcpy(the_text, (char *)driver_name(the_driver));
            the_name = last_name(the_text);
            draw_text(the_name, page_controls[the_seat + 3].right + 5, 0x1b2, 0);
            space_4 = strrchr(the_text, 0x20);
            if (space_4 != (char *)0x0) {
                *space_4 = 0;
                draw_text(the_text, page_controls[the_seat + 3].right + 5, 0x1a2, 0);
            }
        }
        else {
            draw_text(load_text(0x1c01), m + 0x46, 0x1a5, 0);
        }
        iconx_5 = iconx_5 + 0xd7;
        m = m + 0xd7;
    }
}
