/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d81c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "mail.h"
#include "window.h"

extern int main_window;
extern int active_control;
extern int app_instance;
extern unsigned char text_buffer[];
extern short mail_count[];
extern unsigned char title_buffer[];
extern short player_team;
extern int page_choice_2;
extern int page_choice_3;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int dim_control(int control, int redraw);
int undim_control(int control, int redraw);
int show_sponsor_deal_page(int block, unsigned int position, unsigned int amount, unsigned char races);
int next_event(void);
int show_new_mail_page(void);
int enable_sponsor_reply(int team, int message, unsigned int control);

void new_mail_page_action(void)
{
    int team;

    team = (int)player_team;
    switch(active_control) {
    case 0:
        break;
    case 1:
        page_choice_3 = page_choice_3 + 1;
        if (mail_count[player_team] - 1 <= page_choice_3) {
            dim_control(1, 0);
        }
        page_choice_2 = (int)mail_count[player_team] | page_choice_3 << 8;
        undim_control(2, 0);
        enable_sponsor_reply((int)player_team, page_choice_3, 3);
        show_page(0);
        break;
    case 2:
        page_choice_3 = page_choice_3 - 1;
        if (page_choice_3 <= 0) {
            dim_control(2, 0);
        }
        page_choice_2 = (int)mail_count[player_team] | page_choice_3 << 8;
        undim_control(1, 0);
        enable_sponsor_reply((int)player_team, page_choice_3, 3);
        show_page(0);
        break;
    case 3:
        show_sponsor_deal_page(mail[team][page_choice_3].values[1],
            mail[team][page_choice_3].values[2],
            mail[team][page_choice_3].values[3],
            mail[team][page_choice_3].values[4]);
        break;
    case 4:
        if (show_message(main_window, load_text(0x23a3), load_title(0x9f9), 0x31) == 1) {
            mail_count[player_team] = 0;
            show_new_mail_page();
        }
        break;
    case 5:
        next_event();
        break;
    }
}
