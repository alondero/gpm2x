/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040e2d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);

void draw_sound_options_panel(void)
{

    draw_panel_text(load_text(0x12b7), 0x14, 0x28, 0, 0xdc);
    draw_panel_text(load_text(0x2439), 0x14, 0x58, 0, 0xdc);
    draw_panel_text(load_text(0x3b13), 0x14, 0x88, 0, 0xdc);
}
