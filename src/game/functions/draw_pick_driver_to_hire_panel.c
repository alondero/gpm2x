/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00416180.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char marked_hire_seat;
extern unsigned char chosen_seat;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern char text_colour;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
int draw_panel_text();
unsigned char * driver_name(int driver);
unsigned int driver_has_next_contract(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int frame_controls(int first, int last, unsigned int flags);

void draw_pick_driver_to_hire_panel(void)
{
    int seat;
    int outer_2 = 0;
    unsigned int team_4 = 0;
    int the_index;
    int this_coords[3] = {0xb4, 0x140, 0x1cc};

    frame_controls(4, panel_control_count - 1, 1);
    draw_panel_text(load_text(0x2203), 0x14, 0x24, 0, 0xdc);
    draw_panel_text(load_text(0x134), 0xb4, 0x24, 0, 0xdc);
    draw_panel_text(load_text(0x135), 0x140, 0x24, 0, 0xdc);
    draw_panel_text(load_text(0x136), 0x1cc, 0x24, 0, 0xdc);
    goto outer_test;
outer_increment:
    outer_2++;
outer_test:
    if (((int)panel_control_count - 4) > outer_2) {
        team_4 = panel_controls[outer_2 + 4].value;
        if (chosen_seat == team_4) {
            text_colour = 'd';
        }
        else {
            text_colour = -0x24;
        }
        draw_panel_text(&team_names + (unsigned int)teams[team_4].name * 0x14, 0x14,
            panel_controls[outer_2 + 4].top - panel_y, 0, (int)text_colour);
        for (seat = 0; seat < 3; seat++) {
            if ((marked_hire_seat == seat) && (chosen_seat == team_4)) {
                text_colour = -0x24;
            }
            else {
                text_colour = 11;
            }
            the_index = find_driver(team_4, seat) - 1;
            if (0 <= the_index) {
                if (driver_has_next_contract(the_index) != 0) {
                    text_colour = -0x20;
                }
            }
            if (0 <= the_index) {
                draw_panel_text(driver_name(the_index), this_coords[seat],
                    panel_controls[outer_2 + 4].top - panel_y, 0,
                    (int)text_colour);
            }
            else {
                draw_panel_text(load_text(0x125c), this_coords[seat],
                    panel_controls[outer_2 + 4].top - panel_y, 0, (int)text_colour);
            }
        }
        goto outer_increment;
    }
}
