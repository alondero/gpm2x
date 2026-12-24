/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004585a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "control.h"
#include "chassis.h"

extern short page_context;
extern char tunnel_opened_from_setup;
extern char page_text;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char key);
int load_large_buttons();
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page_busy(int flags);
int release_control(void);
int icon_bar_action(void);
int leave_car_pages();
int load_external_part_pictures(void);
unsigned int choose_next_seat(int seat);
int show_part_shelf_panel(void);
int show_wind_tunnel_page(void);
int show_other_car_designs_panel(void);
int show_copy_plans_panel(void);
int open_acquire_part_panel(char kind);
int show_staff_time_panel(int line);
int offer_new_chassis(int team, int seat);
int show_car_report_page(int value);
int return_to_car_report();
int show_new_parts_panel(void);
int show_research_menu_page(void);
int start_session(int session);
int mechanics_have_work(int team, int work);
int open_pit_stops_page(int team, int seat, int context);
int sprintf();

void externals_page_action(void)
{
    int the_result;
    int the_valid;

    the_result = 0;
    the_valid = 1;
    switch(active_control) {
    case 0:
        if ((page_context != 5) && (page_context != 7)) {
            advance_game(0);
        }
        break;
    case 1:
        if (page_context == 6) {
            open_acquire_part_panel(2);
        }
        else {
            show_other_car_designs_panel();
        }
        return;
    case 2:
        if (page_context == 6) {
            open_acquire_part_panel(1);
        }
        else {
            if (player_team == page_choice_1) {
                if (offer_new_chassis(page_choice_1, page_choice_2) != 0) {
                    show_copy_plans_panel();
                }
                else {
                }
            }
            else {
                show_message(main_window, load_text(0x1a1d), load_title(0x1a1e), 0);
            }
        }
        return;
    case 3:
        load_large_buttons();
        if (page_context == 0) {
            leave_car_pages();
        }
        else if (page_context == 5) {
            open_pit_stops_page((int)player_team, page_choice_2, 0);
        }
        else if (page_context == 7) {
            return_to_car_report();
        }
        else if (page_context == 6) {
            show_research_menu_page();
        }
        else {
            start_session((int)page_context);
        }
        return;
    case 4:
        the_result = choose_next_seat(page_choice_2);
        sprintf((char *)&page_text + 0x47e, "%d",
            (int)chassis[page_choice_1][page_choice_2].ballast);
        break;
    default:
        if (((ui_mode == '\n') ? panel_controls[panel_control].value
            : page_controls[active_control].value) >= 100) {
            load_large_buttons();
            icon_bar_action();
            return;
        }
    }
    if (((active_control != 0x14) && (the_result == 0)) && (player_team == page_choice_1)) {
        the_valid = offer_new_chassis(page_choice_1, page_choice_2);
    }
    if (((player_team == page_choice_1) || (active_control < 5)) && (the_valid != 0)) {
        switch(active_control) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 0xb:
        case 0xc:
            page_choice_3 = active_control + 6;
            show_part_shelf_panel();
            break;
        case 0xd:
            show_car_report_page(2);
            break;
        case 0xe:
            if (page_context == 5) {
                show_message(main_window, load_text(0x2395), load_title(0x1aff), 0);
            }
            else if (page_context == 7) {
                show_message(main_window, load_text(0x26ff), load_title(0x1aff), 0);
            }
            else {
                if (mechanics_have_work((int)player_team, 0x32) == 1) {
                    tunnel_opened_from_setup = 0;
                    show_wind_tunnel_page();
                }
            }
            break;
        case 0xf:
            show_staff_time_panel(2);
            break;
        case 0x10:
            show_new_parts_panel();
            break;
        }
    }
    else if (player_team != page_choice_1) {
        show_message(main_window, load_text(0x1a1f), load_title(0x1a20), 0);
        active_control = 9999;
    }
    if (the_valid == 0) {
        release_control();
    }
    if (the_result == 1) {
        load_external_part_pictures();
        show_page_busy(0);
    }
}
