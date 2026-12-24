/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004efa60.

#include "text.h"
#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern int advance_game();
extern int show_message();
extern int show_page();
extern int icon_bar_action();
extern int toggle_control();
extern int choose_one_control();
extern int set_controls_on();
extern int control_is_on();
extern int next_event();
extern int send_mail();
extern int leave_supplier_pages();
extern int can_afford_spares();
extern int show_supplier_offer_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void spares_contract_page_action(void)
{
    int supplier_2;

    switch (active_control) {
    case 0:
        if (page_context != 0xa) {
            advance_game(0);
        }
        return;
    case 1:
        if (teams[player_team].parts_supplier == 5) {
            show_message(main_window, load_text(0x22e3), load_title(0x2221), 0);
        }
        else {
            if (page_context == 0xa) {
                next_event();
            }
            else {
                leave_supplier_pages();
            }
        }
        return;
    default:
        if (chosen_value() > 0x64) {
            icon_bar_action();
        }
        else {
            page_choice_2 = active_control - 2;
            show_supplier_offer_panel(3);
        }
        return;
        if (active_control >= 7 && active_control <= 0xb) {
            supplier_2 = active_control - 7;
            if (control_is_on(active_control, 0) != 0) {
                toggle_control(active_control, 0);
                teams[page_choice_1].parts_renewal = 0xa;
            }
            else {
                if (can_afford_spares(page_choice_1, supplier_2) != 0) {
                    choose_one_control(7, 0xb, active_control, 0);
                    teams[page_choice_1].parts_supplier = (char)supplier_2;
                    teams[page_choice_1].parts_renewal = teams[page_choice_1].parts_supplier;
                }
                else {
                    return;
                }
            }
            show_page(0);
            return;
        }
        if (chosen_value() < 0x64) {
            supplier_2 = active_control - 2;
            if (can_afford_spares(page_choice_1, supplier_2) != 0) {
                teams[page_choice_1].parts_supplier = (char)supplier_2;
                set_controls_on(7, 0xb, 0, 0);
                if (teams[page_choice_1].parts_renewal < 6) {
                    teams[page_choice_1].parts_renewal = teams[page_choice_1].parts_supplier;
                    toggle_control(teams[page_choice_1].parts_supplier + 7, 0);
                }
                send_mail(page_choice_1, 0, 0xe, 5, teams[page_choice_1].parts_supplier, -1);
                show_page(0);
            }
        }
        else {
            icon_bar_action();
        }
        return;
    }
}
