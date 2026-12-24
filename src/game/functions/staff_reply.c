/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00423180.
//
// (salary_4 + 0) adds no code. The exact code loads salary_2 first, as it does beside a member of a structure, but
// the slots of the neighbouring locals are too far apart for one. Unsigned salaries give other jumps.

#include "team.h"
#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern char staff_kind;
extern short player_team;
extern int page_choice_2;
extern int sponsor_order[];
extern int count_assistants();
extern int find_salary_ranges();

int staff_reply(int team, int role, int person, int salary_2, int races, int race_bonus_2, int championship_bonus_2)
{
    int ability_2;
    int the_contract_left;
    unsigned char *the_staff_talks;
    int worth_j;
    int the_championship_bonus;
    int salary_4;
    int this_morale;
    int the_team;
    int the_age;
    int the_race_bonus;

    find_salary_ranges();
    switch (role) {
    case 4:
        the_staff_talks = &teams[team].staff_talks[0][person];
        salary_4 = designers[person].salary;
        the_contract_left = designers[person].contract_left;
        the_team = designers[person].team;
        the_race_bonus = designers[person].race_bonus;
        the_championship_bonus = designers[person].championship_bonus;
        this_morale = designers[person].morale;
        ability_2 = designers[person].ability;
        the_age = designers[person].age;
        break;
    case 5:
        the_staff_talks = &teams[team].staff_talks[2][person];
        salary_4 = engineers[person].salary;
        the_contract_left = engineers[person].contract_left;
        the_team = engineers[person].team;
        the_race_bonus = engineers[person].race_bonus;
        the_championship_bonus = engineers[person].championship_bonus;
        this_morale = engineers[person].morale;
        ability_2 = engineers[person].ability;
        the_age = engineers[person].age;
        break;
    case 6:
        the_staff_talks = &teams[team].staff_talks[1][person];
        salary_4 = mechanics[person].salary;
        the_contract_left = mechanics[person].contract_left;
        the_team = mechanics[person].team;
        the_race_bonus = mechanics[person].race_bonus;
        the_championship_bonus = mechanics[person].championship_bonus;
        this_morale = mechanics[person].morale;
        ability_2 = mechanics[person].ability;
        the_age = mechanics[person].age;
        break;
    case 7:
        the_staff_talks = &teams[team].staff_talks[3][person];
        salary_4 = commercial_managers[person].salary;
        the_contract_left = commercial_managers[person].contract_left;
        the_team = commercial_managers[person].team;
        the_race_bonus = commercial_managers[person].race_bonus;
        the_championship_bonus = commercial_managers[person].championship_bonus;
        this_morale = commercial_managers[person].morale;
        ability_2 = commercial_managers[person].ability;
        the_age = commercial_managers[person].age;
        break;
    }
    if (*the_staff_talks >= 3) {
        if (team == the_team && the_contract_left == 0) {
            return 0x47;
        }
        else {
            return -1;
        }
    }
    if (*the_staff_talks >= 2) {
        page_choice_2 = 1;
    }
    else {
        page_choice_2 = 0;
    }
    (*the_staff_talks)++;
    if (races > 5) {
        return 0xe;
    }
    if (team == the_team) {
        if ((salary_4 + 0) < salary_2) {
            staff_kind = (char)role;
            find_salary_ranges();
            worth_j = sponsor_order[32] >> 2;
            worth_j = (teams[the_team].position >> 2) * worth_j;
            worth_j = worth_j / 0x20;
            worth_j += sponsor_order[30];
            if (salary_2 < worth_j) {
                return 7;
            }
            worth_j = (teams[the_team].position - teams[the_team].last_position) + 1;
            if (worth_j > 0 && (worth_j * 5 + 0x64) * salary_4 / 0x64 > salary_2) {
                return 1;
            }
            return 0;
        }
        return 7;
    }
    if ((salary_4 + 0) > salary_2) {
        if (salary_2 * 0x64 / 0x5a >= salary_4) {
            return 7;
        }
        if (salary_2 * 0x64 / 0x4b >= salary_4) {
            return 8;
        }
        if (this_morale < 2) {
            return 9;
        }
        return 1;
    }
    if (team == the_team) {
        if (races < 1) {
            return 0xa;
        }
        if (race_bonus_2 < the_race_bonus || championship_bonus_2 < the_championship_bonus) {
            return 5;
        }
    }
    if (races < 1) {
        return 2;
    }
    switch (this_morale) {
    case 0:
        worth_j = 0x32;
        break;
    case 1:
        worth_j = 0x64;
        break;
    case 2:
        worth_j = 0x66;
        break;
    case 3:
        worth_j = 0x69;
        break;
    case 4:
        worth_j = 0x6e;
        break;
    }
    if (team == 0xd) {
        worth_j = ability_2 * 0x14 + 0x14;
    }
    worth_j += (teams[the_team].position - teams[team].position) * 0xa;
    worth_j = worth_j > 1 ? worth_j : 1;
    if (salary_4 * worth_j / 0x64 >= salary_2) {
        if (this_morale >= 2) {
            return 8;
        }
        if (this_morale > 1 && count_assistants(the_team, role) >= count_assistants(team, role)) {
            return 6;
        }
    }
    if (teams[team].position - teams[the_team].position > 5) {
        return 4;
    }
    if (this_morale > 2) {
        worth_j = 2;
        if (teams[the_team].position < teams[team].position) {
            worth_j = 3;
        }
        if (races < worth_j) {
            return 3;
        }
    }
    if (teams[the_team].position < 3) {
        staff_kind = (char)role;
        find_salary_ranges();
        if (role == 7) {
            if (race_bonus_2 > 9) {
            }
            else {
                if ((unsigned int)((unsigned int)(teams[the_team].sponsor_income * race_bonus_2) / 0x64) < sponsor_order[34] * 0x4b / 0x64) {
                    return 5;
                }
            }
        }
        else {
            if (sponsor_order[34] * 0x4b / 0x64 > race_bonus_2 || sponsor_order[40] * 0x4b / 0x64 > championship_bonus_2) {
                return 5;
            }
        }
    }
    if (staff_kind == 7) {
    }
    else {
        if (race_bonus_2 < the_race_bonus || championship_bonus_2 < the_championship_bonus) {
            return 5;
        }
    }
    if (teams[player_team].dismissals > 5) {
        return 0xc;
    }
    if (the_age >= 0x41) {
        return 0xd;
    }
    return 0;
}
