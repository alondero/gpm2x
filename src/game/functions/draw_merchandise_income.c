/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047cad0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "rules.h"
#include "team.h"
#include "window.h"

extern short race_index;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);

void draw_merchandise_income(int redraw)
{
    unsigned int races_left;
    int g;
    int this_amount;
    int i;

    this_amount = 0;
    for (i = 0; i < 0x14; i = i + 1) {
        if (teams[player_team].goods_state[i] < 0x1a) {
            races_left = (unsigned int)rules.races_in_season - (int)race_index;
            if ((int)(unsigned int)teams[player_team].goods_races_left[i] > (int)races_left) {
            }
            else {
                races_left = (unsigned int)teams[player_team].goods_races_left[i];
            }
            this_amount = teams[player_team].goods_value[i] /
                (unsigned int)teams[player_team].goods_races[i] * races_left + this_amount;
        }
    }
    if (redraw != 0) {
        restore_area(0x14, 0x19a, 0x15e, 0x20);
    }
    text_colour = 0xdc;
    g = draw_text(load_text(0x18cf), 0x14, 0x19a, 0);
    text_colour = 0xb;
    g = draw_money("", this_amount, g + 4, 0x19a, 0);
    text_colour = 0xdc;
    draw_text(load_text(0x18d0), 0x14, 0x1aa, 0);
    if (redraw != 0) {
        show_area(0x14, 0x19a, 0x15e, 0x20);
    }
}
