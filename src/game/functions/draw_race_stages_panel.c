/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040dbd0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern char text_colour;
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int palette_is_black(void);
int load_backdrop(char *name, unsigned int flags);

void draw_race_stages_panel(void)
{
    int e;

    e = 0;
    load_backdrop("td_winp2.pcx", 0x34);
    for (; e < 5; e = e + 1) {
        draw_panel_text(load_text(e + 0x262), 0x14, e * 0x30 + 0x28, 0, 0xdc);
    }
    if (palette_is_black() != 0) {
        text_colour = -0x24;
    }
    else {
        text_colour = -0x24;
    }
    draw_panel_text(load_text(0x12a3), 0xfa, 0x28, 0, (int)text_colour);
    draw_panel_text(load_text(0x12a4), 0xfa, 0x38, 0, (int)text_colour);
}
