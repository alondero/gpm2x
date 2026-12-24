/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047a7f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

#include "team.h"

extern short mail_count[];
extern short page_context;
extern unsigned char offered_sponsor;
extern unsigned int deal_amount;
extern unsigned char deal_races;
extern unsigned char offered_zone;
extern int page_choice_3;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int sign_sponsor(int sponsor, int team, int slot, int amount, unsigned int races);
int show_new_mail_page(void);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
int show_mail_from(int team, unsigned int message);

void sponsor_deal_page_action(void)
{
    int mail_waiting;

    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        if (show_message(main_window, load_text(0x241a), load_title(0x69), 4) == 6) {
            mail_waiting = mail_count[player_team];
            mail_count[player_team] = (short)page_choice_3;
            sign_sponsor(offered_sponsor, (int)player_team, offered_zone, deal_amount, deal_races);
            mail_count[player_team] = mail_waiting;
            teams[player_team].sponsor_is_one_off[offered_zone] = 1;
            if (page_context == 10) {
                show_new_mail_page();
            }
            else {
                show_mail_from((int)player_team, page_choice_3);
            }
        }
        break;
    case 2:
        mail_waiting = mail_count[player_team];
        mail_count[player_team] = (short)page_choice_3;
        send_mail((int)player_team, 0, 4, 1, 0, 0xffffffff);
        mail_count[player_team] = mail_waiting;
        if (page_context == 10) {
            show_new_mail_page();
        }
        else {
            show_mail_from((int)player_team, page_choice_3);
        }
        break;
    }
}
