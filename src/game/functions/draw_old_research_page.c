/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004757c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int load_backdrop(char *name, unsigned int flags);

void draw_old_research_page(void)
{

    text_colour = 0xb;
    draw_centred_text(load_text(0x17ed), 0x140, 0x46, 0);
    load_backdrop("td_rad.pcx", 0x14);
}
