/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00446d90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned int page_choice_1;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_box(int x, int y, int width, int height, int style);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_scenario_text(int redraw)
{
    int i;
    int j;
    int k;

    i = panel_x + 0xbe;
    j = panel_y + 0x37;
    draw_box(i, j, 0x10d, 0xaa, 0);
    text_colour = 0xdc;
    for (k = 0; k < 7; k = k + 1) {
        draw_text(load_text(page_choice_1 * 7 + k + 7), i + 5, k * 0x10 + j + 3, 0);
    }
    if (redraw != 0) {
        show_area(i, j, 0x10d, 0xaa);
    }
}
