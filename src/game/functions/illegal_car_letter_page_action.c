/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00426a70.

#include "rules.h"
#include "event.h"
#include "chassis.h"
#include "team.h"

extern unsigned char event_index;
extern short page_context;
extern int letter_staff_kind;
extern int illegal_letter_number;
extern short player_team;
extern char part_count[];
extern int active_control;
int load_team_drivers_page(void);
int show_pick_driver_to_hire_panel(void);
int show_staff_page(void);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
unsigned int fit_part(int team, int seat, int component, int part, int show_picture);
int next_event(void);
unsigned char * newest_part(int team, int component);
int show_vacancy_panel(void);

void illegal_car_letter_page_action(void)
{
    int component;
    int this_part;
    int the_part;

    if (active_control == 0) {
        return;
    }
    switch(illegal_letter_number) {
    case 10:
        if (active_control == 2) {
            chassis[player_team][events[(unsigned int)event_index].values[1]].driver_aids =
                chassis[player_team][events[(unsigned int)event_index].values[1]].driver_aids &
                ~rules.banned_driver_aids;
            for (component = 0; component < 0x13; component = component + 1) {
                part_name((int)player_team, events[(unsigned int)event_index].values[1],
                    component, 0, &the_part);
                if ((unsigned char)part_count[component] - 1 == the_part) {
                    the_part = newest_part((int)player_team, component);
                }
                if (rules.newest_legal_part[component] < the_part) {
                    this_part = newest_part((int)player_team, component);
                    if (rules.newest_legal_part[component] < this_part) {
                        this_part = (int)rules.newest_legal_part[component];
                    }
                    teams[player_team].mechanics.available =
                        teams[player_team].mechanics.available + 10;
                    fit_part((int)player_team,
                        events[(unsigned int)event_index].values[1], component, this_part
                        , 0);
                }
            }
            if (chassis[player_team][events[(unsigned int)event_index].values[1]].weight < rules.minimum_weight) {
                chassis[player_team][events[(unsigned int)event_index].values[1]].ballast =
                    (rules.minimum_weight -
                    chassis[player_team][events[(unsigned int)event_index].values[1]].weight) +
                    chassis[player_team][events[(unsigned int)event_index].values[1]].ballast;
            }
        }
        next_event();
        return;
    case 0x49:
    case 0x4a:
        load_team_drivers_page();
        return;
    case 0x4c:
        load_team_drivers_page();
        show_pick_driver_to_hire_panel();
        return;
    }

    if (page_context == 10) {
        show_vacancy_panel();
    }
    else {
        switch(letter_staff_kind) {
        case 8:
            load_team_drivers_page();
            break;
        case 10:
            next_event();
            break;
        default:
            show_staff_page();
            break;
        }
    }
}
