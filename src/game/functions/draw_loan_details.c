/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00473450.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_loan_details(void)
{
    char this_text[152];
    int c;
    int this_temp;
    int i;
    int x_pos;

    i = 0x32;
    c = 0x5a;
    this_temp = 0xaa;
    x_pos = 0xaa;
    text_colour = 0xdc;
    draw_text(load_text(0x2256), i, c, 0);
    text_colour = 0xb;
    draw_money("", teams[player_team].loan, this_temp, c, 0);
    text_colour = 0xdc;
    c = c + 0xe;
    draw_text(load_text(0x2257), i, c, 0);
    text_colour = 0xb;
    sprintf(this_text, "%c%d", 0x25, (unsigned int)teams[player_team].loan_rate);
    draw_text(this_text, this_temp, c, 0);
    text_colour = 0xdc;
    c = c + 0xe;
    draw_text(load_text(0x2258), i, c, 0);
    text_colour = 0xb;
    draw_money("", teams[player_team].loan_interest, this_temp, c, 0);
    text_colour = 100;
    c = c + 0xe;
    draw_text(load_text(0x2259), i, c, 0);
    text_colour = 0xb;
    draw_money("", teams[player_team].total_debt, this_temp, c, 0);
    text_colour = 0xdc;
    this_temp = draw_text(load_text(0x225a), i, 0x93, 0);
    this_temp = this_temp + 10;
    text_colour = 0xb;
    draw_number(teams[player_team].loan_races_left, this_temp, 0x93, 0);
    text_colour = 100;
    c = c + 0x2a;
    draw_text(load_text(0x225b), i, c, 0);
    text_colour = 0xb;
    draw_money("", teams[player_team].loan_instalment, x_pos, c, 0);
    text_colour = 0xdc;
    c = c + 0xe;
    draw_text(load_text(0x225c), i, c, 0);
    text_colour = 0xb;
    draw_money("",
        teams[player_team].loan -
        teams[player_team].loan_remaining, x_pos, c, 0);
    text_colour = 0xdc;
    c = c + 0xe;
    draw_text(load_text(0x225d), i, c, 0);
    text_colour = 0xb;
    draw_money("", teams[player_team].loan_remaining, x_pos, c, 0);
}
