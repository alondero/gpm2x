/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00474390.

#define WIN32_LEAN_AND_MEAN
#define atol atol_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atol
#undef sprintf
#include "text.h"
#include "window.h"
#include "team.h"

extern int page_choice_1;
extern char unsaved_changes;
extern char text_buffer[];
extern short player_team;
extern char panel_text;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control;
int show_panel(unsigned char flags);
int close_panel(unsigned char flags);
int draw_team_bar(int redraw);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int draw_loan_details(void);
int change_loan(char pay_back);
int book_payment(unsigned int team, int item, int amount);
int largest_loan(void);
char *money_text(int amount);
char *money_text_2(int amount);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
int atol();
int sprintf();

void loan_amount_panel_action(void)
{
    unsigned int lowest_a;
    char this_text[200];
    int loan_remaining_9;
    int avail_6;
    unsigned short the_chosen_answer;

    lowest_a = atol((char *)&panel_text + 0x64);
    if (panel_control < 2) {
        if (panel_control == 1) {
            if (page_choice_1 == 0) {
                if (lowest_a == 0) {
                    show_message(main_window, (char *)load_text(0x2263), (char *)load_title(0x2264), 0);
                    return;
                }
                if ((0 < (int)(teams[player_team].loan_remaining - lowest_a)) &&
                    ((int)(teams[player_team].loan_remaining - lowest_a) < 1000)) {
                    show_message(main_window, (char *)load_text(0x2398), (char *)load_title(0x2264), 0);
                    return;
                }
                unsaved_changes = 1;
                if (teams[player_team].cash < lowest_a) {
                    lowest_a = teams[player_team].cash;
                }
                if (teams[player_team].loan < lowest_a) {
                    lowest_a = teams[player_team].loan;
                }
                if (teams[player_team].loan_remaining < (int)lowest_a) {
                    lowest_a = teams[player_team].loan;
                }
                loan_remaining_9 = teams[player_team].loan_remaining;
                teams[player_team].loan_repay = lowest_a;
                teams[player_team].loan =
                    teams[player_team].loan - lowest_a;
                change_loan(1);
                if (0 < teams[player_team].loan_remaining) {
                    sprintf(this_text, (char *)load_text(0x2266), money_text(teams[player_team].loan_remaining),
                        teams[player_team].loan_races_left,
                        money_text_2(teams[player_team].loan_instalment));
                }
                else {
                    sprintf(this_text, (char *)load_text(0x2265), money_text(loan_remaining_9));
                }
                the_chosen_answer = show_message(main_window, this_text, (char *)load_title(0x2264), 4);
                if (the_chosen_answer == 7) {
                    close_panel(0);
                    teams[player_team].loan_borrow = lowest_a;
                    teams[player_team].loan =
                        teams[player_team].loan + lowest_a;
                    change_loan(0);
                    return;
                }
                close_panel(0);
                book_payment((int)player_team, 0x19, lowest_a);
                show_page(0);
                show_message(main_window, (char *)load_text(0x2267), (char *)load_title(0x2264), 0);
                send_mail((int)player_team, 0, 5, 0x15,
                    teams[player_team].loan_repay,
                    teams[player_team].loan_remaining,
                    teams[player_team].loan_instalment,
                    teams[player_team].loan_races_left, 0xffffffff);
            }
            else {
                avail_6 = largest_loan();
                if (lowest_a == 0) {
                    show_message(main_window, (char *)load_text(0x2268), (char *)load_title(0x2264), 0);
                    return;
                }
                if ((int)lowest_a % 1000 != 0) {
                    show_message(main_window, (char *)load_text(0x2269), (char *)load_title(0x2264), 0);
                    return;
                }
                if (avail_6 < lowest_a) {
                    lowest_a = avail_6;
                    show_message(main_window, (char *)load_text(0x226a), (char *)load_title(0x2264), 0);
                    show_panel(0);
                    return;
                }
                unsaved_changes = 1;
                teams[player_team].loan_borrow = lowest_a;
                teams[player_team].loan =
                    teams[player_team].loan + lowest_a;
                change_loan(0);
                sprintf(this_text, (char *)load_text(0x226b), money_text(teams[player_team].loan_remaining),
                    teams[player_team].loan_races_left,
                    money_text_2(teams[player_team].loan_instalment));
                the_chosen_answer = show_message(main_window, this_text, (char *)load_title(0x2264), 4);
                if (the_chosen_answer == 7) {
                    teams[player_team].loan_repay = lowest_a;
                    teams[player_team].loan =
                        teams[player_team].loan - lowest_a;
                    change_loan(1);
                    return;
                }
                close_panel(0);
                book_payment((int)player_team, 6, lowest_a);
                show_page(0);
                show_message(main_window, (char *)load_text(0x2267), (char *)load_title(0x2264), 0);
                send_mail((int)player_team, 0, 5, 0x14,
                    teams[player_team].loan_borrow,
                    teams[player_team].loan_remaining,
                    teams[player_team].loan_races_left,
                    teams[player_team].loan_instalment, 0xffffffff);
            }
            draw_loan_details();
            show_area(0x14, 0x14, 0xf0, 0xf9);
            draw_team_bar(1);
        }
        else {
            close_panel(0);
        }
    }
}
