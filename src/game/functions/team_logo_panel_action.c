/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043dcb0.

#include "control.h"
#include "team.h"

extern int chosen_value;
extern int page_choice_1;
extern int page_choice_2;
extern int mouse_x;
extern int panel_y;
extern int panel_x;
extern int graphics_buffer;
extern int panel_control;
extern int close_panel();
extern int refresh_panel();
extern int draw_picture();
extern int restart_teams_panel();
extern int draw_outline();
extern int return_to_teams_panel();
extern int show_quick_start_page();
extern int shade_box();

void team_logo_panel_action(void)
{
    int logo_column;
    int picture_4;
    int k;
    int n;
    int first_x;
    int logos_top;

    logo_column = (mouse_x - panel_controls[2].left) / 0x26;
    picture_4 = chosen_value;
    switch (panel_control) {
    case 0:
        teams[page_choice_1].logo = (char)chosen_value;
    case 1:
        close_panel(4);
        if (page_choice_2 == 0) {
            restart_teams_panel();
        }
        else {
            if (page_choice_2 == 1) {
                return_to_teams_panel();
            }
            else {
                if (page_choice_2 == 2) {
                    show_quick_start_page();
                }
            }
        }
        return;
    case 2:
        chosen_value = logo_column;
        break;
    case 3:
        chosen_value = logo_column + 8;
        break;
    case 4:
        chosen_value = logo_column + 0x10;
        break;
    case 5:
        chosen_value = logo_column + 0x18;
        break;
    case 6:
        chosen_value = logo_column + 0x20;
        break;
    case 7:
        if (chosen_value % 8 != 0) {
            chosen_value--;
        }
        else {
            panel_control = 0;
        }
        break;
    case 8:
        if (chosen_value % 8 != 7) {
            chosen_value++;
        }
        else {
            panel_control = 0;
        }
        break;
    case 9:
        if (chosen_value > 7) {
            chosen_value -= 8;
        }
        else {
            panel_control = 0;
        }
        break;
    case 0xa:
        if (chosen_value < 0x20) {
            chosen_value += 8;
        }
        else {
            panel_control = 0;
        }
        break;
    }
    if (panel_control != 0) {
        first_x = panel_x + 0x19;
        logos_top = panel_y + 0x37;
        k = picture_4 % 8 * 0x26 + first_x;
        n = picture_4 / 8 * 0x26 + logos_top;
        shade_box(k - 2, n - 2, 0x24, 0x24, 0x700);
        draw_picture(picture_4, k, n, 0x20, 0x20, graphics_buffer);
        k = chosen_value % 8 * 0x26 + first_x;
        n = chosen_value / 8 * 0x26 + logos_top;
        draw_outline(k - 2, n - 2, 0x24, 0x24, 0xb);
        refresh_panel();
    }
}
