/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00441e90.

#include "engine.h"
#include "control.h"

extern unsigned int chosen_engine;
extern unsigned char * rating_bars[];
extern unsigned int graphics_buffer;
extern unsigned char * long_rating_bars[];
extern unsigned char engine_names;
extern unsigned char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_choose_engine_row(int engine, int redraw)
{
    int j;
    int i;

    i = panel_controls[2].left + 3;
    j = engine * 0x12 + 0x4e;
    if (redraw != 0) {
        shade_area(i, j, 0xd7, 0x10, 0x700);
    }
    if (chosen_engine == engine) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    draw_text(&engine_names + engine * 0x14, i + 0x1e, j, 0);
    if (chosen_engine == engine) {
        draw_text(long_rating_bars[engines[engine].quality], i + 0x8c,
            j, 0);
    }
    else {
        draw_text(rating_bars[engines[engine].quality], i + 0x8c,
            j, 0);
    }
    draw_line(panel_controls[2].left, j + 0x10, panel_controls[2].right, j + 0x10, 0xe);
    draw_picture(engine, i, j, 0x10, 0x10, graphics_buffer + 0xa000);
    if (redraw != 0) {
        show_area(i, j, 0xd7, 0x10);
    }
}
