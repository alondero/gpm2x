/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040ec50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_toolbar_icon_list(void);
int draw_old_tick(void);
int frame_controls(int first, int last, unsigned int flags);

void draw_toolbar_options_page(void)
{
    draw_page_background(0x38);
    frame_controls(7, 7, 1);
    frame_controls(8, 8, 1);
    frame_controls(9, 9, 1);
    text_colour = 0xb;
    draw_text(load_text(0x21f9), 0x1e, 0x2a, 4);
    text_colour = 0xb;
    draw_text(load_text(0x1d62), 0x37, 0x172, 0);
    draw_toolbar_icon_list();
    draw_old_tick();
}
