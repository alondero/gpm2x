/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040d500.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern char text_buffer[];
extern char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_menu_strip(void);
int sprintf();

void draw_menu_titles(void)
{

    char text [200];
    int the_old_colour;

    the_old_colour = (int)text_colour;
    draw_menu_strip();
    text_colour = 10;
    sprintf(text, "\\&%s", load_text(0x2522));
    draw_text(text, 10, 4, 7);
    sprintf(text, "\\&%s", load_text(0x2523));
    draw_text(text, 0x32, 4, 7);
    sprintf(text, "\\&%s", load_text(0x2524));
    draw_text(text, 0x73, 4, 7);
    text_colour = (unsigned char)the_old_colour;
}
