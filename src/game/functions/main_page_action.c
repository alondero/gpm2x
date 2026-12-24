/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040b310.

#include "control.h"

extern short mail_count[];
extern short page_context;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int active_control;
int advance_game(char key);
int open_menu_page(char icon, unsigned char param_2);
int next_player_team(void);
int start_time_limit(void);
int show_toolbar_menu_panel(int control, unsigned char menu, unsigned int chosen_call);
int show_page(unsigned int flags);
int icon_bar_action(void);
int icon_bar_choice(int icon);
int show_all_news(unsigned int story);

void main_page_action(void)
{
    control_pictures = page_button_pictures;
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 10:
    case 0xb:
        show_toolbar_menu_panel(active_control, active_control - 1, open_menu_page);
        break;
    case 6:
        page_context = 0;
        show_all_news(0);
        break;
    case 7:
        icon_bar_choice(0x1c);
        break;
    case 9:
        icon_bar_choice(0x20);
        break;
    case 0xc:
        next_player_team();
        start_time_limit();
        if (mail_count[player_team] != 0) {
            page_controls[10].pressed_picture = 0xfffffffd;
            page_controls[10].picture = 0xfffffffc;
        }
        else {
            page_controls[10].pressed_picture = 0xffffffff;
            page_controls[10].picture = 0xfffffffe;
        }
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
