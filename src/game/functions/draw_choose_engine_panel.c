/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00441df0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"

extern unsigned char text_buffer[];
extern char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_panel_title(int as_heading);
int draw_choose_engine_row(int engine, int redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_choose_engine_panel(void)
{

    int i;

    draw_page_background(99);
    draw_panel_title(0);
    frame_controls(2, 0x11, 1);
    text_colour = 0xdc;
    draw_text(load_text(0x120d), panel_controls[2].left, 0x38, 0);
    for (i = 0; i < 0x10; i = i + 1) {
        draw_choose_engine_row(i, 0);
    }
}
