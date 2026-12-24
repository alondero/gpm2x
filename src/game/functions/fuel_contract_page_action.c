/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f17c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "supplier.h"
#include "control.h"
#include "team.h"

extern char fuel_supplier_teams;
extern short page_context;
extern int page_choice_2;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int icon_bar_action(void);
int next_event(void);
int leave_supplier_pages();
int count_fuel_teams(unsigned char fuel_supplier);
int show_supplier_offer_panel(unsigned int kind);
int sprintf();

void fuel_contract_page_action(void)
{
    char unread;
    char text_9[152];

    unread = 0;
    switch (active_control) {
    case 0:
        if (page_context == 10) {
        }
        else {
            advance_game(0);
        }
        break;
    case 1:
        if (teams[player_team].fuel_supplier == 5) {
            show_message(main_window, load_text(0x22f7), load_title(0x2221), 0);
            break;
        }
        if (page_context == 10) {
            next_event();
        }
        else {
            leave_supplier_pages();
        }
        break;
    default:
        if (chosen_value() < 100) {
            page_choice_2 = active_control - 2;
            fuel_supplier_teams = count_fuel_teams(page_choice_2);
            if (fuel_supplier_teams > 4) {
                sprintf(text_9, load_text(0x22f6), fuel_suppliers[page_choice_2].name);
                show_message(main_window, text_9, load_title(0x2221), 0);
            }
            else {
                show_page(0);
                show_supplier_offer_panel(2);
            }
        }
        else {
            icon_bar_action();
        }
        break;
    }
}
