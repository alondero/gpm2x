/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f38d0.

#include "text.h"
#include "supplier.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char panel_text[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int close_panel();
extern int change_cash();
extern int show_message();
extern int show_page();
extern int money_text();
extern int send_mail();
extern int tyre_contract_length_ok();
extern int tyre_price();
extern int change_price();
extern int send_staff_change();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int atol();
extern int sprintf();
extern int strcat();
extern int strchr();

void agree_tyre_contract(void)
{
    int this_amount;
    int remaining_cost;
    int entered_l;
    int the_accepted;
    char this_text[300];
    int the_price;

    remaining_cost = 0;
    entered_l = atoi((int)(panel_text + 0xc8));
    the_accepted = tyre_contract_length_ok(player_team, page_choice_2, entered_l);
    if (the_accepted != 0) {
        if (teams[player_team].tyre_supplier != 5) {
            remaining_cost = teams[page_choice_1].tyre_races_left * teams[page_choice_1].tyre_cost;
        }
        the_price = tyre_price(page_choice_2, entered_l);
        this_amount = atol((int)(panel_text + 0xfa));
        sprintf((int)this_text, load_text(0x270d), entered_l, money_text(this_amount));
        if (teams[player_team].tyre_supplier != 5 && remaining_cost != 0 && teams[player_team].tyre_races_left > 0) {
            strcat((int)this_text, "\n");
            sprintf(strchr((int)this_text, 0), load_text(0x2711), money_text(remaining_cost), (int)(tyre_suppliers[teams[page_choice_1].tyre_supplier].name));
        }
        the_price = change_price(the_price, teams[player_team].tyre_haggle, 0x64);
        if ((unsigned int)this_amount >= the_price) {
            if (show_message(main_window, (int)this_text, load_title(0x2221), 1) == 1) {
                if (remaining_cost != 0) {
                    change_cash(player_team, -remaining_cost);
                }
                teams[player_team].tyre_races = (char)entered_l;
                teams[player_team].tyre_races_left = teams[player_team].tyre_races;
                teams[player_team].tyre_supplier = *(char *)&page_choice_2;
                teams[player_team].tyre_cost = this_amount;
                send_mail(player_team, 0, 0xe, 2, teams[player_team].tyre_supplier, -1);
                send_staff_change(player_team, 1, page_choice_2, entered_l);
                close_panel(0);
                show_page(0);
            }
        }
        else {
            show_message(main_window, load_text(0x3aa8), load_title(0x2221), 0);
        }
    }
}
