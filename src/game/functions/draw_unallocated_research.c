/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00476390.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int unshared_line_percent(int team, int role);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_unallocated_research(int role, int redraw)
{
    int i;
    int x;
    char the_money[152];

    restore_area(0x28, role * 0x10 + 0x136, 0x14a, 0x10);
    text_colour = 0xdc;
    i = role * 0x10 + 0x136;
    x = draw_text(load_text(role + 0x17fc), 0x28, i, 0);
    text_colour = 0xb;
    sprintf(the_money, "%d", unshared_line_percent((int)player_team, role));
    x = draw_text(the_money, x + 6, i, 0);
    text_colour = 0xdc;
    x = draw_text("%", x + 2, i, 0);
    x = draw_text(load_text(0x17ff), x + 6, i, 0);
    if (redraw != 0) {
        show_area(0x28, i, 0x14a, 0x10);
    }
}
