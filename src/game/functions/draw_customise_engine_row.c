/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00440850.

#include "control.h"
#include "engine.h"
#include "staff.h"
#include "team.h"

extern unsigned int page_choice_2;
extern unsigned char team_names;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned char * ability_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_customise_engine_row(int row, int redraw)
{
    int this_height;
    int i;
    unsigned char *the_text;
    unsigned char *text_2;

    this_height = 0x14;
    switch(page_choice_2) {
    case 1:
        text_2 = &team_names +
            (unsigned int)teams[designers[row].team].name * 0x14;
        the_text = ability_names[designers[row].ability];
        break;
    case 2:
        text_2 = &team_names +
            (unsigned int)teams[engineers[row].team].name * 0x14;
        the_text = ability_names[engineers[row].ability];
        break;
    case 3:
        text_2 = &team_names +
            (unsigned int)teams[mechanics[row].team].name * 0x14;
        the_text = ability_names[mechanics[row].ability];
        break;
    case 4:
        text_2 = &team_names +
            (unsigned int)teams[commercial_managers[row].team].name * 0x14;
        the_text = ability_names[commercial_managers[row].ability];
        break;
    case 5:
        the_text = ability_names[engines[row].quality];
        break;
    }
    text_colour = 0xb;
    i = this_height * row + 0x4f;
    if (page_choice_2 != 5) {
        draw_text(text_2, panel_x + 200, i, 0);
        draw_text(the_text, 0x15d, i, 0);
    }
    else {
        draw_text(the_text, 0x1c1, i, 0);
    }
    draw_line(panel_controls[2].left, i + 0x10, panel_controls[2].right, i + 0x10, 0xe);
    if (redraw != 0) {
        show_area(0x15d, i, 200, this_height);
    }
}
