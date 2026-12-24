/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00460f80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "control.h"
#include "team.h"

extern int page_choice_1;
extern char unsaved_changes;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern int facility_build_costs[];
void show_panel(int flags);
void close_panel(int flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int show_build_facility_panel(void);
void book_payment(unsigned int team, int item, int amount);
char * money_text(int amount);
int sprintf();

void build_facility_panel_action(void)
{
    int zero_5;
    char this_text[200];

    zero_5 = 0;
    switch (panel_control) {
    case 0:
        close_panel(0);
        break;
    default:
        if (ui_mode == '\n') {
            page_choice_1 = panel_controls[panel_control].value;
        }
        else {
            page_choice_1 = page_controls[active_control].value;
        }
        show_panel(0);
        break;
    case 1:
        if (teams[player_team].cash <
            facility_build_costs[page_choice_1]) {
            show_message(main_window, load_text(0x2419), load_title(0x2264), 0);
        }
        else {
            sprintf(this_text, load_text(0x1cd5), load_title(page_choice_1 + 0x1cca),
                money_text(facility_build_costs[page_choice_1]), &title_buffer);
            if (show_message(main_window, this_text, load_text(0x1cd4), 4) == 6) {
                book_payment((int)player_team, 0x1b, facility_build_costs[page_choice_1]);
                if (teams[player_team].cash != 0) {
                    teams[player_team].facility_state[page_choice_1] = 1;
                    teams[player_team].facility_races_left[page_choice_1] = 0x10;
                    unsaved_changes = 1;
                }
                close_panel(4);
                if (teams[player_team].facility_state[page_choice_1] == 1) {
                    disable_control(page_choice_1 + 4);
                }
                show_page(4);
                show_build_facility_panel();
            }
        }
        break;
    }
}
