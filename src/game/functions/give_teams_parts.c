/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c95b0.

#include "rules.h"
#include "chassis.h"

extern unsigned char part_count[];
extern int fitted_part();
extern int car_parts_cost();
extern int book_payment();
extern int fit_legal_driver_aids();
extern int newest_part();
extern int order_computer_teams();
extern int set_ideal_suspension();
extern int memcpy();
extern int rand();

void give_teams_parts(void)
{
    int the_part;
    int i;
    unsigned char *teams_p;
    int the_component;
    int the_team;
    int team_total_4;
    char this_team_order[16];

    teams_p = (unsigned char *)this_team_order;
    i = 0;
    team_total_4 = order_computer_teams(teams_p);
    for (i = 0; team_total_4 >= i; i++) {
        the_team = *teams_p;
        teams_p++;
        for (the_component = 0; the_component < 0x13; the_component++) {
            if (i < 3) {
                the_part = part_count[the_component];
                if (rand() * 0xa / 0x7fff == 1) {
                    the_part -= rand() * 3 / 0x7fff;
                }
            }
            else {
                if (i < 6) {
                    the_part = part_count[the_component];
                    if (rand() * 2 / 0x7fff == 1) {
                        the_part -= rand() * 5 / 0x7fff;
                    }
                }
                else {
                    if (i < 0xb) {
                        the_part = part_count[the_component] - rand() * 7 / 0x7fff;
                    }
                    else {
                        the_part = part_count[the_component] - rand() * 6 / 0x7fff;
                    }
                }
            }
            if (rules.newest_legal_part[the_component] < the_part) {
                the_part = rules.newest_legal_part[the_component];
            }
            else {
                if (the_part < 0) {
                    the_part = 0;
                }
            }
            if (newest_part(the_team, the_component) < the_part) {
                the_part = newest_part(the_team, the_component);
            }
            fitted_part(the_team, 0, the_component, the_part, 1);
        }
        fit_legal_driver_aids(the_team, 0);
        memcpy(&chassis[the_team][1], &chassis[the_team][0], sizeof(struct chassis));
        memcpy(&chassis[the_team][2], &chassis[the_team][0], sizeof(struct chassis));
        set_ideal_suspension(the_team, 0);
        set_ideal_suspension(the_team, 1);
        set_ideal_suspension(the_team, 2);
        book_payment(the_team, 0xf, car_parts_cost(the_team, 0) * 3);
    }
}
