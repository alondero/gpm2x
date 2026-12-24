/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004653a0.

#include "control.h"
#include "team.h"

extern unsigned int staff_time_line;
extern char unsaved_changes;
extern int mouse_x;
extern short player_team;
extern int panel_control;
int close_panel(int flags);
int refresh_panel();
int draw_staff_time_panel(void);

void staff_time_panel_action(void)
{
    struct line_share *line_share;

    line_share = &teams[player_team].line_share[staff_time_line];
    switch(panel_control) {
    case 0:
        close_panel(0);
        break;
    case 1:
        line_share->overall = (panel_controls[1].right - mouse_x) - 10;
        break;
    case 2:
        (line_share->overall)--;
        break;
    case 3:
        (line_share->overall)++;
        break;
    }
    if (panel_control != 0) {
        line_share->overall = ((line_share->overall < 100 ? line_share->overall : 100) > 0) ?
            (line_share->overall < 100 ? line_share->overall : 100) : 0;
        unsaved_changes = 1;
        draw_staff_time_panel();
        refresh_panel();
    }
}
