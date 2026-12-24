/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046a030.

#include "chassis.h"

extern int page_choice_2;
extern int page_choice_3;
extern short player_team;
extern char page_background;
extern int panel_control;
int close_panel(int flags);
int refresh_panel();
int show_page_busy(int flags);
int draw_swap_car_panel(void);

void swap_car_panel_action(void)
{
    struct chassis chassis_l;

    switch (panel_control) {
    case 0:
        if (page_choice_3 == page_choice_2) {
            close_panel(0);
        }
        else {
            close_panel(4);
            chassis_l = chassis[player_team][page_choice_2];
            chassis[player_team][page_choice_2] = chassis[player_team][page_choice_3];
            chassis[player_team][page_choice_3] = chassis_l;
            page_background = 0xff;
            show_page_busy(0);
        }
        break;
    default:
        page_choice_2 = panel_control - 1;
        draw_swap_car_panel();
        refresh_panel();
        break;
    }
}
