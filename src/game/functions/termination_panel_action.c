/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00419000.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "text.h"
#include "driver.h"
#include "team.h"

extern int page_choice_1;
extern char unsaved_changes;
extern int asking_price;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control;
int close_panel(unsigned char flags);
int load_team_drivers_page(void);
int send_driver_teams(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int book_payment(unsigned int team, int item, int amount);

void termination_panel_action(void)
{
    switch (panel_control) {
    case 0: {
            if (drivers[page_choice_1].seat == 2) {
                show_message(main_window, load_text(0x2768), load_title(0x12e), 0);
            }
            if (asking_price < teams[player_team].cash) {
                close_panel(4);
                book_payment((int)player_team, 0xe, asking_price);
                teams[player_team].dismissals++;

                drivers[page_choice_1].team = 0xe;
                drivers[page_choice_1].absence_cause = 0;
                drivers[page_choice_1].absence_races = 0;
                send_driver_teams();
                load_team_drivers_page();
                unsaved_changes = 1;
            }
            else {
                close_panel(0);
                show_message(main_window, load_text(0x2419), load_title(0x2264), 0);
            }
        }
        break;
    case 1:
        close_panel(0);
        if (network.mode != 0) {
            show_page(0);
        }
        break;
    }
}
