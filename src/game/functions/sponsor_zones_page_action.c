/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00479e70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"
#include "team.h"

extern int sponsors_time_opened;
extern int page_choice_2;
extern int page_choice_3;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char key);
int show_main_page(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int icon_bar_action(void);
int show_sponsor_offers_panel(void);
int show_sponsors_time_page(void);
int move_or_drop_sponsor_offers(void);

void sponsor_zones_page_action(void)
{

    if (page_choice_2 == 0) {
        switch(active_control) {
        case 0:
            move_or_drop_sponsor_offers();
            advance_game(0);
            break;
        case 1:
            move_or_drop_sponsor_offers();
            if (sponsors_time_opened == 1) {
                show_sponsors_time_page();
            }
            else {
                show_main_page();
            }
            break;
        default:
            if (chosen_value() >= 100) {
                move_or_drop_sponsor_offers();
                icon_bar_action();
                break;
            }
            {
                page_choice_3 = chosen_value() - 0x14;
                if (teams[player_team].sponsor[page_choice_3] != 0xff) {
                    show_message(main_window, load_text(0x187a), load_title(0x187b), 0);
                }
                else {
                    show_sponsor_offers_panel();
                }
            }
            break;
        }
    }
}
