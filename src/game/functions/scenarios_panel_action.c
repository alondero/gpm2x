/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00446e70.

#include "team.h"

extern int page_choice_1;
extern int panel_y;
extern int panel_x;
extern int panel_control;
int close_panel(unsigned char flags);
int show_main_page(void);
int show_career_options_page(void);
int set_up_new_game(void);
int draw_wide_button(int x, int y, int tiles, int pressed, int first_text, int text_number, int redraw);
int draw_scenario_text(int redraw);

void scenarios_panel_action(void)
{
    int old;

    switch (panel_control) {
    case 0:
        teams[0].scenario = (char)(page_choice_1 + 1);
        close_panel(4);
        set_up_new_game();
        show_main_page();
        break;
    case 1:
        close_panel(4);
        show_career_options_page();
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        if (panel_control - 2 != page_choice_1) {
            old = page_choice_1;
            page_choice_1 = panel_control - 2;
            draw_wide_button(panel_x + 0x14, old * 0x23 + panel_y + 0x37, 3, 0, 1, old, 1);
            draw_wide_button(panel_x + 0x14, page_choice_1 * 0x23 + panel_y + 0x37, 3, 1, 1, page_choice_1,
                1);
            draw_scenario_text(1);
        }
        break;
    case 7:
        panel_control = page_choice_1 + 2;
        panel_control++;
        if (6 < panel_control) {
            panel_control = 2;
        }
        scenarios_panel_action();
        break;
    }
}
