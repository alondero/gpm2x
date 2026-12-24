/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00414cd0.

#include "network_state.h"
#include "text.h"
#include "control.h"
#include "driver.h"
#include "team.h"
#include "message_type.h"

extern int page_choice_1;
extern int page_choice_2;
extern char unsaved_changes;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int driver_name();
extern int draw_team_bar();
extern int draw_signed_driver();
extern int show_driver_options_panel();
extern int show_driver_new_role_panel();
extern int show_pick_driver_to_hire_panel();
extern int open_driver_offer();
extern int contract_value();
extern int contract_is_signed();
extern int signed_person();
extern int driver_has_next_contract();
extern int contract_can_be_offered();
extern int contract_races_to_come();
extern int next_contract_salary();
extern int send_driver_teams();
extern int find_driver();
extern int show_message();
extern int show_page();
extern int book_payment();
extern int money_text();
extern int send_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int sprintf();

void driver_options_panel_action(void)
{
    struct {
        char team;
        char seat;
        char contract[54];
    } contract_packet;
    int this_amount;
    int control_2;
    int driver_2;
    int the_races;
    char text_9[152];

    control_2 = panel_control;
    switch (control_2) {
    case 0:
        close_panel(0);
        return;
    case 1:
        page_subject = player_team;
        driver_2 = find_driver(player_team, page_choice_2) - 1;
        if (driver_2 == -1) {
            show_message(main_window, load_text(0x2200), load_title(0x2201), 0);
        }
        else {
            if (driver_2 >= 0 && contract_can_be_offered(player_team, page_choice_2) == 0) {
                if (teams[player_team].contracts[page_choice_2 + 4].person == driver_2) {
                    sprintf((int)text_9, load_text(0x3b71), driver_name(driver_2));
                }
                else {
                    sprintf((int)text_9, load_text(0x2206), driver_name(driver_2));
                }
                show_message(main_window, (int)text_9, load_text(0x2201), 0);
            }
            else {
                if (contract_is_signed(player_team, page_choice_2) != 0) {
                    the_races = contract_races_to_come(player_team, page_choice_2);
                    driver_2 = signed_person(player_team, page_choice_2);
                    sprintf((int)text_9, load_text(0x3af4), driver_name(driver_2), the_races);
                    if (show_message(main_window, (int)text_9, load_text(0x2201), 4) == 7) {
                        return;
                    }
                }
                if (driver_has_next_contract(driver_2) != 0) {
                    sprintf((int)text_9, load_text(0x2204), driver_name(driver_2));
                    show_message(main_window, (int)text_9, load_title(0x2205), 0);
                }
                else {
                    page_choice_1 = driver_2;
                    close_panel(4);
                    open_driver_offer();
                }
            }
        }
        return;
    case 2:
        driver_2 = find_driver(player_team, page_choice_2) - 1;
        if (driver_2 >= 0 && contract_can_be_offered(player_team, page_choice_2) == 0) {
            if (teams[player_team].contracts[page_choice_2 + 4].person == driver_2) {
                sprintf((int)text_9, load_text(0x3b71), driver_name(driver_2));
            }
            else {
                sprintf((int)text_9, load_text(0x2206), driver_name(driver_2));
            }
            show_message(main_window, (int)text_9, load_text(0x2201), 0);
            return;
        }
        else {
            if (contract_is_signed(player_team, page_choice_2) != 0) {
                the_races = contract_races_to_come(player_team, page_choice_2);
                driver_2 = signed_person(player_team, page_choice_2);
                if (the_races != 0) {
                    sprintf((int)text_9, load_text(0x3af4), driver_name(driver_2), the_races);
                    if (show_message(main_window, (int)text_9, load_text(0x2201), 4) == 7) {
                        return;
                    }
                }
            }
        }
        close_panel(4);
        show_pick_driver_to_hire_panel();
        return;
    case 3:
        if (page_choice_2 == 2 && find_driver(player_team, 2) == 0) {
            show_message(main_window, load_text(0x23b0), load_title(0x2201), 0);
        }
        else {
            close_panel(4);
            show_driver_new_role_panel();
        }
        return;
    case 4:
    case 5:
        if (chosen_value() == 1) {
            this_amount = next_contract_salary(player_team, page_choice_2);
            sprintf((int)text_9, load_text(0x1fdf), money_text(this_amount));
            if (show_message(main_window, (int)text_9, load_text(0x2201), 1) == 1) {
                unsaved_changes = 1;
                book_payment(player_team, 0xe, this_amount);
                teams[player_team].dismissals++;
                teams[player_team].contracts[page_choice_2 + 4].is_signed = 0;
                if (network.mode != 0) {
                    memcpy((int)contract_packet.contract, (int)(&teams[player_team].contracts[page_choice_2 + 4]), 0x34);
                    contract_packet.team = *(char *)&player_team;
                    contract_packet.seat = page_choice_2 + 4;
                    send_packet(MSG_CONTRACT, 0, TO_OTHERS, 0, (int)&contract_packet.team, 0x36);
                }
                close_panel(4);
                draw_team_bar(1);
                draw_signed_driver(player_team, page_choice_2, 1);
                show_driver_options_panel();
            }
        }
        else {
            if (chosen_value() == 2) {
                driver_2 = find_driver(player_team, 2) - 1;
                this_amount = contract_value(driver_2);
                sprintf((int)text_9, load_text(0x1fde), driver_name(driver_2), money_text(this_amount));
                if (show_message(main_window, (int)text_9, load_text(0x2201), 1) == 1) {
                    unsaved_changes = 1;
                    book_payment(player_team, 0xe, this_amount);
                    teams[player_team].dismissals++;
                    drivers[driver_2].team = 0xe;
                    drivers[driver_2].absence_cause = 0;
                    drivers[driver_2].absence_races = 0;
                    send_driver_teams();
                    close_panel(4);
                    show_page(0);
                    show_message(main_window, load_text(0x2768), load_title(0x12e), 0);
                }
            }
        }
        return;
    }
}
