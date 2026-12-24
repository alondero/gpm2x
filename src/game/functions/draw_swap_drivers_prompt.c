/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00445c10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int page_choice_1;
extern int panel_y;
extern unsigned char text_buffer[];
extern int panel_x;
extern int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_swap_drivers_prompt(void)
{

    shade_area(panel_x + 0x14, panel_y + 0x20, 400, 0xf, 0x400);
    if (page_choice_1 == 0) {
        draw_panel_text(load_text(0x1250), 0x14, 0x20, 0, 0xdc);
    }
    else {
        draw_panel_text(load_text(0x1251), 0x14, 0x20, 0, 0xdc);
    }
    show_area(panel_x + 0x14, panel_y + 0x20, 400, 0xf);
}
