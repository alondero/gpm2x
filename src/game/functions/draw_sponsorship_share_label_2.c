/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00422940.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int restore_area(int x, int y, int width, int height);

void draw_sponsorship_share_label_2(void)
{
    int the_original;
    int i;

    the_original = (int)(char)text_colour;
    restore_area(0x177, 0xb1, 0x9b, 0x2d);
    i = 0x179;
    restore_area(0x1fb, 0xc6, 0x50, 0x15);
    text_colour = 100;
    draw_text(load_text(0x196e), i, 0xb5, 0);
    draw_text(load_text(0x196f), i, 0xc4, 0);
    text_colour = (unsigned char)the_original;
}
