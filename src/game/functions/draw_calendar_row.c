/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00443bd0.

#include "rules.h"
#include "track.h"

extern int unused_0;
extern int unused_1;
extern unsigned char text_colour;
extern unsigned int calendar_race;
int draw_text(unsigned char *text, int x, int y, int font);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();

void draw_calendar_row(int row, int redraw)
{
    int i;
    int x;
    char text[20];

    x = 0x1d1;
    i = row * 0x10 + 0x75;
    if (redraw != 0) {
        shade_area(x, i, 0x82, 0x10, 0x700);
    }
    if (calendar_race == row) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    sprintf(text, "%d. %s", row + 1,
        tracks[rules.season_tracks[row]].name);
    draw_text(text, x + 2, i, 0);
    if (redraw != 0) {
        show_area(x, i, 0x82, 0x10);
    }
}
