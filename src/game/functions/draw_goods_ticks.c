/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047c8c0.

#include "team.h"

extern unsigned char goods_wanted[];
extern unsigned char tick_cross_pictures;
extern unsigned char team_logo;
extern short player_team;
extern int goods_x[20];
extern int goods_y[20];
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_goods_ticks(unsigned int redraw)
{
    int i;

    for (i = 0; i < 0x14; i = i + 1) {
        if (goods_wanted[i] == 0) {
            draw_picture(0, (&goods_x[0])[i] - 4, (&goods_y[0])[i] - 2, 0x28, 0x24,
                &tick_cross_pictures);
        }
        if (teams[player_team].goods_state[i] != 0xff) {
            draw_picture(0, (&goods_x[0])[i], (&goods_y[0])[i], 0x20, 0x20, &team_logo);
        }
    }
    if (redraw != 0) {
        show_area(goods_x[0], goods_y[0], (goods_x[19] - goods_x[0]) + 0x20,
            (goods_y[19] - goods_y[0]) + 0x20);
    }
}
