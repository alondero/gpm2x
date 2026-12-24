/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047f1a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_number(int number, int x, int y, int font);
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sponsors_free_time(int team);
int restore_area(int x, int y, int width, int height);

void draw_sponsors_free_time(int redraw)
{
    unsigned int i;

    restore_area(0x1e, 0x16d, 0x15e, 0x12);
    text_colour = 100;
    i = draw_text((unsigned char *)load_text(0x2271), 0x1e, 0x16d, 6);
    text_colour = 0xb;
    i = draw_number(sponsors_free_time((int)player_team), i, 0x16d, 6);
    text_colour = 100;
    draw_text((unsigned char *)load_text(0x2272), i, 0x16d, 6);
    if (redraw != 0) {
        show_area(0x1e, 0x16d, 0x212, 0x12);
    }
}
