/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a9d50.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "track.h"

extern unsigned char session_type;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_wrapped_text(char *text, unsigned int x, int y, unsigned char colour, int font, int right);
int sprintf();

void draw_qualifying_times_page(void)
{
    char this_text[200];
    int g;

    draw_page_background(0x21);
    sprintf(this_text, load_text(0x1c84), session_track.name);
    g = 0x3e;
    text_colour = 10;
    draw_wrapped_text(this_text, 0x13e, g + 2, 10, 9, 400);
    text_colour = 0xe0;
    draw_wrapped_text(this_text, 0x140, g, 0xe0, 9, 400);
    text_colour = 0xdc;
    g = 0x8a;
    draw_text(load_text(0x1b99), 6, g, 0);
    draw_text(load_text(0x1b99), 0x144, g, 0);
    draw_text(load_text(0x1b9a), 0x8e, g, 0);
    draw_text(load_text(0x1b9a), 0x1cb, g, 0);
    draw_text(load_text(0x1b9b), 0xe4, g, 0);
    draw_text(load_text(0x1b9b), 0x223, g, 0);
    if ((unsigned char)session_type == 5) {
        draw_text(load_text(0x1b9c), 0x124, g, 0);
        draw_text(load_text(0x1b9c), 0x263, g, 0);
    }
    if ((unsigned char)session_type < 5) {
    }
}
