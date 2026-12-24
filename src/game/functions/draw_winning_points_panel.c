/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043e1b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_page_background(char background);
int draw_panel_title(int as_heading);
int sprintf();
int strcpy();

void draw_winning_points_panel(void)
{
    char text_9[12];
    int loop_2;
    int this_dead;

    loop_2 = 0;
    this_dead = 1;
    draw_page_background(99);
    draw_panel_title(0);
    draw_panel_text(load_text(0x1195), 0x17, 0xf2, 0, 0xdc);
    draw_panel_text(load_text(0x1196), 0x17, 0x23, 0, 0xdc);
    draw_panel_text(load_text(0x1197), 0x49, 0x23, 0, 0xdc);
    draw_panel_text(load_text(0x1198), 0xba, 0x23, 0, 0xdc);
    draw_panel_text(load_text(0x1199), 0xea, 0x23, 0, 0xdc);
    for (; loop_2 < 10; loop_2 = loop_2 + 1) {
        if (loop_2 == 9) {
            strcpy(text_9, "10.");
        }
        else {
            sprintf(text_9, " %d.", loop_2 + 1);
        }
        draw_panel_text(text_9, 0x1e, loop_2 * 0x12 + 0x38, 0, 0xdc);
        sprintf(text_9, "%d.", loop_2 + 0xb);
        draw_panel_text(text_9, 0xc1, loop_2 * 0x12 + 0x38, 0, 0xdc);
    }
    text_colour = 0xdc;
    draw_text(load_text(0x119a), 0x28, 0x139, 0);
    text_colour = 0xdc;
    draw_text(load_text(0x3b0e), 0x28, 0x15d, 0);
}
