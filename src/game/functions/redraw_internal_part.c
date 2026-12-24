/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00454760.

#include "control.h"

extern int page_choice_1;
extern int page_choice_2;
extern short player_team;
int draw_team_bar(int redraw);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int internal_parts_cost(unsigned int team);
int draw_component(int component);
int draw_mechanics_bar(unsigned int x, unsigned int y, unsigned int redraw);
int draw_chassis_weight(int team, int seat, int x, int y, int redraw);
int restore_area(int x, int y, int width, int height);

void redraw_internal_part(int component, int redraw)
{
    int the_dead;
    int y1_n;
    int the_x1;
    int this_height;
    int the_width;
    int the_local8;

    the_dead = internal_parts_cost((int)player_team);
    the_local8 = component + 5;
    if (component == 10) {
        the_local8 = the_local8 - 2;
    }
    the_x1 = page_controls[the_local8].left;
    y1_n = page_controls[the_local8].top;
    the_width = page_controls[the_local8].right - the_x1;
    this_height = page_controls[the_local8].bottom - y1_n;
    if (component >= 0) {
        restore_area(the_x1 - 0xb, y1_n, the_width + 0x12, this_height + 0x1a);
        draw_control(the_local8, 4);
        draw_component(component);
        show_area(the_x1 - 0xb, y1_n, the_width + 0x12, this_height + 0x1a);
    }
    draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, redraw);
    draw_team_bar(redraw);
    draw_mechanics_bar(0x56, 0x3a, redraw);
    if (redraw != 0) {
        show_area(0xd2, 0x1ae, 0xdc, 0x20);
    }
}
