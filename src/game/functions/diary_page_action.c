/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ded40.

#include "track.h"
#include "control.h"

extern int page_choice_1;
extern unsigned int page_choice_2;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int advance_game(char key);
int icon_bar_action(void);
int go_to_race(void);
int leave_office_pages();

void diary_page_action(void)
{

    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        leave_office_pages();
        break;
    default:
        if (chosen_value() >= 100) {
            icon_bar_action();
        }
        else {
            if (ui_mode == '\n') {
                page_choice_2 = panel_controls[panel_control].value;
            }
            else {
                page_choice_2 = page_controls[active_control].value;
            }
            page_choice_1 = 2;
            current_track = tracks[page_choice_2];
            go_to_race();
        }
        break;
    }
}
