/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f05b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int sprintf();

void draw_contract_details(int supplier, unsigned int text, unsigned int races)
{
    unsigned int the_x;
    int g;
    unsigned int i;
    char the_text[200];

    the_x = 0x1e;
    g = 0x148;
    text_colour = 0xb;
    draw_text(load_text(0x22e4), the_x, g, 0);
    text_colour = 0xdc;
    if (supplier != -1) {
        g = g + 0x10;
        i = draw_text(load_text(0x22e6), the_x, g, 0);
        text_colour = 0xb;
        draw_text(text, i, g, 0);
        text_colour = 0xdc;
        g = g + 0x10;
        i = draw_text(load_text(0x22e7), the_x, g, 0);
        text_colour = 0xb;
        sprintf(the_text, load_text(0x22e8), races);
        draw_text(the_text, i, g, 0);
    }
    else {
        g = g + 0x10;
        i = draw_text(load_text(0x22e6), the_x, g, 0);
        text_colour = 0xb;
        draw_text(load_text(0x22e9), i, g, 0);
    }
}
