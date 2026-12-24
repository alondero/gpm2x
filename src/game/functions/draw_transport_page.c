/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a6590.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char flag_picture;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_transport_row(int row, int redraw);

void draw_transport_page(void)
{
    int p;

    p = 0;
    draw_page_background(0x32);
    draw_picture(0, 0x138, 0x3c, 0x40, 0x20, &flag_picture);
    text_colour = 0xb;
    draw_text(load_text(0x1c52), 0x1e, 0x40, 4);
    text_colour = 100;
    draw_text(load_text(0x1c53), 0x1e, 100, 0);
    draw_text(load_text(0x1c54), 0x1e, 0x78, 0);
    draw_text(load_text(0x1c55), 0x1e, 0x8c, 0);
    draw_text(load_text(0x79), 0x1e, 0xa0, 0);
    draw_text(load_text(0x881), 0x1e, 0xd2, 0);
    draw_text(load_text(0x1c56), 0x1e, 0xe6, 0);
    text_colour = 0xdc;
    draw_text(load_text(0xca), 0x1e, 0x54, 0);
    draw_text(load_text(0x1c57), 0x1e, 0xc2, 0);
    text_colour = 0xdc;
    draw_text(load_text(0x1c58), 0x1e, 0x108, 0);
    text_colour = 100;
    draw_text(load_text(0x891), 0x1e, 0x118, 0);
    text_colour = 100;
    draw_text(load_text(0x1814), 0x14e, 0x56, 0);
    for (; p < 7; p = p + 1) {
        draw_transport_row(p, 0);
    }
}
