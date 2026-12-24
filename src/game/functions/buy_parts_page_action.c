/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d0cc0.

#include "network_state.h"
#include "text.h"
#include "control.h"
#include "engine.h"
#include "chassis.h"
#include "team.h"

extern short page_context;
extern unsigned char season_number;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern char page_background;
extern int panel_control;
extern short current_year;
extern int active_control;
extern int advance_game();
extern int show_message();
extern int show_page();
extern int icon_bar_action();
extern int show_seat_and_car_page();
extern int book_payment();
extern int prefixed_money_text();
extern int next_event();
extern int chassis_order_cost();
extern int build_chassis();
extern int reset_chassis_test_laps();
extern int send_team_details();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void buy_parts_page_action(void)
{
    int control_value_4;
    int season_m;
    int c;
    int this_amount;
    int season_j;
    int chassis_year_l;
    char text_9[200];

    chassis_year_l = current_year;
    season_j = season_number;
    switch (active_control) {
    case 0:
        if (page_context != 0xa) {
            advance_game(0);
        }
        return;
    case 1:
        control_value_4 = 0;
        for (c = 0; c < 3; c++) {
            if (((short (*)[72])(&chassis[player_team][0].season_built))[c][0] < season_j) {
                control_value_4++;
            }
        }
        if (teams[player_team].chassis_percent >= 0x64 && control_value_4 == 0 && teams[player_team].chassis_year < chassis_year_l) {
            teams[player_team].chassis_percent = 0;
            teams[player_team].chassis_work = 0;
            teams[player_team].chassis_year = chassis_year_l;
            reset_chassis_test_laps(player_team);
            show_message(main_window, load_text(0x26f8), load_title(0x26ef), 0);
        }
        if (page_context == 0xa) {
            if (network.mode != 0 && network.player != 0) {
                send_team_details(0xfe, player_team);
            }
            next_event();
        }
        else {
            page_background = 0xff;
            show_seat_and_car_page();
        }
        return;
    default:
        if (chosen_value() < 0x64) {
            if (ui_mode == 0xa) {
                control_value_4 = panel_controls[panel_control].value;
            }
            else {
                control_value_4 = page_controls[active_control].value;
            }
            if ((active_control & 1) != 0) {
                if (((unsigned char (*)[144])(&chassis[player_team][0].engine_fitted))[control_value_4][0] != 0) {
                    if (show_message(main_window, load_text(0x26ee), load_title(0x26ef), 1) == 2) {
                        return;
                    }
                }
                this_amount = engines[teams[player_team].engine].price;
                if (teams[player_team].cash > this_amount) {
                    sprintf((int)text_9, load_text(0x26f3), prefixed_money_text("", this_amount));
                    if (show_message(main_window, (int)text_9, load_title(0x26ef), 1) == 1) {
                        ((char (*)[144])(&chassis[player_team][0].engine_fitted))[control_value_4][0] = 1;
                        book_payment(player_team, 0x10, this_amount);
                        show_page(0);
                    }
                }
                else {
                    show_message(main_window, load_text(0x26f1), load_title(0x26ef), 0);
                }
            }
            else {
                if (((short (*)[72])(&chassis[player_team][0].season_built))[control_value_4][0] == season_j) {
                    if (show_message(main_window, load_text(0x26f0), load_title(0x26ef), 1) == 2) {
                        return;
                    }
                }
                if (teams[player_team].chassis_percent >= 0x64) {
                    season_m = season_j;
                }
                else {
                    season_m = teams[player_team].chassis_year - 0x7cc;
                }
                this_amount = chassis_order_cost(player_team, 1);
                if (teams[player_team].cash > this_amount) {
                    sprintf((int)text_9, load_text(0x26f2), season_m + 0x7cc, prefixed_money_text("", this_amount));
                    if (show_message(main_window, (int)text_9, load_title(0x26ef), 1) == 1) {
                        build_chassis(player_team, control_value_4, season_m);
                        book_payment(player_team, 0xf, this_amount);
                        show_page(0);
                    }
                }
                else {
                    show_message(main_window, load_text(0x26f1), load_title(0x26ef), 0);
                }
            }
        }
        else {
            icon_bar_action();
        }
        return;
    }
}
