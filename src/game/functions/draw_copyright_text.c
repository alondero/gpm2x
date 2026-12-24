/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ef170.

#define WIN32_LEAN_AND_MEAN
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strchr
#undef strcpy
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int fill_area(int x, int y, int width, int height, int colour);
int strchr();
int strcpy();

void draw_copyright_text(void)
{
    char *the_current;
    int j;
    char *the_newline;
    char the_text[200];
    char the_copy[200];

    j = 400;
    strcpy(the_text, load_text(0x251c));
    fill_area(0xf, 0x18b, 0x262, 0x37, 10);
    text_colour = 0xb;
    strcpy(the_copy, the_text);
    the_current = the_text;
    do {
        the_newline = strchr(the_current, 10);
        if (the_newline != (char *)0x0) {
            *the_newline = 0;
        }
        draw_centred_text(the_current, 0x140, j, 0);
        j = j + 0xf;
        if (the_newline != (char *)0x0) {
            the_current = the_newline + 1;
        }
    } while (the_newline != (char *)0x0);
}
