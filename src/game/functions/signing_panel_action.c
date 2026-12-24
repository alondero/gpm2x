/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00429170.

#include "text.h"
#include "driver.h"
#include "team.h"

extern int page_choice_1;
extern int asking_price;
extern int letter_staff_kind;
extern int offered_driver;
extern int replaced_driver;
extern int letter_subject;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int close_panel();
extern int driver_name();
extern int load_team_drivers_page();
extern int show_illegal_car_letter_page();
extern int driver_can_be_approached();
extern int sign_next_contract();
extern int sign_contract();
extern int next_contract_salary();
extern int show_message();
extern int book_payment();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void signing_panel_action(void)
{
    int team_3;
    int this_amount;
    char this_text[352];
    int seat_index;

    if (panel_control == 0) {
        if (driver_can_be_approached(offered_driver) == 0) {
            sign_next_contract();
            sprintf((int)this_text, load_text(0x220f), driver_name(offered_driver));
            show_message(main_window, (int)this_text, load_title(0x1b6c), 0);
            close_panel(4);
            load_team_drivers_page();
            return;
        }
        if (teams[player_team].cash > asking_price) {
            close_panel(4);
            switch (staff_kind) {
            case 4:
                book_payment(player_team, 0xb, asking_price);
                break;
            case 5:
                book_payment(player_team, 0xc, asking_price);
                break;
            case 6:
                book_payment(player_team, 0xd, asking_price);
                break;
            case 7:
                book_payment(player_team, 0xa, asking_price);
                break;
            case 8:
                if (page_subject != 0xe && drivers[page_choice_1].contract_races_left >= 8) {
                    letter_staff_kind = 8;
                    letter_subject = page_choice_1;
                    show_illegal_car_letter_page(0x48);
                    return;
                }
                book_payment(player_team, 0xe, asking_price);
                break;
            }
            teams[player_team].dismissals++;
            sign_contract();
        }
        else {
            close_panel(0);
            show_message(main_window, load_text(0x2419), load_title(0x2264), 0);
        }
    }
    else {
        if (panel_control == 1) {
            if (page_subject != 0xe) {
                if (driver_can_be_approached(offered_driver) == 0) {
                    close_panel(0);
                    return;
                }
                if (drivers[replaced_driver].contract_races_left == drivers[offered_driver].contract_races_left) {
                    team_3 = drivers[replaced_driver].team;
                    seat_index = drivers[replaced_driver].seat;
                    this_amount = next_contract_salary(team_3, seat_index);
                    if (teams[team_3].cash > this_amount) {
                        book_payment(team_3, 0xe, this_amount);
                        sign_next_contract();
                        sprintf((int)this_text, load_text(0x220f), driver_name(offered_driver));
                        show_message(main_window, (int)this_text, load_title(0x1b6c), 0);
                    }
                    else {
                        show_message(main_window, load_text(0x2419), load_title(0x2264), 0);
                    }
                }
                else {
                    close_panel(4);
                    if (drivers[replaced_driver].contract_races_left > drivers[offered_driver].contract_races_left) {
                        show_illegal_car_letter_page(0x4a);
                    }
                    else {
                        show_illegal_car_letter_page(0x49);
                    }
                    return;
                }
            }
            close_panel(0);
        }
        else {
            close_panel(0);
        }
    }
    if (panel_control != 2) {
        load_team_drivers_page();
    }
}
