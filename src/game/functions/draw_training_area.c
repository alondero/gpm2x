/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fb250.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern char text_buffer[];
extern short player_team;
extern unsigned char text_colour;
extern int app_instance;
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int redraw_text(unsigned int text, int x, int y, unsigned int width, unsigned int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_training_area(int redraw)
{

    text_colour = 0xb;
    redraw_text(load_text(teams[player_team].training_area + 0x1d93), 0x9d, 0x99, 100, 0);
    draw_bevel(0x99, 0x96, 0x104, 0xa9, 10, 0xb, 0);
    if (redraw != 0) {
        show_area(0x99, 0x98, 0x69, 0x16);
    }
}
