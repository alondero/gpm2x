/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00526b70.

#include "car.h"
#include "team.h"

extern short focus_choices[];
extern short focus_choice;
extern char team_names;
extern int panel_y;
extern char text_colour;
extern int panel_x;
int draw_panel_text();
unsigned char * driver_name(int driver);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int car_number(int car);
int sprintf();

void draw_focus_car_row(int row, int redraw)
{
    int this_carid;
    int shade_a;
    int j;
    char the_text[8];
    int i;

    this_carid = (int)focus_choices[row];
    if (row >= 0xd) {
        i = 0xf0;
    }
    else {
        i = 0x23;
    }
    j = (row >= 0xd ? (row - 0xd) * 0x10 : row << 4) + 0x24;
    sprintf(the_text, "%d", car_number(this_carid));
    if (focus_choice == row) {
        text_colour = 'd';
        shade_a = (int)(char)text_colour;
    }
    else {
        text_colour = 11;
        shade_a = 0xdc;
    }
    draw_panel_text(the_text, i, j, 0, text_colour);
    draw_panel_text(driver_name((int)cars[this_carid].driver),
        i + 0x19, j, 0, shade_a);
    draw_panel_text(&team_names +
        (unsigned int)teams[cars[this_carid].team].name
        * 0x14, i + 0x8c, j, 0, (int)text_colour);
    if (redraw != 0) {
        show_area(i + panel_x, (panel_y + sizeof(char) - 1) + j, 200, 0x10);
    }
}
