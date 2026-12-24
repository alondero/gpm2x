/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f28d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strchr
#include "text.h"
#include "supplier.h"
#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
unsigned int change_cash(int team, int amount);
int advance_game(char key);
int show_main_page(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int icon_bar_action(void);
char *money_text(int amount);
int next_event(void);
int show_supplier_offer_panel(unsigned int kind);
void send_staff_change(int team, int department, int value_1, int value_2);
int sprintf();
int strcat();
int strchr();

void security_contract_page_action(void)
{
    int value_4;
    char this_text[100];
    int the_cost;

    switch (active_control) {
    case 0:
        if (page_context != 10) {
            advance_game(0);
        }
        break;
    case 1:
        if (page_context == 10) {
            next_event();
        }
        else {
            show_main_page();
        }
        break;
    default:
        if (ui_mode == '\n') {
            value_4 = panel_controls[panel_control].value;
        }
        else {
            value_4 = page_controls[active_control].value;
        }
        if (value_4 < 100) {
            if (ui_mode == '\n') {
                page_choice_2 = panel_controls[panel_control].value;
            }
            else {
                page_choice_2 = page_controls[active_control].value;
            }
            if (page_choice_2 == 5) {
                if (teams[player_team].security_adviser != 5) {
                    the_cost = (unsigned int)teams[player_team].security_races_left *
                        teams[player_team].security_cost;
                    if (the_cost != 0) {
                        if (0 < teams[player_team].security_races_left) {
                            sprintf(this_text, load_text(0x22f0), money_text(the_cost),
                                security_firms[(unsigned int)teams[page_choice_1].security_adviser].name);
                            strcat(this_text, " ");
                            sprintf(strchr(this_text, 0), load_text(0x22ef),
                                security_firms[(unsigned int)teams[page_choice_1].security_adviser].name);
                            if (show_message(main_window, this_text, load_text(0x2221), 1) == 2) {
                                return;
                            }
                            else {
                                change_cash((int)player_team, -the_cost);
                                send_staff_change((int)player_team, 4, 5, 0);
                            }
                        }
                    }
                }
                teams[player_team].security_adviser = 5;
                show_page(0);
            }
            else {
                show_supplier_offer_panel(4);
            }
        }
        else {
            icon_bar_action();
        }
        break;
    }
}
