/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00426fe0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "driver.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char team_names;
extern int letter_y;
extern int offer_control_count;
extern unsigned char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_text();
unsigned char * driver_name(int driver);
int driver_will_not_talk(int team, int driver);
unsigned int contract_races_to_come(unsigned int team, unsigned int role);
int refresh_area(int x, int y, int width, int height);
int shade_control(int control, int redraw);
int restore_control_area(int control, int redraw);
char *prefixed_money_text(int prefix, int amount);
int last_name(int name);
int sprintf();

void draw_driver_letter(int letter_number, unsigned int amount, unsigned int races)
{
    int i;
    unsigned int this_races;
    int this_name;
    char this_text[200];

    if ((letter_number == -1) || ((letter_number == 0x47) || (letter_number == 0x48))) {
    }
    else {
        text_colour = 100;
        i = draw_text(&team_names + (unsigned int)teams[player_team].name * 0x14,
            0x1e, letter_y + 0xf, 0);
        if (drivers[page_choice_1].pays_to_drive != 0) {
            sprintf(this_text, load_text(0x2769), prefixed_money_text("", amount), races);
        }
        else {
            sprintf(this_text, load_text(0x19aa), prefixed_money_text("", amount), races);
        }
        letter_y = letter_y + 0xf;
        draw_text(this_text, i + 10, letter_y, 0);
        text_colour = 0xb;
        this_name = driver_name(page_choice_1);
        i = draw_text(last_name(this_name), 0x1e, letter_y + 0xf, 0);
        if (letter_number == 0x4b) {
            this_races = contract_races_to_come((int)player_team, page_choice_2);
            sprintf(this_text, load_text(0x3af5), this_races);
            letter_y = letter_y + 0xf;
            draw_text(this_text, i + 10, letter_y, 0);
        }
        else {
            letter_y = letter_y + 0xf;
            draw_text(load_text(letter_number + 700), i + 10, letter_y, 0);
        }
        if (driver_will_not_talk((int)player_team, page_choice_1) == 0) {
            letter_y = letter_y + 0xf;
            draw_text(load_text(0x19ab), i + 10, letter_y, 0);
            shade_control(offer_control_count - 1, 0);
            restore_control_area(offer_control_count - 1, 1);
        }
        refresh_area(0x1e, 0xfa, 0x1c2, 0x1ea);
    }
}
