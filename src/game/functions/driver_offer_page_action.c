/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004189d0.

#include "text.h"
#include "control.h"
#include "driver.h"

extern char draw_termination_panel[];
extern char termination_panel_action[];
extern short page_context;
extern char page_text[];
extern int contract_person_name;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern int asking_price;
extern char driver_offer_was_made;
extern int letter_staff_kind;
extern int letter_subject;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern int open_panel();
extern int add_panel_control();
extern int show_panel();
extern int driver_name();
extern int advance_game();
extern int load_team_drivers_page();
extern int contract_value();
extern int show_choose_seat_panel();
extern int move_driver_to_team();
extern int driver_reply();
extern int show_illegal_car_letter_page();
extern int draw_driver_letter();
extern int agree_contract();
extern int show_message();
extern int draw_control();
extern int next_page_text_field();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int atol();
extern int sprintf();

void driver_offer_page_action(void)
{
    int letter_number_6;
    int the_control_value;

    if (active_control >= 0) {
        the_control_value = page_controls[active_control].value;
    }
    switch (active_control) {
    case -1:
        next_page_text_field(1, 4);
        break;
    case 0:
        if (page_context == 0xa) {
        }
        else {
            advance_game(0);
        }
        break;
    case 2:
        if (atoi((int)(page_text + 0x64)) <= 0) {
            show_message(main_window, load_text(0x1ff3), load_title(0x2201), 0);
            sprintf((int)(page_text + 0x64), "%d", drivers[page_choice_1].contract_races);
            draw_control(2, 0);
        }
        break;
    case 5:
        show_choose_seat_panel();
        break;
    }
    if (active_control > 5) {
        switch (the_control_value) {
        case 1:
            letter_number_6 = driver_reply(player_team, page_choice_1, atol((int)(page_text + 0x32)), atoi((int)(page_text + 0x64)), atol((int)(page_text + 0x96)), atol((int)(page_text + 0xc8)), page_choice_3);
            if (letter_number_6 != 0) {
                draw_driver_letter(letter_number_6, atol((int)(page_text + 0x32)), atol((int)(page_text + 0x64)), atol((int)(page_text + 0x96)), atol((int)(page_text + 0xc8)));
                if (letter_number_6 == 0x47) {
                    letter_staff_kind = 8;
                    letter_subject = page_choice_1;
                    show_illegal_car_letter_page(letter_number_6);
                    move_driver_to_team(player_team, page_choice_1, page_choice_3);
                }
                else {
                    if (letter_number_6 == 0x48 && drivers[page_choice_1].team != player_team) {
                        letter_staff_kind = 8;
                        letter_subject = page_choice_1;
                        show_illegal_car_letter_page(letter_number_6);
                    }
                }
            }
            else {
                driver_offer_was_made = 0;
                agree_contract();
            }
            return;
        case 3:
            driver_offer_was_made = 1;
            agree_contract();
            return;
        case 2:
            if (page_choice_2 == 1 && drivers[page_choice_1].contract_races_left == 0 && drivers[page_choice_1].team == player_team) {
                show_illegal_car_letter_page(0x47);
            }
            else {
                load_team_drivers_page();
            }
            return;
        case 4:
            asking_price = contract_value(page_choice_1);
            contract_person_name = driver_name(page_choice_1);
            open_panel(load_text(0x198d), 0x140, 0x100, 0, (int)draw_termination_panel, (int)termination_panel_action);
            add_panel_control(0, load_text(0x12f4), 0, 0, 2, 0x79, 1, 0, 0x5000);
            add_panel_control(0, load_text(0x12f5), 0, 0, 2, 0x6e, 1, 0, 0x4100);
            show_panel(0);
            return;
        }
    }
}
