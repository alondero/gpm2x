/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00447300.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern unsigned int page_choice_2;
extern unsigned char team_names;
extern unsigned char text_colour;
extern unsigned int graphics_buffer;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_livery_row(int team, int redraw)
{
    int y;

    y = team * 0x1e + 0x41;
    if (page_choice_2 == team) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    if (team >= 0) {
        shade_area(0x1d, y, 0x15e, 0x1e, 0x400);
        draw_text(&team_names + (unsigned int)teams[team].name * 0x14, 0x1d,
            y + 5, 9);
        draw_picture(teams[team].livery, 0xcd, y, 0x80, 0x1e, graphics_buffer);
    }
    if (redraw != 0) {
        show_area(0x19, y, 0x15e, 0x1e);
    }
}
