/* Replaces src/game/functions/draw_sponsorship_revenue_panel.c.
 *
 * Changed: without any income to come the original divides by a highest income of 0, and the game ends.
 */
#include "team.h"
#include "text.h"
#include "rules.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern short race_index;
extern int app_instance;
extern char text_colour;
extern short player_team;
extern char text_buffer[];
extern short currency_choice;
extern int draw_number();
extern int draw_grouped_number();
extern int draw_text();
extern int draw_line();
extern int fill_area();
extern int currency_name();
extern int draw_3d_bar();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_sponsorship_revenue_panel(void)
{
    int y_2;
    int goods_total;
    int highest_value;
    char text_9[20];
    int whole_thousands;
    int i;
    int the_divided_by;
    int the_height;
    int the_step;
    char the_text[12];
    int the_value;
    int highest;
    int p;
    int the_column_height;

    i = 0;
    p = 0;
    the_height = 0xaa;
    y_2 = 0x10e;
    the_value = 0;
    highest = 0;
    for (i = 0; i < 0x10; i++) {
        the_value = 0;
        for (p = 0; (unsigned int)p < 0x16; p++) {
            if (teams[player_team].sponsor[p] != 0xff && teams[player_team].sponsor_races_left[p] - i > 0) {
                the_value += teams[player_team].sponsor_value[p] / teams[player_team].sponsor_races[p];
            }
        }
        for (p = 0; p < 0x14; p++) {
            if (teams[player_team].goods_state[p] == 0 && teams[player_team].goods_races_left[p] - i > 0) {
                the_value += teams[player_team].goods_value[p] / teams[player_team].goods_races[p];
            }
        }
        if ((unsigned int)highest < the_value) {
            highest = the_value;
        }
    }
    highest_value = highest;
    the_step = 0x64;
    if ((unsigned int)highest / the_step * the_step != highest) {
        highest = ((unsigned int)highest / the_step + 1) * the_step;
    }
    highest = (unsigned int)highest / 0xa;
    if ((unsigned int)highest / the_step * the_step != highest) {
        highest = ((unsigned int)highest / the_step + 1) * the_step;
    }
    if ((unsigned int)highest < 0x2710) {
        the_step = 0xa;
        the_divided_by = 1;
    }
    else {
        if ((unsigned int)highest < 0x186a0) {
            the_step = 0x64;
            the_divided_by = 0xa;
        }
        else {
            the_step = 0x3e8;
            the_divided_by = 0x64;
        }
    }
    whole_thousands = (unsigned int)highest_value / 0x3e8 * 0x3e8;
    the_step = (unsigned int)the_step / the_divided_by;
    highest = highest * 0xa;
    if (highest == 0) {
        highest = 1; /* no income: bars without height */
    }
    text_colour = 0xb;
    for (i = 0; i < 0xb; i++) {
        draw_line(draw_grouped_number((unsigned int)whole_thousands / 0xa * i, 0x6e, y_2 - (i * 0x11 + 7), 0) + 2, y_2 + 1 - i * 0x11, 0x9f, y_2 + 1 - i * 0x11, 0xb);
    }
    draw_line(0x9f, y_2 + 1, 0x212, y_2 + 1, 0xb);
    draw_line(0x9f, y_2 - the_height, 0x9f, y_2 + 1, 0xb);
    for (i = 0; i < 0x10; i++) {
        the_value = 0;
        for (p = 0; (unsigned int)p < 0x16; p++) {
            if (teams[player_team].sponsor[p] != 0xff && teams[player_team].sponsor_races_left[p] - i > 0) {
                the_value += teams[player_team].sponsor_value[p] / teams[player_team].sponsor_races[p];
            }
        }
        the_column_height = (unsigned int)(the_value * the_height) / highest;
        draw_3d_bar(i * 0x17 + 0xa0, y_2, 0x12, -the_column_height, 8, 0xa, 0xdc, 0xca, 0xbc);
        goods_total = 0;
        for (p = 0; p < 0x14; p++) {
            if (teams[player_team].goods_state[p] == 0 && teams[player_team].goods_races_left[p] - i > 0) {
                goods_total += teams[player_team].goods_value[p] / teams[player_team].goods_races[p];
            }
        }
        draw_3d_bar(i * 0x17 + 0xa0, y_2 - the_column_height, 0x12, -((unsigned int)(goods_total * the_height) / highest), 8, 0xa, 0x64, 0xe0, 0x19);
        if (rules.races_in_season <= race_index + i) {
            draw_number(race_index + i - 0xf, i * 0x17 + 0xaa, y_2 + 3, 0);
        }
        else {
            draw_number(race_index + i + 1, i * 0x17 + 0xaa, y_2 + 3, 0);
        }
    }
    text_colour = 0xdc;
    draw_text(load_text(0x18ba), 0x145, y_2 + 0x11, 0);
    text_colour = 0x64;
    draw_text(load_text(0x18bb), 0xd2, y_2 + 0x13, 0);
    draw_text(load_text(0x18bc), 0xd2, y_2 + 0x28, 0);
    fill_area(0x6e, y_2 + 0x13, 0x5a, 0xf, 0xca);
    fill_area(0x6e, y_2 + 0x28, 0x5a, 0xf, 0xe0);
    text_colour = 0xdc;
    currency_name(currency_choice, (int)the_text);
    if (the_step == 1) {
        sprintf((int)text_9, "%s", (int)the_text);
    }
    else {
        sprintf((int)text_9, load_text(0x18bd), the_step, (int)the_text);
    }
    draw_text((int)text_9, 0x6e, 0x4e, 0);
}
