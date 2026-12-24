/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00415b20.

#include "network_state.h"
#include "driver.h"
#include "team.h"

extern int page_choice_2[];
extern char unsaved_changes;
extern unsigned char chosen_seat;
extern short player_team;
extern int panel_control;
int close_panel(int flags);
int refresh_panel();
int draw_driver_new_role_panel(void);
int send_driver_teams(void);
int find_driver(unsigned int team, unsigned int seat);
int show_page_busy(int flags);
int show_page(int flags);
int send_three_numbers(int first, int second, int third);

void driver_new_role_panel_action(void)
{
    int the_first;
    int this_second;
#define first the_first
#define second this_second

    switch(panel_control) {
    case 0:
        if (chosen_seat == page_choice_2[0]) {
            close_panel(0);
            if (network.mode != 0) {
                show_page(0);
            }
        }
        else {
            unsaved_changes = 1;
            close_panel(4);
            first = teams[player_team].insurance_policy[page_choice_2[0]];
            teams[player_team].insurance_policy[page_choice_2[0]] =
                teams[(int)player_team].insurance_policy[(unsigned int)chosen_seat];
            teams[(int)player_team].insurance_policy[(unsigned int)chosen_seat] = first;
            first = find_driver((int)player_team, chosen_seat) - 1;
            second = find_driver((int)player_team, page_choice_2[0]) - 1;
            drivers[second].seat = chosen_seat;
            drivers[first].seat = (unsigned char)page_choice_2[0];
            if ((int)(unsigned int)chosen_seat < (int)page_choice_2[0]) {
                if (drivers[second].morale < 4) {
                    drivers[second].morale++;
                }
                if (0 < drivers[first].morale) {
                    drivers[first].morale--;
                }
            }
            else {
                if (drivers[first].morale < 4) {
                    drivers[first].morale++;
                }
                if (0 < drivers[second].morale) {
                    drivers[second].morale--;
                }
            }
            if ((drivers[first].morale < 0) ||
                ('\n' < drivers[first].morale)) {
                drivers[first].morale = 0;
            }
            else if (4 < drivers[first].morale) {
                drivers[first].morale = 4;
            }
            if (network.mode != 0) {
                if (network.player != 0) {
                }
            }
            send_three_numbers(first, 0xb, 1);
            send_three_numbers(second, 0xb, 0xffffffff);
            send_driver_teams();
            show_page_busy(0);
        }
        break;
    default:
        if ((panel_control != 3) || (find_driver((int)player_team, 2) != 0)) {
            chosen_seat = panel_control - 1;
            draw_driver_new_role_panel();
            refresh_panel();
        }
        break;
    }
}
