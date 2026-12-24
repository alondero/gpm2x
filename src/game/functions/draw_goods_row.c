/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047ccf0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern unsigned char goods_wanted[];
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
unsigned char * money_text(unsigned int amount);
int sprintf();

void draw_goods_row(int row, int highlighted, int redraw)
{
    char this_text[100];
    int next_x;
    int x;
    int row_y_2;

    x = 0x14;
    row_y_2 = row * 0x10 + 0x50;
    if (row == -1) {
    }
    else {
        if (redraw != 0) {
            restore_area(x, row_y_2, 0xe1, 0x10);
        }
        if (highlighted != 0) {
            text_colour = 0xdc;
        }
        else {
            if (goods_wanted[row] == 0) {
                text_colour = 0xb;
            }
            else {
                text_colour = 0xb;
            }
        }
        next_x = draw_number(row + 1, x, row_y_2, 0);
        draw_text(load_text(row + 0x901), 0x23, row_y_2, 0);
        if (goods_wanted[row] == 0) {
        }
        else {
            if (teams[player_team].goods_state[row] == 0xff) {
            }
            else {
                if (teams[player_team].goods_state[row] == 26) {
                    sprintf(this_text, load_text(0x3b31), money_text(teams[player_team].goods_value[row]),
                        teams[player_team].goods_races[row]);
                }
                else {
                    sprintf(this_text, load_text(0x3b2a), money_text(teams[player_team].goods_value[row]),
                        teams[player_team].goods_races[row]);
                }
                draw_text(this_text, 0x82, row_y_2, 0);
            }
        }
        if (redraw != 0) {
            show_area(x, row_y_2, 0xe1, 0x10);
        }
    }
}
