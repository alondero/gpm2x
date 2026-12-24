/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a5000.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);

void draw_banned_teams_page(void)
{
    int this_row_x;
    int g;
    int other_team;
    int i;

    i = 0x4b;
    other_team = 0;
    g = 0x41;
    this_row_x = 0x55;
    draw_page_background(0x2f);
    text_colour = 0xb;
    draw_text(load_text(0x3b30), g, 0x28, 4);
    i = i + 6;
    text_colour = 0xdc;
    draw_text(load_text(0x1c1a), g, i, 0);
    text_colour = 0xb;
    for (; other_team < 0xd; other_team = other_team + 1) {
        if (teams[other_team].absent != 0) {
            i = i + 0x10;
            draw_text(&team_names + (unsigned int)teams[other_team].name * 0x14,
                this_row_x, i, 0);
        }
    }
}
