/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00476650.

#include "control.h"
#include "team.h"

extern int page_choice_1;
extern int mouse_x;
extern short player_team;
extern int active_control;
extern int advance_game();
extern int show_page();
extern int icon_bar_action();
extern int leave_research_pages();
extern int draw_department_split();
extern int unshared_line_percent();

void design_spending_page_action(void)
{
    int unread_8;
    int unread_9;
    int row;
    int percent_left_5;
    int this_line;
    int line;

    switch (active_control) {
    case 0:
        advance_game(0);
        return;
    case 1:
        if (page_choice_1 > 0) {
            page_choice_1--;
        }
        else {
            page_choice_1 = 2;
        }
        show_page(0);
        return;
    case 2:
        if (page_choice_1 >= 2) {
            page_choice_1 = 0;
        }
        else {
            page_choice_1++;
        }
        show_page(0);
        return;
    case 3:
        leave_research_pages();
        return;
    case 4:
        if (teams[player_team].line_share[page_choice_1].overall < 0x64) {
            teams[player_team].line_share[page_choice_1].overall++;
        }
        draw_department_split(1);
        return;
    case 5:
        if (teams[player_team].line_share[page_choice_1].overall > 0) {
            teams[player_team].line_share[page_choice_1].overall--;
        }
        draw_department_split(1);
        return;
    case 6:
    case 9:
    case 0xc:
    case 0xf:
    case 0x12:
    case 0x15:
    case 0x18:
    case 0x1b:
    case 0x1e:
        if (teams[player_team].line_share[page_choice_1].line[(active_control - 6) / 3] < 0x64 && unshared_line_percent(player_team, page_choice_1) > 0) {
            teams[player_team].line_share[page_choice_1].line[(active_control - 6) / 3]++;
        }
        return;
    case 7:
    case 0xa:
    case 0xd:
    case 0x10:
    case 0x13:
    case 0x16:
    case 0x19:
    case 0x1c:
    case 0x1f:
        if (teams[player_team].line_share[page_choice_1].line[(active_control - 7) / 3] > 0) {
            teams[player_team].line_share[page_choice_1].line[(active_control - 7) / 3]--;
        }
        return;
    case 8:
    case 0xb:
    case 0xe:
    case 0x11:
    case 0x14:
    case 0x17:
    case 0x1a:
    case 0x1d:
    case 0x20:
        line = mouse_x - (page_controls[active_control].left + 0xa);
        percent_left_5 = unshared_line_percent(player_team, page_choice_1);
        this_line = teams[player_team].line_share[page_choice_1].line[(active_control - 8) / 3];
        row = (active_control - 8) / 3;
        unread_9 = 0x82;
        unread_8 = row * 0x14 + 0x82;
        line = line > 0 ? line : 0;
        if (line - this_line > percent_left_5) {
            line = this_line + percent_left_5;
        }
        teams[player_team].line_share[page_choice_1].line[(active_control - 8) / 3] = line;
        return;
        break;
    default:
        icon_bar_action();
        return;
    }
}
