/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f4190.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define atol atol_hidden
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef atoi
#undef atol
#undef sprintf
#undef strcat
#undef strchr
#include "text.h"
#include "supplier.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern unsigned char text_buffer[];
extern short player_team;
extern char panel_text;
extern unsigned char title_buffer[];
extern int main_window;
extern int app_instance;
int close_panel(int flags);
unsigned int change_cash(int team, int amount);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
char *money_text(int amount);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
unsigned int spares_contract_length_ok(unsigned int team, unsigned int unused_supplier, int races);
unsigned int change_price(unsigned int price, int percent, unsigned int step);
unsigned int spares_price(int supplier, int races);
int send_staff_change(int team, int department, int value_1, int value_2);
int atoi();
int atol();
int sprintf();
int strcat();
int strchr();

void agree_spares_contract(void)
{
    int the_entered;
    char this_text[300];
    unsigned int the_price;
    int this_amount;
    unsigned int amount_a;

    this_amount = 0;
    the_entered = atoi(&panel_text + 0xc8);
    if (spares_contract_length_ok((int)player_team, page_choice_2, the_entered) != 0) {
        if (teams[page_choice_1].parts_supplier != 5) {
            this_amount = (unsigned int)teams[page_choice_1].parts_races_left *
                teams[page_choice_1].parts_cost;
        }
        the_price = spares_price(page_choice_2, the_entered);
        amount_a = atol(&panel_text + 0xfa);
        sprintf(this_text, load_text(0x270d), the_entered, money_text(amount_a));
        if (((teams[player_team].parts_supplier != 5) && (this_amount != 0)) &&
            (0 < teams[player_team].parts_races_left)) {
            strcat(this_text, "\n");
            sprintf((char *)strchr(this_text, 0), load_text(0x2711), money_text(this_amount),
                (int)(parts_suppliers[(unsigned int)teams[page_choice_1].parts_supplier].name));
        }
        the_price = change_price(the_price, (int)teams[player_team].parts_haggle, 100);
        if (0 + amount_a >= the_price) {
            if (show_message(main_window, this_text, load_title(0x2221), 1) == 1) {
                if (this_amount != 0) {
                    change_cash((int)player_team, -this_amount);
                }
                teams[player_team].parts_races = (char)the_entered;
                teams[player_team].parts_races_left = teams[player_team].parts_races;
                teams[player_team].parts_supplier = (char)page_choice_2;
                teams[player_team].parts_cost = amount_a;
                send_mail((int)player_team, 0, 0xe, 5, teams[player_team].parts_supplier, 0xffffffff);
                send_staff_change((int)player_team, 3, page_choice_2, the_entered);
                close_panel(0);
                show_page(0);
            }
        }
        else {
            show_message(main_window, load_text(0x3aa8), load_title(0x2221), 0);
        }
    }
}
