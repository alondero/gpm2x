/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040eec0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int page_choice_1;
extern unsigned char toolbar_choices[];
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int icon_bar_pictures;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int shade_box(unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_toolbar_icon_row(int row, int redraw)
{

    if (redraw != 0) {
        shade_box((row / 0xe) * 0xc3 + 0x4e, (row % 0xe) * 0x14 + 0x42, 0x8c, 0x14, 0x700);
    }
    draw_picture((unsigned int)(unsigned char)toolbar_choices[row * 2] * 2 + 1, (row / 0xe) * 0xc3 + 0x1e,
        (row % 0xe) * 0x14 + 0x42, 0x14, 0x14, icon_bar_pictures);
    if (page_choice_1 == row) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    draw_text(load_text((unsigned char)toolbar_choices[row * 2] + 0x2580), (row / 0xe) * 0xc3 + 0x4e, (row % 0xe) * 0x14 + 0x42, 0);
    if (redraw != 0) {
        show_area((row / 0xe) * 0xc3 + 0x1e, (row % 0xe) * 0x14 + 0x42, 0xc3, 0x14);
    }
}
