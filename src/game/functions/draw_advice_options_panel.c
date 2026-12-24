/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040e6e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "settings.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int palette_is_black(void);
int load_backdrop(char *name, int flags);

void draw_advice_options_panel(void)
{

    load_backdrop("per_grp.pcx", 0x34);
    load_backdrop("td_pman.pcx", 0x34);
    text_colour = 0xdc;
    draw_text(load_text(0x12c3), 0x127, 0x113, 0);
    draw_text(load_text(0x12c4), 0x127, 0x122, 0);
    draw_text(load_text(0x12c5), 0x127, 0x131, 0);
    if (palette_is_black() != 0) {
        text_colour = 0x8e;
    }
    else {
        text_colour = 100;
    }
    if ((settings.game_options & 8) != 0) {
        draw_text(load_text(0x23fb), 0x127, 0x145, 0);
    }
    else {
        draw_text(load_text(0x23fc), 0x127, 0x145, 0);
    }
}
