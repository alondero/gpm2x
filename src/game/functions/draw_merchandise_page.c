/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047c9d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned char title_buffer[];
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_goods_ticks(int redraw);
int draw_merchandise_income(int redraw);
int draw_goods_row(int row, int highlighted, int redraw);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);

void draw_merchandise_page(void)
{
    int g;
    int unread_8;

    g = 0;
    unread_8 = 0;
    draw_page_background(0x33);
    text_colour = 0xb;
    draw_text_pair(load_text(0x3b3c), load_title(0x3b29), 0x14, 0x34);
    draw_text(load_text(0x3b2b), 0xfa, 0xed, 4);
    draw_goods_ticks(0);
    for (; g < 0x14; g = g + 1) {
        draw_goods_row(g, 0, 0);
    }
    draw_merchandise_income(0);
}
