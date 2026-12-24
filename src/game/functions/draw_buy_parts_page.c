/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d04d0.

#include "text.h"
#include "engine.h"
#include "chassis.h"
#include "team.h"

extern char engine_names[];
extern unsigned char season_number;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern short current_year;
extern int draw_text();
extern int draw_picture();
extern int draw_page_background();
extern int trim_name();
extern int money_text();
extern int chassis_cost();
extern int chassis_order_cost();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strcpy();

void draw_buy_parts_page(void)
{
    int count_o;
    int seat_k;
    char trimmed_2[452];
    int season_c;
    int season_3;
    int amount_4;
    int sets_affordable;
    int unread_9;
    int x;
    int the_price;
    int y;

    x = 0x26;
    y = 0x50;
    unread_9 = current_year;
    season_3 = season_number;
    the_price = 0;
    draw_page_background(0x51);
    for (seat_k = 0; seat_k < 4; seat_k++) {
        if (teams[player_team].cash > the_price) {
            the_price += chassis_cost(player_team, seat_k);
        }
    }
    count_o = 0;
    for (seat_k = 0; seat_k < 3; seat_k++) {
        if (chassis[player_team][seat_k].season_built < season_3) {
            count_o++;
        }
    }
    if (the_price == 0) {
        sets_affordable = 0;
    }
    else {
        sets_affordable = teams[player_team].cash / the_price;
    }
    sets_affordable = count_o < sets_affordable ? count_o : sets_affordable;
    text_colour = 0xb;
    if (engines[teams[player_team].engine].price == 0) {
        draw_text(load_text(0x26e7), 0x24, 0x3f, 4);
    }
    else {
        draw_text(load_text(0x26e6), 0x24, 0x3f, 4);
    }
    text_colour = 0xdc;
    sprintf((int)trimmed_2, load_text(0x270a));
    draw_text((int)trimmed_2, x, 0x52, 0);
    y = 0x8f;
    for (seat_k = 0; seat_k < 3; seat_k++) {
        text_colour = 0xb;
        if ((chassis[player_team][seat_k].season_built < season_3 && teams[player_team].chassis_percent >= 0x64) || chassis[player_team][seat_k].season_built == -1) {
            text_colour = 0xe0;
        }
        if (chassis[player_team][seat_k].season_built >= 0) {
            sprintf((int)trimmed_2, load_text(0x26ea), chassis[player_team][seat_k].season_built + 0x7cc);
        }
        else {
            strcpy((int)trimmed_2, load_text(0x26ec));
        }
        draw_text((int)trimmed_2, 0xaa, y + 5, 0);
        text_colour = 0xb;
        if (chassis[player_team][seat_k].engine_fitted != 0) {
            trim_name((int)(engine_names + engines[teams[player_team].engine].name * 0x14), (int)trimmed_2);
            strcat((int)trimmed_2, " ");
            strcat((int)trimmed_2, load_text(0x1770));
        }
        else {
            strcpy((int)trimmed_2, load_text(0x26eb));
            text_colour = 0xe0;
        }
        draw_text((int)trimmed_2, 0xaa, y + 0x26, 0);
        draw_picture(0, 0x28, y + 0xa, 0x80, 0x1e, graphics_buffer);
        y += 0x48;
    }
    if (teams[player_team].chassis_percent >= 0x64) {
        season_c = season_3;
    }
    else {
        season_c = teams[player_team].chassis_year - 0x7cc;
    }
    text_colour = 0x64;
    y = 0x15e;
    x = draw_text(load_text(0x26f7), 0x28, y, 0) + 5;
    amount_4 = chassis_order_cost(player_team, 1);
    sprintf((int)trimmed_2, load_text(0x26f4), season_c + 0x7cc, money_text(amount_4));
    draw_text((int)trimmed_2, x, y, 0);
    amount_4 = engines[teams[player_team].engine].price;
    if (amount_4 == 0) {
        sprintf((int)trimmed_2, load_text(0x26f6));
    }
    else {
        sprintf((int)trimmed_2, load_text(0x26f5), money_text(amount_4));
    }
    draw_text((int)trimmed_2, x, y + 0x10, 0);
}
