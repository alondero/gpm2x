/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004462c0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char team_logo;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_split(int x, int width);
int upper_case(unsigned char *text);
int strcpy();

void draw_quick_start_page(void)
{
    int x;
    char text [100];

    draw_page_background(99);
    draw_split(0x16, 0x122, 0);
    text_colour = 0xb;
    x = draw_text(load_text(0x125d), 0x1c, 0x22, 4);
    strcpy(text, &team_names + (unsigned int)teams[0].name * 0x14);
    upper_case(text);
    draw_text(text, x + 4, 0x22, 6);
    draw_panel_text(load_text(0x125e), 0x1c, 0x50, 0, 0xdc);
    draw_picture(0, 0x10b, 0x8a, 0x20, 0x20, &team_logo);
}
