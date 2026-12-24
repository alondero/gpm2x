/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047cfa0.

#include "text.h"
#include "control.h"
#include "window.h"
#include "team.h"

extern int sponsors_time_opened;
extern int page_flags;
extern int page_event;
extern int page_choice_3;
extern char unsaved_changes;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_flags;
extern int panel_control;
extern int panel_event;
extern int active_control;
extern char goods_licence_races[];
extern int stop_page_timer();
extern int advance_game();
extern int show_main_page();
extern int show_message();
extern int control_under_mouse();
extern int icon_bar_action();
extern int find_wanted_goods();
extern int draw_goods_ticks();
extern int draw_merchandise_income();
extern int draw_goods_row();
extern int licence_value();
extern int draw_goods_details();
extern int agree_licence(int, int, int, char);
extern int open_sponsors_time_page();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseCapture(void);

void merchandise_page_action(void)
{
    char races_2;
    int row_2;
    int this_amount;

    switch (active_control) {
    case 0:
        advance_game(0);
        return;
    case 1:
        stop_page_timer();
        if (sponsors_time_opened == 1) {
            open_sponsors_time_page();
        }
        else {
            show_main_page();
        }
        return;
    default:
        if (chosen_value() >= 0x64) {
            icon_bar_action();
            return;
        }
        text_colour = 0xb;
        if (event_is(3) != 0) {
        }
        else {
            if (event_is(1) != 0) {
                row_2 = page_choice_3;
                if (ui_mode == 0xa) {
                    page_choice_3 = panel_controls[panel_control].value;
                }
                else {
                    page_choice_3 = page_controls[active_control].value;
                }
                draw_goods_row(row_2, 0, 1);
                draw_goods_row(page_choice_3, 1, 1);
            }
            else {
                if (flag_is_set(1) != 0) {
                    page_flags &= -2;
                    windows[0].page_flags = page_flags;
                    page_flags &= -5;
                    windows[0].page_flags = page_flags;
                    ReleaseCapture();
                    if (teams[player_team].goods_state[page_choice_3] != 0xff) {
                        draw_goods_details(1);
                        show_message(main_window, load_text(0x18c7), load_title(0x18c8), 0);
                    }
                    else {
                        races_2 = *(char *)(goods_licence_races + page_choice_3);
                        this_amount = licence_value(player_team, page_choice_3, (unsigned char)races_2);
                        if (agree_licence(player_team, page_choice_3, this_amount, races_2) != 0) {
                            unsaved_changes = 1;
                            draw_goods_row(page_choice_3, 1, 1);
                            find_wanted_goods();
                            draw_goods_ticks(1);
                            draw_merchandise_income(1);
                        }
                    }
                    active_control = control_under_mouse();
                    windows[0].active_control = active_control;
                    if (active_control != 0x270f) {
                        page_event = 1;
                        windows[0].page_event = page_event;
                        merchandise_page_action();
                    }
                }
            }
        }
        return;
    }
}
