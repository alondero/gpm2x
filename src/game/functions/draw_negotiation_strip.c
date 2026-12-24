/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00429f90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern short page_context;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int load_backdrop(char *name, unsigned int flags);

void draw_negotiation_strip(void)
{
    int this_old_colour;

    this_old_colour = text_colour;
    if (page_context != 10) {
    }
    else {
        load_backdrop("mtcstrip.pcx", 0x24);
        text_colour = 10;
        draw_centred_text(load_text(0x2210), 300, 4, 7);
    }
}
