/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043f4c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int panel_y;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int panel_x;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int as_heading);

void draw_driver_history_panel(void)
{
    int e;

    e = 0;
    draw_panel_title(0);
    draw_panel_text(load_text(0x11b3), 0x14, 0x23, 0, 0xdc);
    text_colour = 0xdc;
    for (; e < 7; e = e + 1) {
        draw_text(load_text(e + 0x3ae7), panel_x + 0x14, e * 0x19 + panel_y + 0x3c, 0);
    }
}
