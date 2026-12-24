/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00419950.
//
// (driver + 0) adds no code. The exact code loads driver before team; no order of the declarations, sign of the
// parameters or pointer spelling does that without the mark.

#include "engine.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int sponsor_order[];
extern short player_team;
extern int find_largest_bonuses();
extern int contract_is_signed();
extern int contract_races_to_come();

int driver_reply(int team, int driver, int salary, int races, int race_bonus, int championship_bonus_2, int role)
{
    int chance;
    int this_position;
    int the_race_bonus;
    int championship_bonus;
    int races_left;
    int this_morale;
    int wanted_salary;
    int the_team;
    int contract_races_left_2;
    int salary_p;
    unsigned char *driver_talks_n;

    if (contract_is_signed(team, role) != 0 && (races_left = contract_races_to_come(player_team, role)) != 0 && races_left < races) {
        return 0x4b;
    }
    driver_talks_n = &teams[team].driver_talks[(driver + 0)];
    salary_p = drivers[driver].salary;
    contract_races_left_2 = drivers[driver].contract_races_left;
    the_team = drivers[driver].team;
    the_race_bonus = drivers[driver].race_bonus;
    championship_bonus = drivers[driver].championship_bonus;
    this_morale = teams[the_team].morale;
    if (*driver_talks_n >= 5) {
        if (the_team == team && contract_races_left_2 == 0) {
            return 0x47;
        }
        else {
            return -1;
        }
    }
    (*driver_talks_n)++;
    if (drivers[driver].pays_to_drive != 0) {
        if (drivers[driver].asking_price * 0xb / 0xa < salary) {
            return 0x12;
        }
        else {
            return 0;
        }
    }
    if (races > 0x30) {
        return 0x10;
    }
    if (the_team == team) {
        if (salary_p < salary) {
            chance = (teams[the_team].position - teams[the_team].last_position) + 1;
            if (chance > 0 && (chance * 5 + 0x64) * salary_p / 0x64 > salary) {
                return 2;
            }
            if (contract_races_left_2 > races) {
                return 0xd;
            }
            if (contract_races_left_2 < races) {
                wanted_salary = salary_p + salary_p * 5 / 0x64;
                wanted_salary += (races >> 4) * salary_p * 5 / 0x64;
                if (salary < wanted_salary) {
                    return 9;
                }
            }
            if (the_race_bonus > race_bonus) {
                return 6;
            }
            if (championship_bonus > championship_bonus_2) {
                return 6;
            }
            return 0;
        }
        else {
            if (drivers[driver].team == the_team) {
                if (salary_p > salary) {
                    if (salary * 0x64 / 0x5a >= salary_p) {
                        return 9;
                    }
                    if (salary * 0x64 / 0x4b >= salary_p) {
                        return 0xa;
                    }
                    if (this_morale < 2) {
                        return 0xb;
                    }
                }
                else {
                    if (salary_p == salary) {
                        return 0xe;
                    }
                }
            }
            else {
                if (salary * 0x64 / 0x5a >= salary_p) {
                    return 2;
                }
                if (salary * 0x64 / 0x4b >= salary_p) {
                    return 3;
                }
                if (this_morale < 2) {
                    return 4;
                }
            }
            return 1;
        }
    }
    if ((0x78 - (5 - drivers[driver].character) * 5) * salary_p / 0x64 > salary) {
        return 1;
    }
    if ((0x6e - (5 - drivers[driver].ambition) * 2) * salary_p / 0x64 > salary) {
        return 1;
    }
    if (races < 0x10 && drivers[driver].fame > 0x10) {
        return 5;
    }
    switch (this_morale) {
    case 0:
        chance = 0x32;
        break;
    case 1:
        chance = 0x64;
        break;
    case 2:
        chance = 0x69;
        break;
    case 3:
        chance = 0x6e;
        break;
    case 4:
        chance = 0x7d;
        break;
    }
    if (drivers[driver].seat == 2) {
        chance -= 5;
    }
    if (teams[the_team].position < teams[team].position) {
        this_position = teams[team].position - teams[the_team].position;
        chance += this_position * 0xa;
        if (teams[team].position - teams[the_team].position >= 7 - drivers[driver].ambition) {
            return 0x11;
        }
    }
    this_position = chance > 0 ? chance : 0;
    if (teams[team].home_circuit == drivers[driver].country) {
        chance -= 5;
    }
    if (engines[teams[team].engine].country == drivers[driver].country) {
        chance -= 5;
    }
    chance = chance > 0 ? chance : 0;
    if (salary_p * chance / 0x64 > salary && this_morale > 2) {
        return 9;
    }
    if (salary_p * this_position / 0x64 > salary) {
        return 3;
    }
    if (this_morale > 2 && races < 0x10) {
        if (teams[the_team].position < teams[team].position && races < 0x1f) {
            return 0xd;
        }
        else {
            return 0xc;
        }
    }
    if (teams[the_team].position < 3 && the_race_bonus > race_bonus && championship_bonus > championship_bonus_2) {
        find_largest_bonuses();
        if (sponsor_order[0] * 0x4b / 0x64 > race_bonus || sponsor_order[1] * 0x4b / 0x64 > championship_bonus_2) {
            return 6;
        }
    }
    if (drivers[driver].team >= 0xd) {
    }
    else {
        if ((teams[drivers[driver].team].control == 1 || teams[drivers[driver].team].control == 0) && drivers[driver].seat < 2 && role == 2) {
            return 7;
        }
    }
    if (role == 1 && drivers[driver].seat == 0 && teams[the_team].position < teams[team].position) {
        return 8;
    }
    if (teams[player_team].dismissals > 5) {
        return 0xf;
    }
    return 0;
}
