/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00444ce0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int draw_main_button(int button);

void draw_main_picture_page(void)
{

    int i;

    i = 0;
    draw_page_background(0x2d);
    save_screen();
    load_backdrop("mtcstrip.pcx", 0x24);
    for (; i < 0xb; i = i + 1) {
        draw_main_button(i);
    }
    text_colour = 10;
    draw_text(load_text(0x1248), 10, 3, 7);
}
