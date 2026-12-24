/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00416490.

#include "network_state.h"
#include "text.h"
#include "control.h"

extern int page_choice_1;
extern int page_choice_2;
extern unsigned char marked_hire_seat;
extern unsigned char chosen_seat;
extern int mouse_x;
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
extern int refresh_panel();
extern int draw_pick_driver_to_hire_panel();
extern int open_driver_offer();
extern int driver_can_be_approached();
extern int show_formula_one_drivers_panel();
extern int show_free_drivers_panel();
extern int driver_has_next_contract();
extern int find_driver();
extern int show_message();
extern int show_page();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void pick_driver_to_hire_panel_action(void)
{
    int other_seat;
    int driver_2;
    int driver_there;
    int team;
    int unread_8;

    unread_8 = chosen_seat;
    switch (panel_control) {
    case 0:
        close_panel(0);
        page_subject = player_team;
        if (network.mode != 0) {
            show_page(0);
        }
        return;
    case 1:
        driver_2 = find_driver(page_subject, marked_hire_seat) - 1;
        if (chosen_seat == 0xd) {
        }
        else {
            page_subject = chosen_seat;
            driver_2 = find_driver(page_subject, marked_hire_seat) - 1;
            driver_there = find_driver(player_team, page_choice_2) - 1;
            if (driver_there == -1 && driver_2 >= 0 && driver_can_be_approached(driver_2) == 0) {
                show_message(main_window, load_text(0x2204), load_title(0x2205), 0);
            }
            else {
                if (driver_2 >= 0 && driver_has_next_contract(driver_2) == 1) {
                    show_message(main_window, load_text(0x2204), load_title(0x2205), 0);
                }
                else {
                    if (driver_2 >= 0) {
                        close_panel(4);
                        page_choice_1 = driver_2;
                        open_driver_offer();
                    }
                }
            }
        }
        return;
    case 2:
        close_panel(4);
        show_formula_one_drivers_panel();
        return;
    case 3:
        close_panel(4);
        show_free_drivers_panel();
        return;
    default:
        if (ui_mode == 0xa) {
            team = panel_controls[panel_control].value;
        }
        else {
            team = page_controls[active_control].value;
        }
        if (mouse_x < 0x12c) {
            other_seat = 0;
        }
        else {
            if (mouse_x < 0x1b8) {
                other_seat = 1;
            }
            else {
                other_seat = 2;
            }
        }
        driver_there = find_driver(player_team, page_choice_2) - 1;
        driver_2 = find_driver(team, other_seat);
        if (driver_2 != 0 || team == 0xd) {
            if (driver_2 > 0 && driver_has_next_contract(driver_2 - 1) != 0) {
                show_message(main_window, load_text(0x2204), load_title(0x2205), 0);
            }
            else {
                chosen_seat = (char)team;
                marked_hire_seat = (char)other_seat;
                draw_pick_driver_to_hire_panel();
                refresh_panel();
            }
        }
        return;
    }
}
