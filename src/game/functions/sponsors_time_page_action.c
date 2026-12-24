/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047f4a0.

#include "team.h"
#include "control.h"

extern int mouse_x;
extern char unsaved_changes;
extern int active_control;
extern int sponsor_order[];
extern int sponsors_time_opened;
extern short player_team;
extern int panel_control;
extern char ui_mode;
extern int page_choice_1;
extern int advance_game();
extern int show_main_page();
extern int icon_bar_action();
extern int open_sponsor_zones_page();
extern int show_merchandise_page();
extern int show_sponsors_time_page();
extern int draw_merchandising_time();
extern int draw_sponsors_free_time();
extern int sponsors_free_time();
extern int draw_sponsor_time();
extern int show_sponsor_contracts_page();
extern int show_advice_panel();

void sponsors_time_page_action(void)
{
    int row_2;
    int new_time;
    char unread_8;
    int clicked_sponsor;
    unsigned char *time_spent;
    unsigned char most_time;
    int slider;

    sponsors_time_opened = 1;
    switch (active_control) {
    case 0:
        advance_game(0);
        return;
    case 1:
        show_advice_panel(0x25);
        return;
    case 2:
        show_sponsor_contracts_page();
        return;
    case 3:
        open_sponsor_zones_page();
        return;
    case 4:
        show_merchandise_page();
        return;
    case 5:
        show_main_page();
        return;
    case 7:
        page_choice_1 -= 0xa;
        show_sponsors_time_page();
        return;
    case 6:
        page_choice_1 += 0xa;
        show_sponsors_time_page();
        return;
    case 8:
    case 9:
        unsaved_changes = 1;
        time_spent = &teams[player_team].merchandising_time;
        if (active_control == 8) {
            if (*time_spent < 0x64) {
                (*time_spent)++;
            }
        }
        else {
            if (*time_spent > 0) {
                (*time_spent)--;
            }
        }
        draw_merchandising_time(1);
        return;
    default:
        if (chosen_value() >= 0x64) {
            icon_bar_action();
        }
        else {
            unsaved_changes = 1;
            slider = (mouse_x - page_controls[active_control].left) - 0x19;
            row_2 = (active_control - 0xa) / 3;
            clicked_sponsor = sponsor_order[(page_choice_1 + row_2)];
            time_spent = teams[player_team].sponsor_time[clicked_sponsor];
            unread_8 = *time_spent;
            switch (active_control % 3) {
            case 1:
                if (*time_spent < 0x64) {
                    new_time = *time_spent + 1;
                }
                else {
                    new_time = 0x64;
                }
                break;
            case 2:
                if (*time_spent > 0) {
                    new_time = *time_spent - 1;
                }
                else {
                    new_time = 0;
                }
                break;
            case 0:
                new_time = slider;
                break;
            }
            most_time = sponsors_free_time(player_team) + *time_spent;
            new_time = (most_time < new_time ? most_time : new_time) > 0 ? (most_time < new_time ? most_time : new_time) : 0;
            if (most_time - new_time > 0) {
                *time_spent = (char)new_time;
            }
            else {
                *time_spent = (char)most_time;
            }
            draw_sponsor_time(row_2, 1);
            draw_sponsors_free_time(1);
        }
        return;
    }
}
