/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d7b20.

#include "control.h"
#include "mail.h"

extern short page_context;
extern int page_choice_1;
extern int active_control;
extern char unsaved_changes;
extern short player_team;
extern int page_choice_2;
extern int page_choice_3;
extern int panel_control;
extern char ui_mode;
extern int advance_game();
extern int show_area();
extern int dim_control();
extern int undim_control();
extern int icon_bar_action();
extern int show_sponsor_deal_page();
extern int show_mail_list_page();
extern int delete_mail();
extern int draw_mail_message();
extern int next_mail_of_kind();
extern int remove_deleted_mail();
extern int abs();

void mail_message_page_action(void)
{
    int this_team;
    int other_message;

    this_team = player_team;
    if (active_control == 0 && page_context != 0xa) {
        advance_game(0);
    }
    else {
        switch (chosen_value()) {
        case 2:
            if (abs(mail[player_team][page_choice_3].kind) == 0) {
                delete_mail(player_team, page_choice_3);
            }
            remove_deleted_mail(player_team);
            show_mail_list_page();
            return;
        case 1:
            mail[player_team][page_choice_3].kind = -(mail[player_team][page_choice_3].kind);
            unsaved_changes = 1;
        case 3:
            other_message = next_mail_of_kind(player_team, page_choice_1, page_choice_3, 1);
            if (other_message == -1) {
                if (active_control == 1) {
                    remove_deleted_mail(player_team);
                    show_mail_list_page();
                }
            }
            else {
                page_choice_2 += 0x100;
                page_choice_3 = other_message;
                draw_mail_message(player_team, page_choice_3);
                show_area(0x64, 0x32, 0x1c2, 0x12c);
                other_message = next_mail_of_kind(player_team, page_choice_1, page_choice_3, 1);
                if (other_message == -1) {
                    dim_control(3, 1);
                }
                undim_control(4, 1);
            }
            return;
        case 4:
            other_message = next_mail_of_kind(player_team, page_choice_1, page_choice_3, -1);
            if (other_message == -1) {
            }
            else {
                page_choice_2 -= 0x100;
                page_choice_3 = other_message;
                draw_mail_message(player_team, page_choice_3);
                show_area(0x64, 0x32, 0x1c2, 0x12c);
                other_message = next_mail_of_kind(player_team, page_choice_1, page_choice_3, -1);
                if (other_message == -1) {
                    dim_control(4, 1);
                }
                undim_control(3, 1);
            }
            return;
        case 5:
            show_sponsor_deal_page(mail[this_team][page_choice_3].values[1], mail[this_team][page_choice_3].values[2], mail[this_team][page_choice_3].values[3], mail[this_team][page_choice_3].values[4]);
            return;
        default:
            icon_bar_action();
            return;
        }
    }
}
