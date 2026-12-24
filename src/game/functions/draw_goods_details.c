/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047d490.

#include "text.h"
#include "rules.h"
#include "team.h"

extern int page_choice_3;
extern short race_index;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int show_area();
extern int draw_money();
extern int prefixed_money_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_goods_details(int redraw)
{
    int y_3;
    int x_3;
    char this_text[100];
    int c;
    int amount;

    c = 0;
    amount = 0;
    y_3 = 0x11c;
    return;
    text_colour = 0xdc;
    if (teams[player_team].goods_state[page_choice_3] == 0x1a) {
        sprintf((int)this_text, load_text(0x1fa8), prefixed_money_text("", teams[player_team].goods_value[page_choice_3]));
        y_3 += 0x10;
        draw_text((int)this_text, 0x137, y_3, 0);
        sprintf((int)this_text, load_text(0x1faf), teams[player_team].goods_races[page_choice_3], teams[player_team].goods_races_left[page_choice_3]);
        y_3 += 0x1e;
        draw_text((int)this_text, 0x137, y_3, 0);
    }
    else {
        text_colour = 0xdc;
        y_3 += 0x10;
        draw_text(load_text(0x18cb), 0x137, y_3, 0);
        text_colour = 0xb;
        y_3 += 0x10;
        x_3 = draw_money("", teams[player_team].goods_value[page_choice_3], 0x137, y_3, 0);
        text_colour = 0xdc;
        if (teams[player_team].goods_races[page_choice_3] == 1) {
            draw_text(load_text(0x18cc), x_3, y_3, 0);
        }
        else {
            draw_text(load_text(0x18cd), x_3, y_3, 0);
            text_colour = 0xb;
            sprintf((int)this_text, "%d", teams[player_team].goods_races[page_choice_3]);
            y_3 += 0x10;
            x_3 = draw_text((int)this_text, 0x137, y_3, 0);
            text_colour = 0xdc;
            draw_text(load_text(0x18ce), x_3, y_3, 0);
        }
    }
    y_3 = 0x14c;
    for (; c < 0x14; c++) {
        if (teams[player_team].goods_state[c] < 0x1a && teams[player_team].goods_races_left[c] + race_index < rules.races_in_season) {
            amount += (int)(teams[player_team].goods_value[c] / teams[player_team].goods_races[c] * teams[player_team].goods_races_left[c]);
        }
    }
    text_colour = 0x64;
    y_3 += 0x10;
    draw_text(load_text(0x18cf), 0x137, y_3, 0);
    text_colour = 0xb;
    y_3 += 0x10;
    x_3 = draw_money("", amount, 0x137, y_3, 0);
    text_colour = 0x64;
    draw_text(load_text(0x18d0), x_3, y_3, 0);
    y_3 += 0x10;
    draw_text(load_text(0x18d1), 0x137, y_3, 0);
    if (redraw != 0) {
        show_area(0x137, 0x12c, 0xaa, 0x5c);
    }
}
