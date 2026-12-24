/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004280b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);

void draw_salary_panel(void)
{
    int this_y;
    this_y = 200;
    text_colour = 0xb;
    draw_text(load_text(0x19b4), 0x15e, this_y, 0);
    this_y = this_y + 0x10;
    draw_text(load_text(0x19b5), 0x15e, this_y, 0);
    this_y = this_y + 0x10;
    draw_text(load_text(0x19b6), 0x15e, this_y, 0);
}
