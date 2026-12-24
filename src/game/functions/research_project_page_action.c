/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00478e80.

#include "control.h"
#include "text.h"
#include "team.h"

extern int active_control;
extern short player_team;
extern int mouse_x;
extern int app_instance;
extern char unsaved_changes;
extern char title_buffer[];
extern int main_window;
extern char text_buffer[];
extern int page_choice_2;
extern int advance_game();
extern int show_message();
extern int show_page();
extern int release_control();
extern int icon_bar_action();
extern int draw_research_bar();
extern int draw_unallocated_research();
extern int unshared_line_percent();
extern int show_research_projects_page();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void research_project_page_action(void)
{
    int row;
    int line;
    int percent_left_n;
    int line_9;
    int unread_h;
    int unread_8;
    int role_j;

    switch (active_control) {
    case 0:
        advance_game(0);
        return;
    case 1:
        show_research_projects_page();
        return;
    case 2:
        if (page_choice_2-- == 0) {
            page_choice_2 = 8;
        }
        show_page(0);
        return;
    case 3:
        if (page_choice_2++ == 8) {
            page_choice_2 = 0;
        }
        show_page(0);
        return;
    case 4:
    case 7:
    case 0xa:
        if (teams[player_team].line_progress[page_choice_2] == 0x64) {
            release_control();
            show_message(main_window, load_text(0x1f2c), load_title(0x67), 0);
        }
        else {
            role_j = (active_control - 4) / 3;
            if (teams[player_team].line_share[role_j].line[page_choice_2] < 0x64 && unshared_line_percent(player_team, role_j) > 0) {
                teams[player_team].line_share[role_j].line[page_choice_2]++;
            }
            unsaved_changes = 1;
            draw_research_bar(page_choice_2, role_j, 2);
            draw_unallocated_research(role_j, 1);
        }
        return;
    case 5:
    case 8:
    case 0xb:
        if (teams[player_team].line_progress[page_choice_2] == 0x64) {
            release_control();
            show_message(main_window, load_text(0x1f2c), load_title(0x67), 0);
        }
        else {
            role_j = (active_control - 5) / 3;
            if (teams[player_team].line_share[role_j].line[page_choice_2] > 0) {
                teams[player_team].line_share[role_j].line[page_choice_2]--;
            }
            unsaved_changes = 1;
            draw_research_bar(page_choice_2, role_j, 2);
            draw_unallocated_research(role_j, 1);
        }
        return;
    case 6:
    case 9:
    case 0xc:
        if (teams[player_team].line_progress[page_choice_2] == 0x64) {
            release_control();
            show_message(main_window, load_text(0x1f2c), load_title(0x67), 0);
            return;
        }
        role_j = (active_control - 6) / 3;
        line = mouse_x - (page_controls[active_control].left + 4);
        percent_left_n = unshared_line_percent(player_team, role_j);
        line_9 = teams[player_team].line_share[role_j].line[page_choice_2];
        row = (active_control - 6) / 3;
        unread_h = 0x82;
        unread_8 = row * 0x14 + 0x82;
        line = line > 0 ? line : 0;
        if (line - line_9 > percent_left_n) {
            line = line_9 + percent_left_n;
        }
        teams[player_team].line_share[role_j].line[page_choice_2] = line;
        draw_research_bar(page_choice_2, role_j, 2);
        draw_unallocated_research(role_j, 1);
        unsaved_changes = 1;
        return;
        break;
    default:
        icon_bar_action();
        return;
    }
}
