/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004771b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "control.h"
#include "team.h"

extern int page_choice_1;
extern char team_names;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
unsigned int change_cash(int team, int amount);
int advance_game(char key);
int draw_team_bar(int redraw);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int icon_bar_action(void);
int add_to_ledger(int team, int item, int amount);
int leave_research_pages(void);
int draw_technology_teams(void);
unsigned int spying_succeeds(int team, int other_team);
int show_research_menu_page(void);
unsigned char * money_text(unsigned int amount);
int sprintf();

void acquire_technology_page_action(void)
{
    char text_9[200];

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        if (page_choice_1 == -1) {
            show_message(main_window, load_text(0x1edf), load_title(0x1ede), 0);
        }
        else if (0 < (int)(unsigned int)teams[player_team].technology_enquiries) {
            show_message(main_window, load_text(0x1edd), load_title(0x1ede), 0);
        }
        else {
            sprintf(text_9, load_text(0x1ee0),
                &team_names + (unsigned int)teams[page_choice_1].name * 0x14,
                money_text((6 - (unsigned int)teams[page_choice_1].security_adviser) * 10000));
            if (show_message(main_window, text_9, load_title(0x1ede), 4) == 6) {
                add_to_ledger((int)player_team, 0x16,
                    (6 - (unsigned int)teams[page_choice_1].security_adviser) * 10000);
                if ((6 - (unsigned int)teams[page_choice_1].security_adviser) * 10000 <
                    teams[player_team].cash) {
                    change_cash((int)player_team,
                        (6 - (unsigned int)teams[page_choice_1].security_adviser) * -10000);
                    if (spying_succeeds((int)player_team, page_choice_1) == 0) {
                        show_message(main_window, load_text(0x1ee1), load_title(0x1ede), 0);
                        teams[player_team].enquiries =
                            teams[player_team].enquiries |
                            1 << (unsigned char)page_choice_1;
                    }
                    else {
                        show_message(main_window, load_text(0x25ee), load_title(0x1ede), 0);
                        show_research_menu_page();
                        return;
                    }
                }
                else {
                    show_message(main_window, load_text(0x3b6a), load_title(0x1ede), 0);
                }
                draw_team_bar(1);
            }
        }
        break;
    case 2:
        leave_research_pages();
        break;
    default:
        if (((ui_mode == 10 ? panel_controls[panel_control].value : page_controls[active_control].value) != page_choice_1) && ((ui_mode == 10 ? panel_controls[panel_control].value : page_controls[active_control].value) < 100)) {
            if (ui_mode == 10) {
                page_choice_1 = panel_controls[panel_control].value;
            }
            else {
                page_choice_1 = page_controls[active_control].value;
            }
            draw_technology_teams();
            show_area(0x32, 0x6e, 0x140, 0x100);
        }
        else {
            icon_bar_action();
        }
        break;
    }
}
