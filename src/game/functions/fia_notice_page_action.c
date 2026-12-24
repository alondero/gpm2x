/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c54d0.

#include "text.h"
#include "event.h"
#include "team.h"

extern unsigned char event_index;
extern short page_context;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern int show_main_page();
extern int show_message();
extern int book_payment();
extern int money_text();
extern int next_event();
extern int disqualify_team();
extern int add_news();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();

void fia_notice_page_action(void)
{
    char text[300];
    int story;
    int kept_value;
    int this_amount;
    int amount;
    int roll_2;
    int unread_o;

    this_amount = events[event_index].values[3];
    amount = events[event_index].values[4];
    kept_value = events[event_index].values[5];
    switch (active_control) {
        return;
    case 1:
        if (events[event_index].values[0] != 2) {
            if (page_context == 0xa) {
                next_event();
            }
            else {
                show_main_page();
            }
            return;
        }
    case 2:
        if (active_control == 2) {
            if (show_message(main_window, load_text(0x2198), load_title(0x2199), 4) == 6) {
                roll_2 = rand() * 6 / 0x7fff;
                unread_o = events[event_index].values[2];
                switch (roll_2) {
                case 0:
                    show_message(main_window, load_text(0x219a), load_title(0x2199), 0);
                    kept_value = 0;
                    this_amount = kept_value;
                    amount = this_amount;
                    break;
                case 1:
                case 2:
                    show_message(main_window, load_text(0x219b), load_title(0x2199), 0);
                    break;
                default:
                    if (this_amount == 0) {
                        this_amount = 0xc350;
                        sprintf((int)text, load_text(0x219c), money_text(this_amount));
                        show_message(main_window, (int)text, load_title(0x2199), 0);
                    }
                    else {
                        this_amount <<= 1;
                        sprintf((int)text, load_text(0x219d), money_text(this_amount));
                        show_message(main_window, (int)text, load_title(0x2199), 0);
                    }
                    break;
                }
            }
        }
        if (this_amount != 0) {
            book_payment(player_team, 0x18, this_amount);
        }
        if (amount != 0) {
            teams[player_team].absent = (char)amount;
        }
        if (kept_value != 0) {
            disqualify_team(player_team);
        }
        story = -1;
        if (kept_value != 0) {
            disqualify_team(player_team);
            story = 1;
        }
        if (this_amount != 0) {
            story = 0;
        }
        if (amount != 0) {
            story = 2;
        }
        if (story != -1) {
            add_news(0x10, player_team, rand() * 0xa / 0x7fff << 2 | story);
        }
        if (page_context == 0xa) {
            next_event();
        }
        else {
            show_main_page();
        }
        return;
    case 0:
        ;
    }
}
