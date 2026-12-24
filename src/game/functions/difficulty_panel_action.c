/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00449c40.

#include "control.h"
#include "team.h"

extern int difficulty_panel_kind;
extern char new_game_is_open;
extern int difficulty_choice;
extern int page_choice_1;
extern int panel_control;
extern short game_difficulty;
extern int close_panel();
extern int show_career_options_page();
extern int show_team_selection_panel();
extern int show_quick_start_page();
extern int show_scenarios_panel();
extern int draw_wide_button();
extern int show_link_play_panel();

void difficulty_panel_action(void)
{
    int text_number;

    switch (panel_control) {
    case 0:
        game_difficulty = page_choice_1;
        teams[0].difficulty = (char)page_choice_1;
        switch (difficulty_panel_kind) {
        case 0:
            new_game_is_open = 0;
            show_quick_start_page();
            break;
        case 1:
            show_team_selection_panel();
            break;
        case 2:
            show_scenarios_panel();
            break;
        case 3:
            difficulty_choice = page_choice_1;
            show_link_play_panel();
            break;
        }
        return;
    case 1:
        close_panel(4);
        show_career_options_page();
        return;
    case 7:
        panel_control = page_choice_1 + 2;
        panel_control++;
        if (panel_control > 6) {
            panel_control = 2;
        }
        difficulty_panel_action();
        return;
    default:
        text_number = page_choice_1;
        page_choice_1 = panel_control - 2;
        if (page_choice_1 != text_number) {
            draw_wide_button(panel_controls[text_number + 2].left, panel_controls[text_number + 2].top, 4, 0, 0x1cbb, text_number, 1);
            draw_wide_button(panel_controls[page_choice_1 + 2].left, panel_controls[page_choice_1 + 2].top, 4, 1, 0x1cbb, page_choice_1, 1);
        }
        return;
    }
}
