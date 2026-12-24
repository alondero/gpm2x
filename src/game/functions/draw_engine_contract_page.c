/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00451830.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_page_background(char background);
int draw_negotiation_strip(void);
int draw_engine_details(int redraw);

void draw_engine_contract_page(void)
{
    int resource;
    int x;

    resource = 0x2213;
    draw_page_background(0x2b);
    draw_negotiation_strip();
    text_colour = 0xb;
    x = draw_panel_text(load_text(0x3af6), 0x1e, 0x41, 4, 0xb) + 10;
    draw_panel_text(load_text(0x1775), x, 0x41, 6, 0xb);
    text_colour = 0xdc;
    draw_text(load_text(resource++), 0x23, 0x69, 0);
    draw_text(load_text(0x1779), 0x23, 0x7d, 0);
    draw_text(load_text(0x1776), 0x23, 0x91, 0);
    draw_text(load_text(0x1777), 0x23, 0xa5, 0);
    draw_text(load_text(0x177a), 0x23, 0xb9, 0);
    draw_text(load_text(resource++), 200, 0xb9, 0);
    draw_text(load_text(resource++), 200, 0x69, 0);
    draw_engine_details(0);
}
