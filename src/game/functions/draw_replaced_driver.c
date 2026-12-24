/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004174c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "driver.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_3;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned char * country_names[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int load_helmet(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_replaced_driver(int flags)
{
    int driver_j;
    int this_seat_x;
    int bonus_x_j;
    int i;
    int contract_x_2;
    int country_x_k;
    char the_text[148];
    int unused_3;
    int salary_x;
    int age_x;
    int this_name_x;

    driver_j = find_driver((int)(short)player_team, page_choice_3) - 1;
    i = 0x24;
    if (drivers[page_choice_1].team == player_team) {
    }
    else {
        text_colour = 0xb;
        restore_area(0x154, 0x5f, 0xfa, 0x8c);
        restore_area(0x1fe, 0xaf, 0x46, 0x2d);
        draw_panel_text(load_text(0x268a), i, 0x3c, 4, 0xb);
        this_seat_x = draw_panel_text(load_text(0x26a6), i, 100, 0, 0xc1);
        this_name_x = draw_panel_text(load_text(0x268c), i, 0x73, 0, 0xc1);
        age_x = draw_panel_text(load_text(0x268d), i, 0x83, 0, 0xc1);
        salary_x = draw_panel_text(load_text(0x268f), i, 0xa1, 0, 0xc1);
        contract_x_2 = draw_panel_text(load_text(0x26a5), i + 0x78, 0xa1, 0, 0xc1);
        country_x_k = draw_panel_text(load_text(0x2679), i, 0x91, 0, 0xc1);
        if (drivers[page_choice_1].pays_to_drive == 0) {
            bonus_x_j = draw_panel_text(load_text(0x2691), i, 0xb4, 0, 0xc1);
            draw_panel_text(load_text(0x2692), bonus_x_j + 5, 0xb4, 0, 100);
            bonus_x_j = draw_panel_text(load_text(0x2693), bonus_x_j + 5, 0xc4, 0, 100);
        }
        text_colour = 0xb;
        if (driver_j < 0) {
            draw_text(load_text(0x141), this_name_x + 5, 0x73, 0);
            draw_text(load_text(0x136), this_seat_x + 5, 100, 0);
        }
        else {
            sprintf(the_text, "%d/%d", (unsigned int)drivers[driver_j].contract_races_left,
                (unsigned int)drivers[driver_j].contract_races);
            draw_text(the_text, contract_x_2 + 5, 0xa1, 0);
            if (drivers[page_choice_1].pays_to_drive == 0) {
                draw_money("", drivers[driver_j].race_bonus, bonus_x_j + 5, 0xb4, 0
                    );
                draw_money("", drivers[driver_j].championship_bonus, bonus_x_j + 5, 0xc4, 0
                    );
            }
            draw_money("", drivers[driver_j].salary, salary_x + 5, 0xa1, 0);
            draw_number(drivers[driver_j].age, age_x + 5, 0x83, 0);
            draw_text(driver_name(driver_j), this_name_x + 5, 0x73, 0);
            draw_text(country_names[drivers[driver_j].country], country_x_k + 5, 0x91, 0);
            if (drivers[driver_j].seat == 0) {
                draw_text(load_text(0x13e), this_seat_x + 5, 100, 0);
            }
            else if (drivers[driver_j].seat == 1) {
                draw_text(load_text(0x13f), this_seat_x + 5, 100, 0);
            }
            else {
                draw_text(load_text(0x136), this_seat_x + 5, 100, 0);
            }
            load_helmet(driver_j);
            draw_picture(0, 0xed, 0x38, 0x40, 0x40, scratch_buffer);
        }
        if ((flags & 4) == 0) {
            refresh_area(0x154, 0x37, 0x118, 0xe1);
        }
    }
}
