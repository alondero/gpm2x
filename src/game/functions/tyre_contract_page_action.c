/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f0ae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int icon_bar_action(void);
int next_event(void);
int leave_supplier_pages(void);
int show_supplier_offer_panel(unsigned int kind);

void tyre_contract_page_action(void)
{

    switch (active_control) {
    case 0:
        if ((int)(short)page_context == 10) {
        }
        else {
            advance_game(0);
        }
        break;
    case 1:
        if ((unsigned int)teams[player_team].tyre_supplier == 5) {
            show_message(main_window, load_text(0x22ea), load_title(0x2221), 0);
            goto screen_done;
        }
        if ((int)(short)page_context == 10) {
            next_event();
        }
        else {
            leave_supplier_pages();
        }
        break;
    default:
        if (((int)(char)ui_mode == 10 ? panel_controls[panel_control].value : page_controls[active_control].value) < 100) {
            page_choice_2 = active_control - 2;
            if ((int)(char)ui_mode == 10) {
                page_choice_2 = panel_controls[panel_control].value;
            }
            else {
                page_choice_2 = page_controls[active_control].value;
            }
            show_page(0);
            show_supplier_offer_panel(1);
        }
        else {
            icon_bar_action();
        }
        break;
    }
screen_done:
    ;
}
