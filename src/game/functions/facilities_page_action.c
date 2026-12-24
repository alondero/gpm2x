/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00460720.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "control.h"
#include "team.h"

extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern unsigned int facility_build_costs[];
extern unsigned int facility_sale_values[];
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, int *title, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int enable_control(int control, int redraw);
int icon_bar_action(void);
int leave_car_pages(void);
int show_build_facility_panel(void);
int show_sell_facility_panel(void);
int set_controls_on(int first, int last, int on, int style);
int book_payment(unsigned int team, int item, int amount);
unsigned char * money_text(unsigned int amount);
int sprintf();

void facilities_page_action(void)
{
    int the_facility;
    char this_text[200];

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        leave_car_pages();
        break;
    case 2:
        show_build_facility_panel();
        break;
    case 3:
        show_sell_facility_panel();
        break;
    default:
        if (chosen_value() >= 100) {
            icon_bar_action();
        }
        else {
            if (ui_mode == '\n') {
                the_facility = panel_controls[panel_control].value;
            }
            else {
                the_facility = page_controls[active_control].value;
            }
            if (teams[player_team].facility_state[the_facility] == 0) {
                if (facility_build_costs[the_facility] >
                    teams[player_team].cash) {
                    show_message(main_window, load_text(0x2419), load_title(0x2264), 0);
                }
                else {
                    sprintf(this_text, load_text(0x1cd5), load_title(the_facility + 0x1cca), money_text(facility_build_costs[the_facility]), &title_buffer);
                    if (show_message(main_window, this_text, load_text(0x1cd4), 4) == 6) {
                        book_payment((int)player_team, 0x1b, facility_build_costs[the_facility]);
                        if (teams[player_team].cash != 0) {
                            teams[player_team].facility_state[the_facility] = 1;
                            teams[player_team].facility_races_left[the_facility] = 0x10;
                            disable_control(active_control);
                        }
                        show_page(0);
                    }
                }
            }
            else if (teams[player_team].facility_state[the_facility] == 2) {
                sprintf(this_text, load_text(0x1cdb), load_title(the_facility + 0x1cca), money_text(facility_sale_values[the_facility]));
                if (show_message(main_window, this_text, load_text(0x1cd4), 4) == 6) {
                    book_payment((int)player_team, 0x1c, facility_sale_values[the_facility]);
                    teams[player_team].facility_state[the_facility] = 0;
                    set_controls_on(active_control, active_control, 0, 0);
                    enable_control(active_control, 0);
                    show_page(0);
                }
            }
            else {
                show_message(main_window, load_text(0x2415), load_title(0x1cd4), 0);
            }
        }
        break;
    }
}
