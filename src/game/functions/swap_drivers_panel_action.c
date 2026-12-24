/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00445e60.

#include "driver.h"

extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern int mouse_y;
extern int scratch_buffer;
extern int panel_control;
extern int close_panel();
extern int show_customise_game_panel();
extern int find_driver();
extern int draw_swap_drivers_prompt();
extern int draw_team_driver();
extern int shade_control();
extern int enable_control();

void swap_drivers_panel_action(void)
{
    char *scratch_buffer_2;
    int other_driver_number_2;
    int driver_number_index;
    unsigned char the_driver;
    int other_team;

    other_team = mouse_y - 0x7f >> 4;
    scratch_buffer_2 = (char *)scratch_buffer;
    the_driver = 0;
    other_team = other_team > 0 ? other_team : 0;
    switch (panel_control) {
    case 1:
        for (; the_driver < 0x4e; the_driver++) {
            drivers[the_driver].team = *scratch_buffer_2;
            scratch_buffer_2++;
            drivers[the_driver].seat = *scratch_buffer_2;
            scratch_buffer_2++;
        }
    case 0:
        page_choice_1 = 0;
        close_panel(4);
        show_customise_game_panel();
        return;
    case 2:
        page_choice_1 = 0;
        shade_control(2, 1);
        draw_team_driver(page_choice_3, page_choice_3, page_choice_2, 0xb, 0, 1);
        draw_swap_drivers_prompt(1);
        return;
    default:
        if (other_team < 0xd) {
            if (page_choice_1 == 0) {
                page_choice_1 = 1;
                page_choice_2 = panel_control - 3;
                page_choice_3 = other_team;
                enable_control(2, 1);
                draw_team_driver(page_choice_3, page_choice_3, page_choice_2, 0xdc, 0, 1);
                draw_swap_drivers_prompt(1);
            }
            else {
                page_choice_1 = 0;
                other_driver_number_2 = find_driver(page_choice_3, page_choice_2);
                driver_number_index = find_driver(other_team, panel_control - 3);
                if (other_driver_number_2 != 0) {
                    drivers[other_driver_number_2 - 1].team = (char)other_team;
                    drivers[other_driver_number_2 - 1].seat = panel_control - 3;
                }
                if (driver_number_index != 0) {
                    drivers[driver_number_index - 1].team = *(char *)&page_choice_3;
                    drivers[driver_number_index - 1].seat = *(char *)&page_choice_2;
                }
                draw_team_driver(other_team, other_team, panel_control - 3, 0xb, 0, 1);
                draw_team_driver(page_choice_3, page_choice_3, page_choice_2, 0xb, 0, 1);
                shade_control(2, 1);
                draw_swap_drivers_prompt(1);
            }
        }
        return;
    }
}
