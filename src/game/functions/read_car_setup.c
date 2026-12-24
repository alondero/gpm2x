/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b20e0.

#include "text.h"
#include "chassis.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int show_message();
extern int chassis_parts_score();
extern int clear_car_report();
extern int setup_change_work();
extern int mechanics_have_work();
extern int take_mechanics_work();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);

int read_car_setup(int file)
{
    struct chassis *saved_chassis_j;
    int unread_9;
    struct chassis *loaded_chassis;
    int unread_8;
    int d;
    int work_3;

    unread_9 = 0;
    unread_8 = 0;
    loaded_chassis = &chassis[14][0];
    _lread(file, loaded_chassis, 0x90);
    chassis[14][2] = chassis[page_choice_1][page_choice_2];
    saved_chassis_j = &chassis[14][2];
    teams[14].cash = teams[page_choice_1].cash;
    teams[14].race_ledger[15] = teams[page_choice_1].race_ledger[15];
    teams[14].year_ledger[15] = teams[page_choice_1].year_ledger[15];
    teams[14].mechanics.available = teams[page_choice_1].mechanics.available;
    work_3 = setup_change_work(loaded_chassis, saved_chassis_j);
    if (mechanics_have_work(page_choice_1, work_3) == 0) {
        show_message(main_window, load_text(0x3b87), load_title(0x1af8), 0);
    }
    else {
        take_mechanics_work(page_choice_1, work_3);
        teams[page_choice_1].mechanics.available = teams[14].mechanics.available;
        teams[page_choice_1].cash = teams[14].cash;
        teams[page_choice_1].race_ledger[15] = teams[14].race_ledger[15];
        teams[page_choice_1].year_ledger[15] = teams[14].year_ledger[15];
        saved_chassis_j->gears = loaded_chassis->gears;
        saved_chassis_j->front_wing = loaded_chassis->front_wing;
        saved_chassis_j->rear_wing = loaded_chassis->rear_wing;
        saved_chassis_j->tyre_pressure = loaded_chassis->tyre_pressure;
        saved_chassis_j->brake_balance = loaded_chassis->brake_balance;
        for (d = 0; d < 7; d++) {
            saved_chassis_j->gear_ratio[d] = loaded_chassis->gear_ratio[d];
        }
        for (d = 0; d < 4; d++) {
            saved_chassis_j->suspension[d] = loaded_chassis->suspension[d];
        }
        saved_chassis_j->centre_of_gravity = loaded_chassis->centre_of_gravity;
        saved_chassis_j->ballast = loaded_chassis->ballast;
        saved_chassis_j->weight = chassis_parts_score(page_choice_1, page_choice_2);
        chassis[page_choice_1][page_choice_2] = chassis[14][2];
        chassis[page_choice_1][page_choice_2].weight = chassis_parts_score(page_choice_1, page_choice_2);
        clear_car_report(player_team, page_choice_2);
        show_message(main_window, load_text(0x3b96), load_title(0x1af8), 0);
    }
    return 1;
}
