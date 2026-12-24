/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00472a20.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"
#include "driver.h"

extern char insurance_before;
extern char insurance_before_2;
extern char insurance_before_3;
extern char unsaved_changes;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern char insurance_page_seen;
int advance_game(char key);
int show_main_page(void);
int find_driver(unsigned int team, unsigned int seat);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int icon_bar_action(void);
int toggle_control(int control, int style);
int work_out_insurance(unsigned int team);
int delete_mail_of_kind(int team, int kind);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);

void insurance_page_action(void)
{
    int driver_number;

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        insurance_page_seen = 0;
        if ((((char)teams[player_team].insurance_policy[0] != insurance_before) ||
            ((char)teams[player_team].insurance_policy[1] != insurance_before_2)) ||
            ((char)teams[player_team].insurance_policy[2] != insurance_before_3)) {
            delete_mail_of_kind((int)player_team, 10);
            send_mail((int)player_team, 0, 10, 0x14, 0xffffffff);
        }
        show_main_page();
        break;
    case 2:
    case 5:
    case 8:
        if (find_driver((int)player_team, (active_control - 2) / 3) != 0) {
            show_message(main_window, (char *)load_text(0x223d), (char *)load_title(0x223e), 0);
        }
        break;
    case 3:
    case 6:
    case 9:
        driver_number = find_driver((int)player_team, (active_control + 1) / 5);
        if ((driver_number != 0) && (drivers[driver_number - 1].absence_races != 0)) {
            show_message(main_window, (char *)load_text(0x2413), (char *)load_title(0x223e), 0);
        }
        else {
            if ((driver_number != 0) ||
                ((teams[player_team].insurance_policy[(active_control + 1) / 5] & 2) == 2)) {
                teams[player_team].insurance_policy[(active_control + 1) / 5] ^= 2;
                work_out_insurance((int)player_team);
                toggle_control(active_control, 0);
                show_page(0);
                unsaved_changes = 1;
            }
        }
        break;
    case 4:
    case 7:
    case 10:
        driver_number = find_driver((int)player_team, active_control / 5);
        if ((driver_number != 0) && (drivers[driver_number - 1].absence_races != 0)) {
            show_message(main_window, (char *)load_text(0x2413), (char *)load_title(0x223e), 0);
        }
        else {
            if ((driver_number != 0) ||
                ((teams[player_team].insurance_policy[active_control / 5] & 4) == 4)) {
                teams[player_team].insurance_policy[active_control / 5] ^= 4;
                work_out_insurance((int)player_team);
                toggle_control(active_control, 0);
                show_page(0);
                unsaved_changes = 1;
            }
        }
        break;
    default:
        insurance_page_seen = 0;
        if ((((char)teams[player_team].insurance_policy[0] != insurance_before) ||
            ((char)teams[player_team].insurance_policy[1] != insurance_before_2)) ||
            ((char)teams[player_team].insurance_policy[2] != insurance_before_3)) {
            delete_mail_of_kind((int)player_team, 10);
            send_mail((int)player_team, 0, 10, 0x14, 0xffffffff);
            unsaved_changes = 1;
        }
        icon_bar_action();
        break;
    }
}
