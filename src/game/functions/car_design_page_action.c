/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00462cf0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern char unsaved_changes;
extern int mouse_x;
extern short player_team;
extern char ui_mode;
extern unsigned int panel_control;
extern int active_control;
int advance_game(char key);
int icon_bar_action(void);
int leave_car_pages(void);
int draw_designers_split(int redraw);

void car_design_page_action(void)
{
    struct line_share *this_line_share;
    int x_a;

    this_line_share = teams[player_team].line_share;
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        leave_car_pages();
        break;
    case 2:
        if (0 < this_line_share->overall) {
            (this_line_share->overall)--;
            unsaved_changes = 1;
        }
        draw_designers_split(1);
        break;
    case 3:
        if (this_line_share->overall < 100) {
            (this_line_share->overall)++;
            unsaved_changes = 1;
        }
        draw_designers_split(1);
        break;
    case 4:
        x_a = mouse_x - 0x14;
        this_line_share->overall = 100 - max(0, min(x_a, 100));
        unsaved_changes = 1;
        draw_designers_split(1);
        break;
    default:
        if (chosen_value() >= 100) {
            icon_bar_action();
        }
        break;
    }
}
