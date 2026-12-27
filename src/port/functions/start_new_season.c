/* Replaces src/game/functions/start_new_season.c.
 *
 * Changed: the original reads the local variable other_seat before it has a value. It starts as 3 here, the value
 * it has for every team after the first. The original probably meant seat 0.
 * With the option modern_career, the career keeps the season (src/port/career.c) before it is cleared.
 */
#include "network_state.h"
#include "driver.h"
#include "team.h"
#include "../career.h"

extern unsigned char season_number;
int roll_new_driver_ratings(void);
int clear_team_season(void);
int find_driver(unsigned int team, unsigned int seat);
int reset_insurance(void);
int start_season(void);
int renew_computer_teams(void);
int give_computer_teams_sponsors(void);
int add_event();
int send_event();
int roll_haggles(void);
int rand();

void start_new_season(void)
{
    int roll;
    int leadership_9;
    int a;
    int team;
    int driver_2;
    int driver_a;
    int other_seat = 3;

    career_close_season();

    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control == 1) &&
            (((teams[team].cash <= 0 || (season_number == '\n')) ||
            ((season_number == 2 && (teams[0].scenario != 0)))))) {
            teams[team].control = 5;
        }
    }
    for (team = 0; team < 0x4e; team = team + 1) {
        if (drivers[team].pays_to_drive == 1) {
            driver_2 = (rand() * 3) / 0x7fff;
            switch (driver_2) {
            case 1:
                if (500000 < drivers[team].asking_price) {
                    drivers[team].asking_price =
                        drivers[team].asking_price - 500000;
                }
                break;
            case 2:
                if (drivers[team].asking_price < 3500000) {
                    drivers[team].asking_price =
                        drivers[team].asking_price + 500000;
                }
                break;
            }
        }
    }
    for (team = 0; team < 0x4e; team = team + 1) {
        if (drivers[team].pays_to_drive == 1) {
            driver_2 = (rand() * 3) / 0x7fff;
            switch (driver_2) {
            case 1:
                if (500000 < drivers[team].asking_price) {
                    drivers[team].asking_price =
                        drivers[team].asking_price - 500000;
                }
                break;
            case 2:
                if (drivers[team].asking_price < 3500000) {
                    drivers[team].asking_price =
                        drivers[team].asking_price + 5000000;
                }
                break;
            }
        }
    }
    add_event(0x26, 0, 1, 1, 0xffffffff);
    if ((network.mode != 0) && (network.player == 0)) {
        for (team = 1; team < network.players; team = team + 1) {
            if (teams[team].control == 1) {
                send_event(0x26, team, 1, 1, 0xffffffff);
            }
        }
    }
    roll_haggles();
    start_season();
    clear_team_season();
    roll_new_driver_ratings();
    renew_computer_teams();
    reset_insurance();
    give_computer_teams_sponsors();
    for (team = 0; team < 0xd; team = team + 1) {
        driver_a = find_driver(team, other_seat);
        leadership_9 = (int)drivers[driver_a].leadership;
        for (other_seat = 1; other_seat < 3; other_seat = other_seat + 1) {
            driver_2 = find_driver(team, other_seat);
            if (driver_2-- != 0) {
                for (a = 0; a < leadership_9; a = a + 1) {
                    roll = (rand() * 0xc) / 0x7fff;
                    if ((char)(&drivers[driver_2].character)[roll] < 4) {
                        ++(&drivers[driver_2].character)[roll];
                    }
                }
            }
        }
    }
    for (team = 0; team < 0xd; team = team + 1) {
        if ((teams[team].control == 1) &&
            (teams[team].facility_state[5] == 2)) {
            teams[team].chassis_test_laps =
                teams[team].chassis_test_laps + 100;
            teams[team].engine_test_laps =
                teams[team].engine_test_laps + 0x3c;
        }
    }
    add_event(9, 0, 1, 1, 0xffffffff);
    if ((network.mode != 0) && (network.player == 0)) {
        for (team = 1; team < network.players; team = team + 1) {
            if (teams[team].control == 1) {
                send_event(9, team, 1, 1, 0xffffffff);
            }
        }
    }
}
