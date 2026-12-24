/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00406de0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int panel_y;
extern unsigned char text_colour;
extern unsigned int panel_x;
int draw_text(unsigned char *text, int x, int y, int font);

void draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour)
{
    text_colour = colour;
    draw_text(text, panel_x + x, panel_y + y, font);
    return;
}
