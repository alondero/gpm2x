/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bfa50.

#include "sort.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned char mechanic_names;
extern short race_index;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
int team_with_next_staff(int kind, unsigned int person);
unsigned char * next_contract(int team, int role);
unsigned int driver_has_next_contract(unsigned int driver);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);
int find_driver(unsigned int team, unsigned int seat);
int add_news(unsigned int kind, unsigned int subject, unsigned int other_subject);
unsigned int compare_unsigned();
int qsort();
int rand();
int strcpy();

void plan_computer_contracts(void)
{
    unsigned int manager_order_9[32];
    int count_5;
    unsigned int the_mechanic_order[32];
    int count_4;
    unsigned int team_n;
    int n;
    unsigned int person_6;
    struct sort_entry ranking_2[78];
    int count_3;
    int entry_3;
    int contract_m;
    struct contract *next_contract_5;
    int count_2;
    int the_count;
    unsigned int this_driver;
    unsigned int engineers_in_order[32];
    unsigned int the_best_drivers[78];
    unsigned int other_driver_2;
    unsigned int designers_in_order[32];
    unsigned int teams_in_order[14];
    unsigned int drivers_by_seat[78];

    team_n = 0;
    n = 0;
    the_count = 0;
    count_4 = 0;
    count_5 = 0;
    count_2 = 0;
    count_3 = 0;
    for (entry_3 = 0; entry_3 < 0xe; entry_3 = entry_3 + 1) {
        ranking_2[entry_3].item = (unsigned char)entry_3;
        ranking_2[entry_3].score = (unsigned int)teams[entry_3].quality;
    }
    qsort(ranking_2, 0xd, 6, (void *)compare_unsigned);
    for (entry_3 = 0; entry_3 < 0xe; entry_3 = entry_3 + 1) {
        teams_in_order[entry_3] = (unsigned int)ranking_2[entry_3].item;
    }
    for (entry_3 = 0; entry_3 < 0x20; entry_3 = entry_3 + 1) {
        ranking_2[entry_3].item = (unsigned char)entry_3;
        ranking_2[entry_3].score = 9 - designers[entry_3].ability;
    }
    qsort(ranking_2, 0xd, 6, (void *)compare_unsigned);
    for (entry_3 = 0; entry_3 < 0x20; entry_3 = entry_3 + 1) {
        designers_in_order[entry_3] = (unsigned int)ranking_2[entry_3].item;
    }
    for (entry_3 = 0; entry_3 < 0x20; entry_3 = entry_3 + 1) {
        ranking_2[entry_3].item = (unsigned char)entry_3;
        ranking_2[entry_3].score = 9 - engineers[entry_3].ability;
    }
    qsort(ranking_2, 0x20, 6, (void *)compare_unsigned);
    for (entry_3 = 0; entry_3 < 0x20; entry_3 = entry_3 + 1) {
        engineers_in_order[entry_3] = (unsigned int)ranking_2[entry_3].item;
    }
    for (entry_3 = 0; entry_3 < 0x20; entry_3 = entry_3 + 1) {
        ranking_2[entry_3].item = (unsigned char)entry_3;
        ranking_2[entry_3].score = 9 - mechanics[entry_3].ability;
    }
    qsort(ranking_2, 0x20, 6, (void *)compare_unsigned);
    for (entry_3 = 0; entry_3 < 0x20; entry_3 = entry_3 + 1) {
        the_mechanic_order[entry_3] = (unsigned int)ranking_2[entry_3].item;
    }
    for (entry_3 = 0; entry_3 < 0x20; entry_3 = entry_3 + 1) {
        ranking_2[entry_3].item = (unsigned char)entry_3;
        ranking_2[entry_3].score = 9 - commercial_managers[entry_3].ability;
    }
    qsort(ranking_2, 0x20, 6, (void *)compare_unsigned);
    for (entry_3 = 0; entry_3 < 0x20; entry_3 = entry_3 + 1) {
        manager_order_9[entry_3] = (unsigned int)ranking_2[entry_3].item;
    }
    for (entry_3 = 0; entry_3 < 0x4e; entry_3 = entry_3 + 1) {
        ranking_2[entry_3].item = (unsigned char)entry_3;
        ranking_2[entry_3].score =
            0x7fff - (unsigned int)drivers[entry_3].season_points;
    }
    qsort(ranking_2, 0x4e, 6, (void *)compare_unsigned);
    for (entry_3 = 0; entry_3 < 0x4e; entry_3 = entry_3 + 1) {
        the_best_drivers[entry_3] = (unsigned int)ranking_2[entry_3].item;
    }
    for (n = 0; n < 0xd; n = n + 1) {
        team_n = teams_in_order[n];
        if (teams[team_n].control != 0) continue;
        {
            for (contract_m = 0; contract_m < 4; contract_m = contract_m + 1) {
                next_contract_5 = &teams[team_n].contracts[contract_m];
                person_6 = (unsigned int)(unsigned char)next_contract_5->person;
                if ((person_6 == 0x21) &&
                    ((race_index == 0xd || ((rand() * 2) / 0x7fff == 0)))) {
                    switch(contract_m) {
                    case 0:
                        person_6 = find_designer(team_n);
                        break;
                    case 1:
                        person_6 = find_engineer(team_n);
                        break;
                    case 2:
                        person_6 = find_mechanic(team_n);
                        break;
                    case 3:
                        person_6 = find_commercial_manager(team_n);
                    default:
                        break;
                    }
                    if (team_with_next_staff(contract_m + 4, person_6) == 0xe &&
                        (rand() * 2) / 0x7fff == 0) {
                    }
                    else {
                        switch(contract_m) {
                        case 0:
                            while (team_with_next_staff(4, designers_in_order[the_count]) != 0xe) {
                                the_count = the_count + 1;
                                if (the_count >= 0x20) {
                                    the_count = 0;
                                }
                            }
                            person_6 = designers_in_order[the_count];
                            break;
                        case 1:
                            while (team_with_next_staff(5, engineers_in_order[count_4]) != 0xe) {
                                count_4 = count_4 + 1;
                                if (count_4 >= 0x20) {
                                    count_4 = 0;
                                }
                            }
                            person_6 = engineers_in_order[count_4];
                            break;
                        case 2:
                            while (team_with_next_staff(6, the_mechanic_order[count_5]) != 0xe) {
                                count_5 = count_5 + 1;
                                if (count_5 >= 0x20) {
                                    count_5 = 0;
                                }
                            }
                            person_6 = the_mechanic_order[count_5];
                            break;
                        case 3:
                            while (team_with_next_staff(7, manager_order_9[count_2]) != 0xe) {
                                count_2 = count_2 + 1;
                                if (count_2 >= 0x20) {
                                    count_2 = 0;
                                }
                            }
                            person_6 = manager_order_9[count_2];
                        default:
                            break;
                        }
                    }
                    entry_3 = (rand() * 3) / 0x7fff;
                    if (entry_3 == 0) {
                        entry_3 = 1;
                    }
                    else if (entry_3 == 1) {
                        entry_3 = 3;
                    }
                    else {
                        entry_3 = 5;
                    }
                    if (0x20 < (int)person_6) {
                        person_6 = 0x1c;
                    }
                    next_contract_5->person = (unsigned char)person_6;
                    next_contract_5->races = (unsigned char)entry_3;
                    switch(contract_m) {
                    case 0:
                        next_contract_5->salary = (designers[person_6].salary * 0x69) / 100;
                        next_contract_5->race_bonus = designers[person_6].race_bonus;
                        next_contract_5->championship_bonus = designers[person_6].championship_bonus;
                        next_contract_5->age = designers[person_6].age;
                        next_contract_5->ability = designers[person_6].ability;
                        strcpy(next_contract_5->name,
                            &designer_names + designers[person_6].id * 0x14);
                        break;
                    case 1:
                        next_contract_5->salary = (engineers[person_6].salary * 0x69) / 100;
                        next_contract_5->race_bonus = engineers[person_6].race_bonus;
                        next_contract_5->championship_bonus = engineers[person_6].championship_bonus;
                        next_contract_5->age = engineers[person_6].age;
                        next_contract_5->ability = engineers[person_6].ability;
                        strcpy(next_contract_5->name,
                            &engineer_names + engineers[person_6].id * 0x14);
                        break;
                    case 2:
                        next_contract_5->salary = (mechanics[person_6].salary * 0x69) / 100;
                        next_contract_5->race_bonus = mechanics[person_6].race_bonus;
                        next_contract_5->championship_bonus = mechanics[person_6].championship_bonus;
                        next_contract_5->age = mechanics[person_6].age;
                        next_contract_5->ability = mechanics[person_6].ability;
                        strcpy(next_contract_5->name,
                            &mechanic_names + mechanics[person_6].id * 0x14);
                        break;
                    case 3:
                        next_contract_5->salary = (commercial_managers[person_6].salary * 0x69) / 100;
                        next_contract_5->race_bonus = commercial_managers[person_6].race_bonus;
                        next_contract_5->championship_bonus = commercial_managers[person_6].championship_bonus;
                        next_contract_5->age = commercial_managers[person_6].age;
                        next_contract_5->ability = commercial_managers[person_6].ability;
                        strcpy(next_contract_5->name,
                            &commercial_manager_names + commercial_managers[person_6].id * 0x14);
                    default:
                        break;
                    }
                }
            }
        }
    }
    for (n = 0; n < 0x4e; n = n + 1) {
        drivers_by_seat[n] = 0xffffffff;
    }
    other_driver_2 = 0;
    for (n = 0; n < 0xd; n = n + 1) {
        team_n = teams_in_order[n];
        drivers_by_seat[other_driver_2] = find_driver(team_n, 0) - 1;
        other_driver_2 = other_driver_2 + 1;
        drivers_by_seat[other_driver_2] = find_driver(team_n, 1) - 1;
        other_driver_2 = other_driver_2 + 1;
    }
    for (n = 0; n < 0xd; n = n + 1) {
        team_n = teams_in_order[n];
        drivers_by_seat[other_driver_2] = find_driver(team_n, 2) - 1;
        other_driver_2 = other_driver_2 + 1;
    }
    for (n = 0; n < 0x4e; n = n + 1) {
        if ((int)drivers_by_seat[n] < 0) continue;
        {
            team_n = (unsigned int)drivers[drivers_by_seat[n]].team;
            if (teams[team_n].control == 0)
            {
                other_driver_2 = drivers_by_seat[n];
                if ((((int)other_driver_2 >= 0) && (driver_has_next_contract(other_driver_2) == 0)) &&
                    (((race_index == 0xd || ((rand() * 2) / 0x7fff == 0)) ||
                    (drivers[other_driver_2].contract_races_left < 4)))) {
                    if ((rand() * 2) / 0x7fff == 0) {
                        this_driver = other_driver_2;
                    }
                    else {
                        while ((driver_has_next_contract(the_best_drivers[count_3]) == 1 ||
                            (teams[(unsigned int)drivers[the_best_drivers[count_3]].team].last_position + 3 <=
                            (int)teams[team_n].last_position))) {
                            count_3 = count_3 + 1;
                            if (count_3 >= 0x4e) {
                                count_3 = 0;
                            }
                        }
                        this_driver = the_best_drivers[count_3];
                    }
                    entry_3 = (rand() * 5) / 0x7fff;
                    if (entry_3 < 3) {
                        entry_3 = 0x10;
                    }
                    else {
                        entry_3 = 0x20;
                    }
                    next_contract_5 = next_contract(team_n, drivers[other_driver_2].seat);
                    next_contract_5->person = (unsigned char)this_driver;
                    next_contract_5->salary = (unsigned int)(drivers[this_driver].salary * 0x69) / 100;
                    next_contract_5->is_signed = 1;
                    next_contract_5->races = (unsigned char)entry_3;
                    next_contract_5->race_bonus = (unsigned int)(drivers[this_driver].race_bonus * 0x69) / 100;
                    next_contract_5->championship_bonus = (unsigned int)(drivers[this_driver].championship_bonus * 0x69) / 100
                        ;
                    next_contract_5->races_until_start = (unsigned short)drivers[other_driver_2].contract_races_left;
                    if (teams[(unsigned int)drivers[this_driver].team].control == 1) {
                        add_news(0x34, this_driver, drivers[this_driver].team);
                    }
                }
            }
        }
    }
}
