/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00476520.

#include "team.h"

extern int page_choice_1;
extern short player_team;
extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_department_split(int redraw)
{
    int x_2;
    int i;
    char the_text[40];
    int the_overall;

    the_overall = teams[player_team].line_share[page_choice_1].overall;
    if (page_choice_1 == 0) {
        i = 0xc5;
    }
    else if (page_choice_1 == 1) {
        i = 0xa8;
    }
    else {
        i = 0xda;
    }
    x_2 = 0x103;
    restore_area(i, 0x54, 0x28, 0x14);
    text_colour = 0xb;
    sprintf(the_text, "%d %%", (int)the_overall);
    draw_text(the_text, i, 0x5a, 6);
    restore_area(x_2, 0x6a, 0x28, 0x14);
    sprintf(the_text, "%d %%", 100 - the_overall);
    draw_text(the_text, x_2, 0x6a, 0);
    if (redraw == 1) {
        show_area(i, 0x54, 0x28, 0x14);
        show_area(x_2, 0x6a, 0x28, 0x14);
    }
}
