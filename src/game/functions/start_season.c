/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bc6b0.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define qsort qsort_hidden
#define rand rand_hidden
#include <windows.h>
#undef memset
#undef qsort
#undef rand
#include "network_state.h"
#include "sort.h"
#include "text.h"
#include "rules.h"
#include "sponsor.h"
#include "engine.h"
#include "driver.h"
#include "staff.h"
#include "team.h"

extern short race_index;
extern unsigned char season_number;
extern unsigned int marked_driver;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned char part_count[];
extern short current_year;
extern unsigned char past_winning_teams[];
extern unsigned char past_winning_drivers[];
extern unsigned char past_winning_driver_teams[];
extern unsigned char race_days[];
extern char season_day_shifts[];
extern short game_difficulty;
unsigned int set_points_in_season(int team, int season, unsigned int points);
unsigned int set_winning_team_points(int season, unsigned int points);
unsigned int set_winning_driver_points(int season, unsigned int season_points);
int pick_spare_driver(void);
int put_driver_in_seat(int driver, unsigned int team, unsigned int seat, unsigned int salary, unsigned int races, unsigned int race_bonus, unsigned int championship_bonus);
int clear_team_season(void);
int reset_morale(void);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);
int find_driver(unsigned int team, unsigned int seat);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
int book_payment(unsigned int team, int item, int amount);
int count_absent_teams(void);
unsigned int replace_removed_part(int team, int component);
int change_engine(int team, int engine);
int add_event(unsigned char kind, unsigned char team, unsigned char next);
unsigned char * newest_part(int team, int component);
int reassign_staff(void);
int show_message_to_team(int team, unsigned int handle, unsigned int text, char *text_2, unsigned int flags);
int fill_empty_seats(int team, int other_team);
int send_team_details(unsigned int target, int team);
int add_high_score(int other_team);
int add_news(unsigned int kind, unsigned int subject, unsigned int other_subject);
int share_out_fuel_suppliers(void);
unsigned int compare_unsigned();
int memset();
int qsort();
int rand();

