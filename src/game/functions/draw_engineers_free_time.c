/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00461ed0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_number(int number, int x, int y, int font);
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int engineers_free_time(int team);
int restore_area(int x, int y, int width, int height);

void draw_engineers_free_time(int redraw)
{
    unsigned int i;
    unsigned int j;

    if (page_choice_1 != 0) {
        j = 300;
    }
    else {
        j = 0x14a;
    }
    restore_area(0x1e, j, 300, 0x12);
    text_colour = 0xdc;
    i = draw_text((unsigned char *)load_text(0x2228), 0x1e, j, 6);
    text_colour = 0xb;
    i = draw_number(engineers_free_time((int)player_team), i, j, 6);
    text_colour = 0xdc;
    draw_text((unsigned char *)load_text(0x2229), i, j, 6);
    if (redraw != 0) {
        show_area(0x1e, j, 0x212, 0x12);
    }
}
