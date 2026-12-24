/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00444620.

#include "team.h"
#include "control.h"

extern short page_context;
extern char new_game_is_open;
extern int page_choice_1;
extern int page_choice_2;
extern char team_names[];
extern int mouse_y;
extern char panel_text[];
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int manager_names[];
extern int close_panel();
extern int show_main_page();
extern int name_every_chassis();
extern int set_up_new_game();
extern int change_team_control();
extern int show_customise_game_panel();
extern int show_team_logo_panel();
extern int show_choose_engine_panel();
extern int show_choose_circuit_page();
extern int move_players_first();
extern int show_car_colours_panel();
extern int show_time_control_panel();
extern int next_panel_text_field();
extern int save_or_load();
extern int strcpy();

void customise_teams_panel_action(void)
{
    int this_team;
    int d;

    this_team = (mouse_y - 0x57) / 0x12;
    d = this_team * 0x12 + 0x57;
    page_choice_2 = 1;
    switch (panel_control) {
    case -1:
        next_panel_text_field(5, 0x1e);
        return;
    case 0:
        close_panel(4);
        move_players_first();
        show_customise_game_panel();
        return;
    case 1:
        if (this_team < 0xd) {
            close_panel(4);
            page_choice_1 = this_team;
            show_team_logo_panel();
        }
        return;
    case 2:
        if (this_team < 0xd) {
            change_team_control(d, this_team);
        }
        return;
    case 3:
        if (this_team < 0xd) {
            close_panel(4);
            page_choice_1 = this_team;
            show_choose_engine_panel();
        }
        return;
    case 4:
        if (this_team < 0xd) {
            close_panel(4);
            page_choice_1 = this_team;
            page_context = 0;
            show_choose_circuit_page();
        }
        return;
    case 0x1f:
        if (chosen_value() == 1) {
            close_panel(4);
            page_context = 1;
            show_car_colours_panel();
        }
        else {
            close_panel(4);
            move_players_first();
            set_up_new_game();
            name_every_chassis();
            if (show_time_control_panel() == 0) {
                show_main_page();
            }
            new_game_is_open = 0;
        }
        return;
    case 0x20:
        save_or_load(0x10, "");
        return;
    case 0x21:
        close_panel(4);
        page_context = 2;
        show_car_colours_panel();
        return;
    default:
        d = panel_control - 1 | 1;
        strcpy((int)(team_names + teams[d - 5 >> 1].name * 0x14), (int)(panel_text + d * 0x32));
        strcpy(manager_names[teams[d - 5 >> 1].manager], (int)(panel_text + (d + 1) * 0x32));
        return;
    }
}
