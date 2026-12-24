/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00422a10.

#include "text.h"
#include "window.h"
#include "staff.h"

extern short page_context;
extern char page_text[];
extern int page_choice_1;
extern int letter_staff_kind;
extern int letter_subject;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int active_control;
extern int advance_game();
extern int show_staff_page();
extern int staff_reply();
extern int draw_staff_letter();
extern int show_illegal_car_letter_page();
extern int agree_contract();
extern int show_message();
extern int draw_control();
extern int next_page_text_field();
extern int show_vacancy_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atol();
extern int sprintf();
extern int strcpy();

void staff_offer_page_action(void)
{
    int the_letter_number;

    switch (active_control) {
    case -1:
        if (staff_kind == 7) {
            next_page_text_field(2, 4);
        }
        else {
            next_page_text_field(2, 5);
        }
        return;
    case 0:
        if (page_context == 0xa) {
        }
        else {
            advance_game(0);
        }
        return;
    case 1:
        if (page_context == 0xa) {
            show_vacancy_panel();
        }
        else {
            show_staff_page();
        }
        return;
    case 2:
        the_letter_number = 0;
        switch (staff_kind) {
        case 4:
            if (designers[page_choice_1].assistant_salary[4] > atol((int)(page_text + 0x64))) {
                the_letter_number = 1;
            }
            break;
        case 5:
            if (engineers[page_choice_1].assistant_salary[4] > atol((int)(page_text + 0x64))) {
                the_letter_number = 1;
            }
            break;
        case 6:
            if (mechanics[page_choice_1].assistant_salary[4] > atol((int)(page_text + 0x64))) {
                the_letter_number = 1;
            }
            break;
        case 7:
            if (commercial_managers[page_choice_1].assistant_salary[4] > atol((int)(page_text + 0x64))) {
                the_letter_number = 1;
            }
            break;
        }
        if (the_letter_number != 0) {
            switch (staff_kind) {
            case 4:
                sprintf((int)(page_text + 0x64), "%ld", designers[page_choice_1].assistant_salary[4]);
                break;
            case 5:
                sprintf((int)(page_text + 0x64), "%ld", engineers[page_choice_1].assistant_salary[4]);
                break;
            case 6:
                sprintf((int)(page_text + 0x64), "%ld", mechanics[page_choice_1].assistant_salary[4]);
                break;
            case 7:
                sprintf((int)(page_text + 0x64), "%ld", commercial_managers[page_choice_1].assistant_salary[4]);
                break;
            }
            strcpy((int)(windows[0].text[2]), (int)(page_text + 0x64));
            draw_control(2, 0);
            if (staff_kind == 7) {
                show_message(main_window, load_text(0x1fee), load_title(0x12c), 0);
            }
            else {
                show_message(main_window, load_text(0x1fed), load_title(0x12c), 0);
            }
        }
        return;
    case 3:
        if (atol((int)(page_text + 0x96)) <= 0) {
            switch (staff_kind) {
            case 4:
                sprintf((int)(page_text + 0x96), "%ld", designers[page_choice_1].contract_length);
                break;
            case 5:
                sprintf((int)(page_text + 0x96), "%ld", engineers[page_choice_1].contract_length);
                break;
            case 6:
                sprintf((int)(page_text + 0x96), "%ld", mechanics[page_choice_1].contract_length);
                break;
            case 7:
                sprintf((int)(page_text + 0x96), "%ld", commercial_managers[page_choice_1].contract_length);
                break;
            }
            draw_control(3, 0);
            strcpy((int)(windows[0].text[3]), (int)(page_text + 0x96));
            show_message(main_window, load_text(0x1ff3), load_title(0x2201), 0);
        }
        return;
    case 6:
        the_letter_number = staff_reply(player_team, staff_kind, page_choice_1, atol((int)(page_text + 0x64)), atol((int)(page_text + 0x96)), atol((int)(page_text + 0xc8)), atol((int)(page_text + 0xfa)));
        if (the_letter_number != 0) {
            draw_staff_letter(the_letter_number, atol((int)(page_text + 0x64)), atol((int)(page_text + 0x96)), atol((int)(page_text + 0xc8)), atol((int)(page_text + 0xfa)));
            if (the_letter_number == 0x48) {
                letter_staff_kind = staff_kind;
                switch (staff_kind) {
                case 4:
                    letter_subject = designers[page_choice_1].team;
                    break;
                case 5:
                    letter_subject = engineers[page_choice_1].team;
                    break;
                case 6:
                    letter_subject = mechanics[page_choice_1].team;
                    break;
                case 7:
                    letter_subject = commercial_managers[page_choice_1].team;
                    break;
                }
                show_illegal_car_letter_page(the_letter_number);
            }
        }
        else {
            agree_contract();
        }
        return;
    }
}
