/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040df80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern char text_colour;
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int palette_is_black(void);

void draw_race_news_options_panel(void)
{
    int c;

    for (c = 0; c < 4; c = c + 1) {
        draw_panel_text(load_text(c + 0x21f5), 0x14, c * 0x30 + 0x28, 0, 0xdc);
    }
    if (palette_is_black() != 0) {
        text_colour = -0x24;
    }
    else {
        text_colour = -0x24;
    }
    draw_panel_text(load_text(0x12ad), 0xf7, 0x28, 0, (int)text_colour);
    draw_panel_text(load_text(0x12ae), 0xf7, 0x38, 0, (int)text_colour);
    draw_panel_text(load_text(0x12af), 0xf7, 0x48, 0, (int)text_colour);
}
