/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043c3a0.

#include "driver.h"
#include "sponsor.h"
#include "team.h"

extern unsigned short mail_count[];
extern unsigned char game_difficulty;
extern int zone_class[];
int load_team_logo(void);
int reset_sponsors(void);
int set_up_player_teams(void);
int find_driver(unsigned int team, unsigned int seat);
int move_players_first(void);
int set_computer_tyres(void);
int set_computer_fuel(void);
int set_computer_spares(void);
int set_computer_security(void);
int reset_insurance(void);
int share_out_fuel_suppliers(void);
int rand();

void set_up_new_game(void)
{
    int result_2;
    int the_values[11];
    int the_countdown;
    int team;

    team = 0;
    the_values[0] = 10;
    the_values[1] = 10;
    the_values[2] = 7;
    the_values[3] = 7;
    the_values[4] = 4;
    the_values[5] = 4;
    the_values[6] = 2;
    the_values[7] = 2;
    the_values[8] = 1;
    the_values[9] = 1;
    if (teams[team].scenario == 1) {
        teams[0].control = 0;
        teams[3].control = 1;
    }
    else if (teams[team].scenario == 3) {
        teams[0].control = 0;
        teams[8].control = 1;
        result_2 = find_driver(8, 0);
        if (result_2 != 0) {
            result_2 = result_2 - 1;
            for (the_values[10] = 0; the_values[10] < 5; the_values[10] = the_values[10] + 1) {
                ((unsigned char *)&drivers[result_2].character)[the_values[10]] = 4;
            }
        }
        result_2 = find_driver(8, 1);
        if (result_2 != 0) {
            result_2 = result_2 - 1;
            for (the_values[10] = 0; the_values[10] < 5; the_values[10] = the_values[10] + 1) {
                ((unsigned char *)&drivers[result_2].character)[the_values[10]] = 4;
            }
        }
    }
    else if (teams[team].scenario == 4) {
        teams[0].control = 0;
        teams[5].control = 1;
        teams[5].engine = 0;
        teams[5].engine_races_left = teams[1].engine;
        teams[5].unread_006 = 0x10;
        teams[5].engine_seasons = 3;
    }
    else if (teams[team].scenario == 5) {
        teams[0].control = 0;
        teams[10].control = 1;
        teams[10].engine = 0;
        teams[10].engine_races_left = teams[10].engine;
        teams[10].unread_006 = 0x10;
        teams[10].engine_seasons = 3;
    }
    move_players_first();
    reset_sponsors();
    if (teams[team].scenario != 0) {
        teams[team].difficulty = game_difficulty;
    }
    for (; team < 0xd; team = team + 1) {
        mail_count[team] = 0;
        if (teams[team].difficulty == 0) {
            teams[team].cash = 20000000;
        }
        else {
            teams[team].cash =
                the_values[teams[team].quality] * 1000000;
            teams[team].cash =
                (100 - (unsigned int)teams[team].difficulty * 10) *
                teams[team].cash;
            teams[team].cash =
                teams[team].cash / 100;
        }
        teams[team].quarter_opening_cash = teams[team].cash >> 2;
        teams[team].cash_last_race =
            teams[team].cash;
        teams[team].cash_last_season =
            teams[team].cash;
        teams[team].loan_rate = 10;
        if (teams[team].control == 1) {
            teams[team].security_adviser = 5;
            teams[team].parts_renewal = 10;
            teams[team].parts_supplier = 4;
        }
    }
    if (teams[0].scenario == 1) {
        teams[0].cash = 20000000;
    }
    else if (teams[0].scenario == 5) {
        teams[0].cash = 50000000;
    }
    else if (teams[0].scenario == 2) {
        for (team = 0; team < 9; team = team + 1) {
            teams[0].line_progress[team] = 10;
        }
    }
    if (teams[0].scenario == 1) {
        the_countdown = -1;
        do {
            the_countdown = the_countdown + 1;
        } while (sponsors[the_countdown].wealth != 0);
        teams[0].sponsor_interest[the_countdown] = 31000;
        for (team = 0; team < 0x1e; team = team + 1) {
            if (zone_class[team] == 0) {
                teams[0].sponsor[team] = (unsigned char)the_countdown;
                teams[0].sponsor_value[team] = 1000000;
                teams[0].sponsor_races_left[team] = 0x11;
                teams[0].sponsor_races[team] = 0x11;
                teams[0].sponsor_is_one_off[team] = 0;
            }
        }
    }
    load_team_logo();
    share_out_fuel_suppliers();
    set_up_player_teams();
    set_computer_tyres();
    set_computer_fuel();
    set_computer_spares();
    set_computer_security();
    reset_insurance();
    the_countdown = (rand() * 3) / 0x7fff;
    for (team = 0; team < 0x1a; team++) {
        if ((sponsors[team].wealth == 4) && (the_countdown-- == 0)) {
            for (the_countdown = 0; the_countdown < 0xe; the_countdown++) {
                if (teams[the_countdown].control == 1) {
                    teams[the_countdown].sponsor_interest[team] = 1;
                }
            }
            return;
        }
    }
}
