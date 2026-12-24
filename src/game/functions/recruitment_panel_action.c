/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041f5c0.

#include "network_state.h"
#include "text.h"
#include "control.h"
#include "question.h"
#include "message_type.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern char finish_network_transfer[];
extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern char panel_text[];
extern char title_buffer[];
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern short current_year;
extern int show_panel();
extern int close_panel();
extern int team_with_next_staff();
extern int draw_recruitment_row();
extern int invent_replacement();
extern int show_staff_offer_page();
extern int show_message();
extern int show_vacancy_panel();
extern int start_network_transfer();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void recruitment_panel_action(void)
{
    int person;
    struct network_question header;
    int row_2;
    char text[200];

    switch (panel_control) {
    case 0:
        close_panel(0);
        if (page_context == 0xa) {
            show_vacancy_panel();
        }
        return;
    case 1:
        panel_controls[1].key = 0x70;
        if (page_choice_1 == 0) {
            strcpy((int)(panel_text + 0x32), load_text(0x23fa));
            panel_controls[1].underline_width = 7;
            panel_controls[1].underline_x = 0;
        }
        else {
            strcpy((int)(panel_text + 0x32), load_text(0x12f3));
            panel_controls[1].key = 0x6e;
            panel_controls[1].underline_width = 7;
            panel_controls[1].underline_x = 0;
        }
        page_choice_1 = 0x10 - page_choice_1;
        if (page_choice_1 != 0) {
            page_choice_2 = -1;
        }
        else {
            page_choice_2 = 0;
        }
        show_panel(0);
        return;
    case 2:
        if (page_choice_2 == -1 && page_choice_1 == 0) {
            invent_replacement();
            person = 0x20;
        }
        else {
            person = page_choice_2 + page_choice_1;
        }
        if (team_with_next_staff(staff_kind, person) != 0xe) {
            person = current_year;
            if (page_context != 0xa) {
                person++;
            }
            sprintf((int)text, load_text(0x2009), person);
            show_message(main_window, (int)text, load_title(0x850), 0);
            return;
        }
        if (network.mode != 0 && person < 0x20) {
            header.kind = QUESTION_IS_NEGOTIATING;
            header.value = staff_kind;
            header.person = person;
            start_network_transfer(TO_OTHERS, 0, (int)&header, (int)finish_network_transfer);
            return;
        }
        if (person <= 0x20) {
            page_choice_1 = person;
            close_panel(4);
            show_staff_offer_page();
        }
        return;
    default:
        row_2 = page_choice_2 - page_choice_1;
        row_2 = page_choice_2;
        page_choice_2 = panel_control - 4 + page_choice_1;
        page_choice_2 = panel_control - 4;
        if (page_choice_2 != row_2) {
            draw_recruitment_row(row_2, 1);
            draw_recruitment_row(page_choice_2, 1);
        }
        return;
    }
}
