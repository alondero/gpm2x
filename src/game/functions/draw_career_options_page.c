/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043bc80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_split(int x, int width);

void draw_career_options_page(void)
{

    draw_page_background(99);
    draw_split(0x16, 0xd8, 0);
    text_colour = 0xb;
    draw_text(load_text(0x113a), 0x22, 0x22, 4);
}
