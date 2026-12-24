/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00417c60.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "driver.h"
#include "team.h"

extern int page_choice_1;
extern unsigned int page_choice_3;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char text_colour;
extern int app_instance;
extern unsigned int scratch_buffer;
extern unsigned char * country_names[];
int draw_number(int number, int x, int y, int font);
int draw_text();
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int load_helmet(int driver);
int driver_will_not_talk(int team, int driver);
int draw_offered_seat(int flags);
int draw_replaced_driver(int flags);
int draw_negotiation_strip(void);
unsigned int draw_driver_salary(int driver, unsigned int x, unsigned int y, int with_currency);
unsigned int driver_has_no_team(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int restore_area(int x, int y, int width, int height);
int draw_money(int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();
int strcpy();

void draw_driver_offer_page(void)
{
    int k;
    int dead_c994_6;
    unsigned int the_unread;
    int x_9;
    int x_8;
    int x;
    int the_x;
    int x24_3;
    int x_7;
    int x_6;
    char text_o[80];
    int x_4;
    char this_text[20];
    int x_3;
    unsigned int x_2;

    dead_c994_6 = page_choice_1;
    the_unread = find_driver((int)(short)player_team, page_choice_3) - 1;
    the_x = 0x153;
    x24_3 = 0x24;
    x_2 = 0x1d0;
    if (drivers[page_choice_1].team == player_team) {
        draw_page_background(9);
        the_x = 0x24;
    }
    else {
        draw_page_background(8);
    }
    draw_panel_text(load_text(0x26aa), x_2, 0xf4, 0, 0xb);
    if (drivers[page_choice_1].pays_to_drive != 0) {
        draw_panel_text(load_text(0x276b), x_2, 0x105, 0, 0xc1);
    }
    else {
        draw_panel_text(load_text(0x26a9), x_2, 0x105, 0, 0xc1);
    }
    draw_panel_text(load_text(0x26a5), x_2, 0x11f, 0, 0xc1);
    if (drivers[page_choice_1].pays_to_drive == 0) {
        x_3 = draw_panel_text(load_text(0x2691), x_2, 0x138, 0, 0xc1);
        draw_panel_text(load_text(0x26a7), x_3 + 2, 0x138, 0, 100);
        draw_panel_text(load_text(0x26a8), x_2, 0x14e, 0, 100);
    }
    draw_negotiation_strip();
    draw_offered_seat(4);
    draw_replaced_driver(4);
    draw_panel_text(load_text(0x268a), the_x, 0x3c, 4, 0xb);
    k = draw_panel_text(load_text(0x26a3), the_x, 100, 0, 0xc1);
    x_3 = draw_panel_text(load_text(0x268c), the_x, 0x73, 0, 0xc1);
    x_4 = draw_panel_text(load_text(0x268d), the_x, 0x82, 0, 0xc1);
    x_9 = draw_panel_text(load_text(0x26a4), the_x + 0x48, 0x82, 0, 0xc1);
    x_6 = draw_panel_text(load_text(0x268f), the_x, 0xa1, 0, 0xc1);
    x = draw_panel_text(load_text(0x26a5), the_x + 0x7e, 0xa1, 0, 0xc1);
    x_7 = draw_panel_text(load_text(0x2679), the_x, 0x91, 0, 0xc1);
    if (drivers[page_choice_1].pays_to_drive == 0) {
        x_8 = draw_panel_text(load_text(0x2691), the_x, 0xb4, 0, 0xc1);
        draw_panel_text(load_text(0x2692), x_8 + 5, 0xb4, 0, 100);
        x_8 = draw_panel_text(load_text(0x2693), x_8 + 5, 0xc4, 0, 100);
    }
    else {
        restore_area(0x216, 0x134, 0x4f, 0x2a);
    }
    text_colour = 0xb;
    draw_number(drivers[page_choice_1].age, x_4 + 5, 0x82, 0);
    draw_text(driver_name(page_choice_1), x_3 + 5, 0x73, 0);
    draw_text(country_names[drivers[page_choice_1].country], x_7 + 5, 0x91, 0
        );
    if (drivers[page_choice_1].team == player_team) {
        draw_text(load_text(0x1920), x24_3, 0x51, 6);
    }
    else {
        draw_text(load_text(0x1920), x24_3, 0x51, 6);
        draw_text(load_text(0x1921), the_x, 0x51, 6);
    }
    load_helmet(page_choice_1);
    draw_picture(0, the_x + 0xc9, 0x38, 0x40, 0x40, scratch_buffer);
    draw_driver_salary(page_choice_1, x_6 + 5, 0xa1, 1);
    sprintf(text_o, "%d/%d", (unsigned int)drivers[page_choice_1].contract_races_left,
        (unsigned int)drivers[page_choice_1].contract_races);
    draw_text(text_o, x + 5, 0xa1, 0);
    if (drivers[page_choice_1].pays_to_drive == 0) {
        draw_money("", drivers[page_choice_1].race_bonus, x_8 + 5,
            0xb4, 0);
        draw_money("", drivers[page_choice_1].championship_bonus, x_8 + 5,
            0xc4, 0);
    }
    if (driver_has_no_team(page_choice_1) != 0) {
        if (drivers[page_choice_1].age >= 0x15) {
            draw_text(&team_names + 0x104, x_9 + 5, 0x82, 0);
        }
        else {
            draw_text(load_text(0x2737), x_9 + 5, 0x82, 0);
        }
    }
    else {
        draw_text(&team_names +
            (unsigned int)teams[(unsigned int)drivers[page_choice_1].team].name * 0x14,
            x_9 + 5, 0x82, 0);
    }
    switch (page_choice_3) {
    case 0:
        strcpy(this_text, load_text(0x13e));
        break;
    case 1:
        strcpy(this_text, load_text(0x13f));
        break;
    case 2:
        strcpy(this_text, load_text(0x136));
        break;
    }
    if (drivers[page_choice_1].team != player_team) {
        k = draw_text(this_text, k + 4, 100, 0) + 4;
    }
    if (drivers[page_choice_1].absence_races != 0) {
        k = draw_text(", ", k, 100, 0) + 4;
        if (drivers[page_choice_1].absence_cause == 0) {
            draw_text(load_text(0x23b3), k, 100, 0);
        }
        else {
            draw_text(load_text(0x235e), k, 100, 0);
        }
    }
    if (driver_will_not_talk((int)(short)player_team, page_choice_1) != 0) {
        text_colour = 0xdc;
        x_3 = draw_text(load_text(0x1969), 0x1e, 0xf4, 0);
        text_colour = 0xb;
        draw_text(driver_name(page_choice_1), x_3 + 4, 0xf4, 0);
    }
    else {
        text_colour = 0xb;
        draw_text(load_text(0x143), 0x41, 0xf4, 0);
        draw_text(load_text(0x144), 0x41, 0x103, 0);
    }
}
