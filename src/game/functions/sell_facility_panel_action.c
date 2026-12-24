/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004615a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "control.h"
#include "team.h"

extern int page_choice_1;
extern char unsaved_changes;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern unsigned int facility_sale_values[];
int show_panel(int flags);
int close_panel(int flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int enable_control(int control, int redraw);
int show_sell_facility_panel(void);
int set_controls_on(int first, int last, unsigned int on, int style);
int book_payment(unsigned int team, int item, int amount);
char *money_text(int amount);
int sprintf();

void sell_facility_panel_action(void)
{
    int unread_k;
    char this_text[200];

    unread_k = 0;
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
        sprintf(this_text, load_text(0x1cdb), load_title(page_choice_1 + 0x1cca), money_text(facility_sale_values[page_choice_1]));
        if (show_message(main_window, this_text, load_text(0x1cd4), 4) == 6) {
            unsaved_changes = 1;
            book_payment((int)player_team, 0x1c, facility_sale_values[page_choice_1]);
            teams[player_team].facility_state[page_choice_1] = 0;
            close_panel(4);
            set_controls_on(page_choice_1 + 4, page_choice_1 + 4, 0, 0);
            enable_control(page_choice_1 + 4, 0);
            show_page(4);
            show_sell_facility_panel();
        }
        break;
    }
}