void start_season(void)
{
    int buffer_8[14][3];
    unsigned int component_k;
    int other_team_2;
    int buffer_9[16];
    int team_7;
    int item;
    int roll_2;
    struct sort_entry order[14];
    unsigned int this_part;
    int flag_9;
    int other_driver_k;
    int person;
    unsigned int qualities[16];
    unsigned int the_drivers_team;
    int driver_2;

    qualities[0] = 0;
    qualities[1] = 0;
    qualities[2] = 1;
    qualities[3] = 1;
    qualities[4] = 2;
    qualities[5] = 2;
    qualities[6] = 3;
    qualities[7] = 3;
    qualities[8] = 4;
    qualities[9] = 4;
    qualities[10] = 5;
    qualities[11] = 6;
    qualities[12] = 6;
    qualities[13] = 7;
    qualities[14] = 8;
    qualities[15] = 9;
    for (item = 0; item < 0x4e; item = item + 1) {
        if (drivers[item].position == 0) {
            past_winning_drivers[season_number] = drivers[item].id;
            past_winning_driver_teams[season_number] =
                teams[(unsigned int)drivers[item].team].name;
            set_winning_driver_points(season_number, drivers[item].season_points);
        }
        if (((item < 0xd) && (teams[item].position == 0)) &&
            (teams[item].control != 2)) {
            past_winning_teams[season_number] = teams[item].name;
            set_winning_team_points(season_number, teams[item].points);
        }
    }
    for (team_7 = 0; team_7 < 0xe; team_7 = team_7 + 1) {
        if (teams[team_7].control == 1) {
            add_high_score(team_7);
        }
    }
    person = count_absent_teams();
    if ((2 < person) && ((rand() * 2) / 0x7fff == 0)) {
        memset(buffer_8, 0, 0xa8);
        for (team_7 = 0; team_7 < 0x4e; team_7 = team_7 + 1) {
            if (buffer_8[(unsigned int)drivers[team_7].team]
                [(unsigned int)drivers[team_7].seat] == 0) {
                buffer_8[(unsigned int)drivers[team_7].team]
                    [(unsigned int)drivers[team_7].seat] = 1;
            }
            else {
                drivers[team_7].team = 0xe;
            }
        }
        for (team_7 = 0, item = (rand() * person) / 0x7fff; team_7 < 0xd; team_7 = team_7 + 1) {
            if (teams[team_7].control == 2) {
                if (item-- == 0) {
                    break;
                }
            }
        }
        if (team_7 <= 0xd) {
            other_team_2 = team_7;
            teams[team_7].control = 0;
            add_news(0x23, team_7, 0);
            fill_empty_seats(team_7, team_7);
            teams[team_7].contracts[4].is_signed = 0;
            teams[team_7].contracts[5].is_signed = 0;
            teams[team_7].contracts[6].is_signed = 0;
            person = find_designer(team_7);
            if (person == 0xe) {
                for (person = 0; person < 0x20; person = person + 1) {
                    if ((designers[person].team == 14) ||
                        (teams[designers[person].team].control == 2)) {
                        designers[person].team = (unsigned char)team_7;
                        break;
                    }
                }
            }
            designers[person].contract_left = 2;
            designers[person].contract_length = (unsigned int)designers[person].contract_left;
            designers[person].ability = ((rand() * 2) / 0x7fff) + 1;
            designers[person].morale = 2;
            designers[person].seasons_without_team = 0;
            designers[person].last_team = (unsigned char)team_7;
            teams[team_7].contracts[0].person = 0x20;
            person = find_engineer(team_7);
            if (person == 0xe) {
                for (person = 0; person < 0x20; person = person + 1) {
                    if ((engineers[person].team == 14) ||
                        (teams[engineers[person].team].control == 2)) {
                        engineers[person].team = (unsigned char)team_7;
                        break;
                    }
                }
            }
            engineers[person].contract_left = 2;
            engineers[person].contract_length = (unsigned int)engineers[person].contract_left;
            engineers[person].ability = ((rand() * 2) / 0x7fff) + 1;
            engineers[person].morale = 2;
            engineers[person].seasons_without_team = 0;
            engineers[person].last_team = (unsigned char)team_7;
            teams[team_7].contracts[1].person = 0x20;
            person = find_mechanic(team_7);
            if (person == 0xe) {
                for (person = 0; person < 0x20; person = person + 1) {
                    if ((mechanics[person].team == 14) ||
                        (teams[mechanics[person].team].control == 2)) {
                        mechanics[person].team = (unsigned char)team_7;
                        break;
                    }
                }
            }
            mechanics[person].contract_left = 2;
            mechanics[person].contract_length = (unsigned int)mechanics[person].contract_left;
            mechanics[person].ability = ((rand() * 2) / 0x7fff) + 1;
            mechanics[person].morale = 2;
            mechanics[person].seasons_without_team = 0;
            mechanics[person].last_team = (unsigned char)team_7;
            teams[team_7].contracts[2].person = 0x20;
            person = find_commercial_manager(team_7);
            if (person == 0xe) {
                for (person = 0; person < 0x20; person = person + 1) {
                    if ((commercial_managers[person].team == 14) ||
                        (teams[commercial_managers[person].team].control == 2)) {
                        commercial_managers[person].team = (unsigned char)team_7;
                        break;
                    }
                }
            }
            commercial_managers[person].contract_left = 2;
            commercial_managers[person].contract_length = (unsigned int)commercial_managers[person].contract_left;
            commercial_managers[person].ability = ((rand() * 2) / 0x7fff) + 1;
            commercial_managers[person].morale = 2;
            commercial_managers[person].seasons_without_team = 0;
            commercial_managers[person].last_team = (unsigned char)team_7;
            teams[team_7].contracts[3].person = 0x20;
            teams[other_team_2].total_points = 0;
            teams[other_team_2].position = 0xf;
            teams[other_team_2].last_position = 0xf;
            teams[other_team_2].successive_wins = 0;
            teams[other_team_2].position = 0;
            teams[other_team_2].points = 0;
            for (person = 0; person < (int)(unsigned int)season_number; person = person + 1) {
                teams[other_team_2].history[person].position = 0xf;
                set_points_in_season(other_team_2, person, 0);
            }
        }
    }
    for (other_team_2 = 0; other_team_2 < game_difficulty * 2 + 2; other_team_2 = other_team_2 + 1) {
        driver_2 = (rand() * 0x1a) / 0x7fff;
        team_7 = (rand() * 0x1a) / 0x7fff;
        person = sponsors[driver_2].wealth;
        sponsors[driver_2].wealth =
            sponsors[team_7].wealth;
        sponsors[team_7].wealth = person;
    }
    reset_morale();
    clear_team_season();
    for (team_7 = 0; team_7 < 0xd; team_7 = team_7 + 1) {
        if (teams[team_7].control == 2) {
            continue;
        }
        {
            teams[team_7].dismissals = 0;
            person = 0;
            if (teams[team_7].position < 3) {
                person = 1;
            }
            else if (0xc < teams[team_7].position) {
                person = -1;
            }
            else {
                other_team_2 = (rand() * 7) / 0x7fff;
                if (other_team_2 == 0) {
                    person = -1;
                }
                else if (other_team_2 == 5) {
                    person = 1;
                }
            }
            if (person == 1) {
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < designers[find_designer(team_7)].ability)) {
                    --designers[find_designer(team_7)].ability;
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < mechanics[find_mechanic(team_7)].ability)) {
                    --mechanics[find_mechanic(team_7)].ability;
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < engineers[find_engineer(team_7)].ability)) {
                    --engineers[find_engineer(team_7)].ability;
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < commercial_managers[find_commercial_manager(team_7)].ability)) {
                    --commercial_managers[find_commercial_manager(team_7)].ability;
                }
            }
            else if (person == -1) {
                if ((((rand() * 2) / 0x7fff == 1) &&
                    (designers[find_designer(team_7)].ability < 9)) ||
                    (0x3b < designers[find_designer(team_7)].age)) {
                    ++designers[find_designer(team_7)].ability;
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    (mechanics[find_mechanic(team_7)].ability < 9)) ||
                    (0x3b < mechanics[find_mechanic(team_7)].age)) {
                    ++mechanics[find_mechanic(team_7)].ability;
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    (engineers[find_engineer(team_7)].ability < 9)) ||
                    (0x3b < engineers[find_engineer(team_7)].age)) {
                    ++engineers[find_engineer(team_7)].ability;
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    (commercial_managers[find_commercial_manager(team_7)].ability < 9)) ||
                    (0x3b < commercial_managers[find_commercial_manager(team_7)].age)) {
                    ++commercial_managers[find_commercial_manager(team_7)].ability;
                }
            }
            if ((designers[find_designer(team_7)].ability < 9) &&
                (0x3b < designers[find_designer(team_7)].age)) {
                ++designers[find_designer(team_7)].ability;
            }
            if ((mechanics[find_mechanic(team_7)].ability < 9) &&
                (0x3b < mechanics[find_mechanic(team_7)].age)) {
                ++mechanics[find_mechanic(team_7)].ability;
            }
            if ((engineers[find_engineer(team_7)].ability < 9) &&
                (0x3b < engineers[find_engineer(team_7)].age)) {
                ++engineers[find_engineer(team_7)].ability;
            }
            if ((commercial_managers[find_commercial_manager(team_7)].ability < 9) &&
                (0x3b < commercial_managers[find_commercial_manager(team_7)].age)) {
                ++commercial_managers[find_commercial_manager(team_7)].ability;
            }
            teams[team_7].quality = teams[team_7].quality * '\n';
            teams[team_7].quality = teams[team_7].quality + '\n';
            if (teams[team_7].control == 2) {
                teams[team_7].quality = teams[team_7].quality + '2';
            }
            else {
                if (teams[team_7].position < teams[team_7].last_position) {
                    teams[team_7].quality = teams[team_7].quality - 5;
                }
                else if (teams[team_7].last_position < teams[team_7].position)
                {
                    teams[team_7].quality = teams[team_7].quality + 5;
                }
                if (teams[team_7].position == 0) {
                    teams[team_7].quality = teams[team_7].quality - 5;
                }
            }
            if (teams[team_7].position == 0) {
                book_payment(team_7, 0xb, designers[find_designer(team_7)].championship_bonus);
                book_payment(team_7, 0xc, engineers[find_engineer(team_7)].championship_bonus);
                book_payment(team_7, 0xd, mechanics[find_mechanic(team_7)].championship_bonus);
                book_payment(team_7, 0xe, drivers[find_driver(team_7, 0) - 1].championship_bonus);
                book_payment(team_7, 0xe, drivers[find_driver(team_7, 1) - 1].championship_bonus);
                other_driver_k = find_driver(team_7, 2);
                if (other_driver_k != 0) {
                    book_payment(team_7, 0xe, drivers[other_driver_k - 1].championship_bonus);
                }
            }
            teams[team_7].total_points =
                (teams[team_7].total_points & 0xffff) +
                teams[team_7].points;
            teams[team_7].last_position = teams[team_7].position;
            teams[team_7].successive_wins = 0;
            teams[team_7].position = 0;
            teams[team_7].points = 0;
            person = 0;
            for (component_k = 0; (int)component_k < 0x13; component_k = component_k + 1) {
                if (replace_removed_part(team_7, component_k) == 1) {
                    person = 1;
                }
            }
            if ((((season_number != 9) || (race_index != 0)) && (person != 0)) &&
                (teams[team_7].control == 1)) {
                show_message_to_team(team_7, main_window, load_text(0x1e8c), load_title(0x1e8d), 0);
            }
            for (component_k = 0; (int)component_k < 0x13; component_k = component_k + 1) {
                this_part = newest_part(team_7, component_k);
                for (other_team_2 = 0; other_team_2 < 3; other_team_2 = other_team_2 + 1) {
                    person = fitted_part(team_7, other_team_2, component_k, 0, 2);
                    if ((unsigned char)part_count[component_k] - 1 == person) {
                        fitted_part(team_7, other_team_2, component_k, this_part, 1);
                    }
                }
            }
            if ((season_number != 9) || (race_index != 0)) {
                if (teams[team_7].control == 1) {
                    add_event(0x22, team_7, 1, 0xffffffff);
                    if (network.mode != 0) {
                        if (network.player == 0) {
                            if (0 < team_7) {
                                send_team_details(team_7, team_7);
                            }
                        }
                    }
                }
            }
        }
    }
    reassign_staff();
    for (team_7 = 0; team_7 < 0xd; team_7 = team_7 + 1) {
        order[team_7].item = (unsigned char)team_7;
        order[team_7].score = (unsigned int)teams[team_7].quality;
    }
    qsort(order, 0xd, 6, (void *)compare_unsigned);
    for (team_7 = 0; team_7 < 0xd; team_7 = team_7 + 1) {
        teams[(unsigned int)order[team_7].item].quality = (char)qualities[team_7];
    }
    for (other_driver_k = 0; other_driver_k < 0x4e; other_driver_k = other_driver_k + 1) {
        if (((rand() << 2) / 0x7fff == 0) && (drivers[other_driver_k].stamina < 4)) {
            ++drivers[other_driver_k].stamina;
        }
        if ((drivers[other_driver_k].season_points != 0) &&
            (drivers[other_driver_k].quickness < 4)) {
            ++drivers[other_driver_k].quickness;
        }
        if (drivers[other_driver_k].seat == 0) {
            person = find_driver(drivers[other_driver_k].team, 1) - 1;
            if (((person >= 0) &&
                ((drivers[person].quickness) < drivers[other_driver_k].quickness)) &&
                (drivers[person].quickness < 4)) {
                ++drivers[person].quickness;
            }
        }
        if (drivers[other_driver_k].season_races >= 0xd) {
            if (drivers[other_driver_k].experience < 4) {
                ++drivers[other_driver_k].experience;
            }
            else {
                roll_2 = 0;
                flag_9 = 0;
                person = 0;
                do {
                    roll_2 = (rand() * 0xc) / 0x7fff;
                    if ((char)(&drivers[other_driver_k].character)[roll_2] < 4) {
                        ++(&drivers[other_driver_k].character)[roll_2];

                        flag_9 = 1;
                    }
                    else {
                        if (person++ >= 0x14) {
                            flag_9 = 1;
                        }
                    }
                } while (flag_9 == 0);
            }
        }
        if (drivers[other_driver_k].quickness * 2 + 0x1e <
            (int)(unsigned int)drivers[other_driver_k].age) {
            if (0 < drivers[other_driver_k].quickness) {
                --drivers[other_driver_k].quickness;
            }
            else {
                the_drivers_team = (unsigned int)drivers[other_driver_k].team;
                person = find_driver(the_drivers_team, 2);
                if (person != 0) {
                    person = person - 1;
                    component_k = (unsigned int)drivers[other_driver_k].seat;
                    drivers[other_driver_k].team = 0xe;
                    if (component_k == 0) {
                        driver_2 = find_driver(the_drivers_team, 1) - 1;
                        drivers[driver_2].seat = 0;
                        drivers[person].seat = 1;
                    }
                    else if (component_k == 1) {
                        drivers[person].seat = 1;
                    }
                    if (teams[the_drivers_team].control == 0) {
                        pick_spare_driver();
                        marked_driver = marked_driver + 0x4e;
                        put_driver_in_seat(0x4e, the_drivers_team, 2,
                            55000 - (unsigned int)teams[the_drivers_team].quality * 2000,
                            (unsigned int)rules.races_in_season, 500, 5000);
                    }
                    drivers[other_driver_k].retired = 1;
                    add_news(0x1f, other_driver_k, 0);
                }
            }
            if (0 < drivers[other_driver_k].reliability) {
                --drivers[other_driver_k].reliability;
            }
            if (0 < drivers[other_driver_k].wet_weather) {
                --drivers[other_driver_k].wet_weather;
            }
            if (0 < drivers[other_driver_k].luck) {
                --drivers[other_driver_k].luck;
            }
            if (0 < drivers[other_driver_k].stamina) {
                --drivers[other_driver_k].stamina;
            }
        }
        drivers[other_driver_k].last_position = drivers[other_driver_k].position;
        drivers[other_driver_k].season_wins = 0;
        drivers[other_driver_k].position = 0;
        drivers[other_driver_k].last_season_points =
            drivers[other_driver_k].season_points;
        drivers[other_driver_k].season_points = 0;
        ++drivers[other_driver_k].age;
        drivers[other_driver_k].season_poles = 0;
        drivers[other_driver_k].last_season_races = drivers[other_driver_k].season_races;
        drivers[other_driver_k].season_races = 0;
    }
    for (team_7 = 0; team_7 < 0x20; team_7 = team_7 + 1) {
        ++designers[team_7].age;
        ++mechanics[team_7].age;
        ++engineers[team_7].age;
        ++commercial_managers[team_7].age;
    }
    other_team_2 = ((int)current_year & 3U) * 0xc;
    for (team_7 = 0; team_7 < (int)(unsigned int)rules.races_in_season; team_7 = team_7 + 1) {
        race_days[team_7] = race_days[team_7] + season_day_shifts[other_team_2];
        other_team_2 = other_team_2 + 1;
    }
    if ((rand() * 10) / 0x7fff < 8) {
        share_out_fuel_suppliers();
    }
    memset(buffer_9, 0, 0x40);
    for (team_7 = 0; team_7 < 0xd; team_7 = team_7 + 1) {
        if (buffer_9[teams[team_7].engine] == 0) {
            ++engines[(unsigned int)teams[team_7].engine].age;

            buffer_9[teams[team_7].engine] = 1;
        }
    }
    for (team_7 = 0; team_7 < 0xd; team_7 = team_7 + 1) {
        if (teams[team_7].engine_seasons <= 0) {
            if (teams[team_7].engine_races_left < 0x10) {
                change_engine(team_7, teams[team_7].engine_races_left);
            }
            else if (teams[team_7].control == 0) {
                if ((rand() * 10) / 0x7fff == 0) {
                    change_engine(team_7, teams[team_7].quality);
                }
                else {
                    change_engine(team_7, teams[team_7].engine);
                }
            }
        }
    }
    for (team_7 = 0; team_7 < 0x20; team_7 = team_7 + 1) {
        if (designers[team_7].team == '\r') {
            ++designers[team_7].seasons_without_team;
        }
        if (engineers[team_7].team == '\r') {
            ++engineers[team_7].seasons_without_team;
        }
        if (mechanics[team_7].team == '\r') {
            ++mechanics[team_7].seasons_without_team;
        }
        if (commercial_managers[team_7].team == '\r') {
            ++commercial_managers[team_7].seasons_without_team;
        }
    }
    if (race_index == 0) {
        for (team_7 = 0; team_7 < 0xd; team_7 = team_7 + 1) {
            if (teams[team_7].control == 1) {
                add_news(0x22, team_7, 0);
            }
        }
    }
    ++season_number;
    ++current_year;
}
