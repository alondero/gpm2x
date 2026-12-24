/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c5be0.

#include "sort.h"
#include "rules.h"
#include "result.h"

extern char compare_unsigned[];
extern unsigned char raced_track;
extern unsigned char car_was_punished[];
extern char finished_track[];
extern unsigned char finished_race;
extern unsigned char pole_driver;
extern char car_incident[];
extern char driver_incidents[];
extern char team_names[];
extern short race_index;
extern short points_for_place[];
extern short points_for_fastest_lap;
extern short points_for_pole;
extern short player_team;
extern int driver_name();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int find_driver();
extern int book_payment();
extern int time_is_faster();
extern int send_mail();
extern int add_news();
extern int news_count();
extern int set_team_positions();
extern int part_can_fail();
extern int memset();
extern int qsort();
extern int rand();
extern int strcpy();

// Below the declarations, because above them it would change the operand order.
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "staff.h"
#include "team.h"
#include "track.h"

void record_race_result(void)
{
    int driver_a;
    struct sort_entry entries[3];
    int seat_index;
    int the_skill_score;
    int races_2;
    int race_j;
    int b;
    int driver_2;
    int count_7;
    int race;
    int seat_4;
    int finisher_count_2;
    int time_i;
    int time_j;
    int amount;
    int best_seconds_p;
    int laps_over_3;
    int team_2;
    int this_chosen_one;
    int driver_4;
    int best_minutes_9;
    int best_fraction_k;
    char the_buffer[16];
    int time_9;
    char unread_9;
    int finished_car_2;

    team_2 = 0;
    race_j = race_index;
    count_7 = 0;
    race_index = finished_race;
    unread_9 = (char)raced_track;
    current_track = *(struct track *)finished_track;
    memset((int)the_buffer, 0, 0xe);
    for (driver_a = 0; driver_a < 0x4e; driver_a++) {
        drivers[driver_a].latest_position = 0xff;
        drivers[driver_a].race_points[race_index] = 0;
        drivers[driver_a].result[race_index] = 0xff;
    }
    for (driver_2 = 0; driver_2 < 0x27; driver_2++) {
        race_results[driver_2].team = 0xffff;
    }
    finisher_count_2 = race_finishers.count;
    for (driver_2 = 0; driver_2 < finisher_count_2; driver_2++) {
        count_7++;
        finished_car_2 = race_finishers.rows[driver_2].car;
        driver_a = cars[finished_car_2].driver;
        race_results[driver_2].driver = race_finishers.rows[driver_2].driver;
        race_results[driver_2].team = race_finishers.rows[driver_2].team;
        race_results[driver_2].laps = race_finishers.rows[driver_2].laps;
        race_results[driver_2].time[HOURS] = race_finishers.rows[driver_2].hours;
        race_results[driver_2].time[MINUTES] = race_finishers.rows[driver_2].minutes;
        race_results[driver_2].time[SECONDS] = race_finishers.rows[driver_2].seconds;
        race_results[driver_2].time[FRACTION] = race_finishers.rows[driver_2].fraction;
        driver_incidents[driver_2] = car_incident[finished_car_2];
        drivers[driver_a].latest_position = cars[finished_car_2].position;
        drivers[driver_a].latest_points = 0;
        drivers[driver_a].races++;
        drivers[driver_a].season_races++;
        drivers[driver_a].result[race_index] = (char)driver_2;
        if (cars[finished_car_2].lap < 0) {
            drivers[driver_a].result[race_index] = 0xff;
        }
        *(char *)(the_buffer + cars[driver_2].team) = 1;
    }
    time_9 = race_results[0].time[FRACTION] + ((race_results[0].time[HOURS] * 0x3c + race_results[0].time[MINUTES]) * 0x3c + race_results[0].time[SECONDS]) * 0x3e8;
    time_i = current_track.pole_fraction + (current_track.pole_minutes * 0x3c + current_track.pole_seconds) * 0x3e8;
    for (finished_car_2 = 1; count_7 > finished_car_2; finished_car_2++) {
        if (race_results[finished_car_2].laps == current_track.laps) {
            time_j = race_results[finished_car_2].time[FRACTION] + ((race_results[finished_car_2].time[HOURS] * 0x3c + race_results[finished_car_2].time[MINUTES]) * 0x3c + race_results[finished_car_2].time[SECONDS]) * 0x3e8;
            if (time_j - time_9 > time_i) {
                laps_over_3 = (time_j - time_9) / time_i;
                race_results[finished_car_2].laps = race_results[finished_car_2].laps - laps_over_3;
            }
        }
    }
    strcpy((int)(current_track.last_winner), driver_name(race_results[0].driver));
    strcpy((int)(current_track.last_winning_team), (int)(team_names + teams[race_results[0].team].name * 0x14));
    drivers[race_results[0].driver].season_wins++;
    tracks[raced_track] = current_track;
    for (driver_2 = 0; (unsigned int)driver_2 < 0x14; driver_2++) {
        if (race_results[driver_2].team != -1) {
            driver_a = race_results[driver_2].driver;
            drivers[driver_a].race_points[race_index] = (char)points_for_place[driver_2];
            if (points_for_place[driver_2] != 0) {
                drivers[driver_a].points_finishes++;
                drivers[driver_a].season_points = drivers[driver_a].season_points + points_for_place[driver_2];
                drivers[driver_a].points = drivers[driver_a].points + points_for_place[driver_2];
                if (driver_2 < 0xd && (finished_car_2 = race_results[driver_2].team) != -1) {
                    teams[finished_car_2].points = teams[finished_car_2].points + points_for_place[driver_2];
                    for (b = 0; b < 0x1a; b++) {
                        if (teams[finished_car_2].sponsor_time[b][0] != 0) {
                            teams[finished_car_2].sponsor_interest[b] = teams[finished_car_2].sponsor_interest[b] + points_for_place[driver_2] * 0xa;
                        }
                    }
                }
            }
            drivers[driver_a].latest_points = (char)points_for_place[driver_2];
            book_payment(drivers[driver_a].team, 8, points_for_place[driver_2] * 0x2710);
        }
    }
    book_payment(drivers[pole_driver].team, 8, 0x2710);
    drivers[pole_driver].season_points = drivers[pole_driver].season_points + points_for_pole;
    drivers[driver_a].race_points[race_index] = drivers[driver_a].race_points[race_index] + points_for_pole;
    drivers[driver_a].latest_points = drivers[driver_a].latest_points + points_for_pole;
    drivers[driver_a].points = drivers[driver_a].points + points_for_pole;
    teams[drivers[pole_driver].team].points = teams[drivers[pole_driver].team].points + points_for_pole;
    for (team_2 = 0; team_2 < 0xd; team_2++) {
        if (teams[team_2].control == 1) {
            for (driver_2 = 0; driver_2 < 0xd; driver_2++) {
                if (race_results[driver_2].team == team_2) {
                    if (teams[team_2].quality < 3 && (teams[team_2].quality + 1) * 2 < driver_2) {
                        this_chosen_one = (rand() << 2) / 0x7fff;
                        switch (this_chosen_one) {
                        case 0:
                            this_chosen_one = find_designer(team_2);
                            if (designers[this_chosen_one].morale != 0) {
                                designers[this_chosen_one].morale--;
                            }
                            break;
                        case 1:
                            this_chosen_one = find_engineer(team_2);
                            if (engineers[this_chosen_one].morale != 0) {
                                engineers[this_chosen_one].morale--;
                            }
                            break;
                        case 2:
                            this_chosen_one = find_mechanic(team_2);
                            if (mechanics[this_chosen_one].morale != 0) {
                                mechanics[this_chosen_one].morale--;
                            }
                            break;
                        case 3:
                            this_chosen_one = find_commercial_manager(team_2);
                            if (commercial_managers[this_chosen_one].morale != 0) {
                                commercial_managers[this_chosen_one].morale--;
                            }
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    for (driver_2 = 0; driver_2 < 0xd; driver_2++) {
        if (race_results[0].team == driver_2) {
            teams[driver_2].successive_wins++;
            teams[driver_2].wins++;
            driver_a = race_results[0].driver;
            drivers[driver_a].wins++;
            this_chosen_one = find_designer(team_2);
            if (designers[this_chosen_one].morale < 4) {
                designers[this_chosen_one].morale++;
            }
            this_chosen_one = find_engineer(team_2);
            if (engineers[this_chosen_one].morale < 4) {
                engineers[this_chosen_one].morale++;
            }
            this_chosen_one = find_mechanic(team_2);
            if (mechanics[this_chosen_one].morale < 4) {
                mechanics[this_chosen_one].morale++;
            }
            this_chosen_one = find_commercial_manager(team_2);
            if (commercial_managers[this_chosen_one].morale < 4) {
                commercial_managers[this_chosen_one].morale++;
            }
            book_payment(driver_2, 0xb, designers[find_designer(driver_2)].race_bonus);
            book_payment(driver_2, 0xc, engineers[find_engineer(driver_2)].race_bonus);
            book_payment(driver_2, 0xd, mechanics[find_mechanic(driver_2)].race_bonus);
            book_payment(driver_2, 0xe, drivers[driver_a].race_bonus);
        }
        else {
            teams[driver_2].successive_wins = 0;
        }
    }
    teams[race_results[0].team].season_wins++;
    if (race_results[1].team != -1) {
        teams[race_results[1].team].season_seconds++;
    }
    if (race_results[2].team != -1) {
        teams[race_results[2].team].season_thirds++;
    }
    best_minutes_9 = 0x270f;
    best_seconds_p = 0x270f;
    best_fraction_k = 0x270f;
    driver_4 = -1;
    for (driver_2 = 0; driver_2 < 0x27; driver_2++) {
        if (time_is_faster(0, cars[driver_2].best_minutes, cars[driver_2].best_seconds, cars[driver_2].best_fraction, 0, best_minutes_9, best_seconds_p, best_fraction_k) != 0) {
            driver_4 = cars[driver_2].driver;
            best_minutes_9 = cars[driver_2].best_minutes;
            best_seconds_p = cars[driver_2].best_seconds;
            best_fraction_k = cars[driver_2].best_fraction;
        }
    }
    if (driver_4 == -1 || best_minutes_9 == 0x270f) {
        driver_4 = (rand() << 2) / 0x7fff;
        driver_4 = race_finishers.rows[driver_4].car;
        if (cars[driver_4].status < STATUS_NOT_RUNNING) {
            driver_4 = pole_driver;
        }
        else {
            driver_4 = cars[driver_4].driver;
        }
        strcpy((int)(current_track.lap_record_driver), driver_name(driver_4));
        current_track.lap_record_minutes = current_track.fastest_lap_minutes;
        current_track.lap_record_seconds = current_track.fastest_lap_seconds;
        current_track.lap_record_fraction = current_track.fastest_lap_fraction;
    }
    drivers[driver_4].season_points = drivers[driver_4].season_points + points_for_fastest_lap;
    teams[drivers[driver_4].team].points = teams[drivers[driver_4].team].points + points_for_fastest_lap;
    drivers[driver_4].fastest_laps++;
    drivers[driver_4].race_points[race_index] += points_for_fastest_lap;
    if (driver_4 >= 0) {
        book_payment(drivers[driver_4].team, 8, 0x1388);
    }
    for (player_team = 0; player_team < 0xd; player_team++) {
        if (teams[player_team].race_ledger[8] != 0) {
            send_mail(player_team, 0, 0xb, teams[player_team].race_ledger[8], raced_track, -1);
        }
    }
    for (player_team = 0; player_team < 0xd; player_team++) {
        for (this_chosen_one = 0; this_chosen_one < 7; this_chosen_one++) {
            if (this_chosen_one != 5) {
                teams[player_team].training_result[this_chosen_one] = 0;
            }
        }
    }
    set_team_positions();
    for (driver_2 = 0; driver_2 < 0x4e; driver_2++) {
        if (driver_2 < 0xd && teams[driver_2].control != 2) {
            if (teams[driver_2].position == 0 && (race_index == 6 || race_index == 9 || race_index == 0xe)) {
                add_news(7, driver_2, 0);
            }
            if ((race_index == 4 || race_index == 7 || race_index == 0xc) && teams[driver_2].control == 1 && teams[driver_2].last_position + 2 < teams[driver_2].position) {
                add_news(0xe, driver_2, 0);
            }
            if ((race_index == 7 || race_index == 8 || race_index == 0xd) && teams[driver_2].control == 1 && teams[driver_2].points > 0 && teams[driver_2].last_position - 2 > teams[driver_2].position) {
                add_news(0xf, driver_2, 0);
            }
            if (race_results[0].team == driver_2 && race_results[1].team == driver_2) {
                add_news(0x13, driver_2, 0);
            }
        }
        if (pole_driver == driver_2) {
            if (drivers[driver_2].result[race_index] == 0) {
                add_news(0x12, driver_2, 0);
            }
            else {
                if (drivers[driver_2].latest_points == 0) {
                    add_news(0x11, driver_2, rand() * 0xa / 0x7fff);
                }
            }
        }
        if (drivers[driver_2].result[race_index] == 1 && drivers[driver_2].wins == 0) {
            add_news(0x30, driver_2, rand() * 0xa / 0x7fff);
        }
        if (teams[drivers[driver_2].team].control == 1 && drivers[driver_2].seat == 1 && drivers[driver_2].season_points == 0 && (race_index == 6 || race_index == 0xa || race_index == 0xc)) {
            add_news(2, driver_2, rand() * 0x14 / 0x7fff);
        }
        if (teams[drivers[driver_2].team].control == 1 && drivers[driver_2].seat == 0 && drivers[driver_2].season_points == 0 && (race_index == 0xa || race_index == 0xe)) {
            add_news(0x31, driver_2, rand() * 0x14 / 0x7fff);
        }
        if (teams[drivers[driver_2].team].control == 1 && drivers[driver_2].latest_points == drivers[driver_2].points && drivers[driver_2].latest_points != 0) {
            add_news(0x32, driver_2, rand() * 0x14 / 0x7fff);
        }
        else {
            if (teams[drivers[driver_2].team].control == 1 && drivers[driver_2].latest_points == drivers[driver_2].season_points && drivers[driver_2].latest_points != 0 && race_index >= 3) {
                add_news(3, driver_2, rand() * 0x14 / 0x7fff);
            }
        }
        if (drivers[driver_2].result[race_index] == 0 && drivers[driver_2].wins == 1) {
            add_news(4, driver_2, rand() * 0x14 / 0x7fff);
        }
        else {
            if ((race_index > 2 || (driver_2 < 0xe && teams[drivers[driver_2].team].control == 1)) && drivers[driver_2].result[race_index] == 0 && drivers[driver_2].season_wins == 1) {
                add_news(0x33, driver_2, rand() * 0x14 / 0x7fff);
            }
        }
        if (race_index >= 3 && drivers[driver_2].result[(unsigned int)race_index - 2] == 0 && drivers[driver_2].result[(unsigned int)race_index - 1] == 0 && drivers[driver_2].result[race_index] == 0) {
            race = race_index;
            races_2 = 0;
            while (race >= 0 && drivers[driver_2].result[race] == 0) {
                race--;
                races_2++;
            }
            add_news(6, driver_2, races_2);
        }
        if (rules.races_in_season - 1 == race_index && drivers[driver_2].position == 0 && teams[drivers[driver_2].team].control != 2 && drivers[driver_2].seat < 2) {
            drivers[driver_2].championships++;
            teams[drivers[driver_2].team].driver_championships++;
            if (drivers[driver_2].championships == 1) {
                add_news(0xa, driver_2, 0);
            }
            else {
                add_news(9, driver_2, 0);
            }
        }
        if (drivers[driver_2].absence_races != 0) {
            this_chosen_one = drivers[driver_2].team;
            if (car_was_punished[this_chosen_one] != 0) {
                send_mail(this_chosen_one, 0, 0xa, driver_2, 0, -1);
            }
            else {
                if ((teams[drivers[driver_2].team].insurance_policy[drivers[driver_2].seat] & 2) != 0) {
                    amount = (unsigned int)drivers[driver_2].salary / drivers[driver_2].contract_races;
                    send_mail(this_chosen_one, 0, 0xa, driver_2, amount, -1);
                    book_payment(this_chosen_one, 7, amount);
                }
                else {
                    if ((teams[drivers[driver_2].team].insurance_policy[drivers[driver_2].seat] & 4) != 0 && drivers[driver_2].absence_cause == 0x64 && drivers[driver_2].absence_races == 0x64) {
                        drivers[driver_2].absence_races = 0x63;
                        amount = (unsigned int)drivers[driver_2].salary / drivers[driver_2].contract_races * drivers[driver_2].contract_races_left;
                        send_mail(this_chosen_one, 0, 0xa, driver_2, amount, -1);
                        book_payment(this_chosen_one, 7, amount);
                    }
                }
            }
            if (drivers[driver_2].absence_cause != 0x64 && --(drivers[driver_2].absence_races) <= 0) {
                drivers[driver_2].absence_cause = 0;
                team_2 = drivers[driver_2].team;
                if (teams[team_2].control == 0 && team_2 < 0xe) {
                    for (seat_index = 0; seat_index < 3; seat_index++) {
                        driver_a = find_driver(team_2, seat_index);
                        if (driver_a != 0) {
                            the_skill_score = 0xa - drivers[driver_a - 1].quickness;
                        }
                        else {
                            the_skill_score = 0;
                        }
                        entries[seat_index].item = (char)driver_a;
                        entries[seat_index].score = the_skill_score;
                    }
                    qsort(entries, 3, 6, (int)compare_unsigned);
                    for (seat_index = 0; seat_index < 3; seat_index++) {
                        if (entries[seat_index].score != 0) {
                            drivers[entries[seat_index].item - 1].seat = (char)seat_index;
                        }
                    }
                }
            }
        }
        if ((char)drivers[driver_2].latest_position == 0) {
            drivers[driver_2].morale = 4;
        }
        else {
            if ((char)drivers[driver_2].latest_position == 1) {
                drivers[driver_2].morale = drivers[driver_2].morale + 2;
            }
            else {
                if ((char)drivers[driver_2].latest_position == 2) {
                    drivers[driver_2].morale++;
                }
                else {
                    if (drivers[driver_2].latest_points != 0) {
                        drivers[driver_2].morale++;
                    }
                    else {
                        if (drivers[driver_2].latest_points != 0 && drivers[driver_2].latest_points == drivers[driver_2].season_points) {
                            drivers[driver_2].morale = 4;
                        }
                        else {
                            for (this_chosen_one = 0; this_chosen_one < 0x1e; this_chosen_one++) {
                                if (qualifying_times.rows[this_chosen_one].driver == driver_2) {
                                    switch (qualifying_times.rows[this_chosen_one].qualified) {
                                    case 1:
                                        if (drivers[driver_2].result[race_index] == 0xff) {
                                            drivers[driver_2].morale--;
                                        }
                                        break;
                                    case 0:
                                        break;
                                    case 2:
                                        drivers[driver_2].morale = drivers[driver_2].morale - 2;
                                        break;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (drivers[driver_2].morale < 0 || drivers[driver_2].morale > 0x80) {
            drivers[driver_2].morale = 0;
        }
        if (drivers[driver_2].morale > 4) {
            drivers[driver_2].morale = 4;
        }
    }
    for (driver_2 = 0; driver_2 < 0x4e; driver_2++) {
        if (drivers[driver_2].pays_to_drive != 0 && drivers[driver_2].team < 0xe && drivers[driver_2].result[race_index] != 0xff) {
            book_payment(drivers[driver_2].team, 0x1e, (unsigned int)drivers[driver_2].salary / rules.races_in_season);
        }
    }
    for (driver_2 = 0; driver_2 < 0xd; driver_2++) {
        if (*(unsigned char *)(the_buffer + driver_2) != 0) {
            teams[driver_2].races++;
            if (teams[driver_2].control == 0) {
                for (seat_4 = 0; seat_4 < 3; seat_4++) {
                    for (b = 0; b < 0x13; b++) {
                        if (part_can_fail(driver_2, seat_4, b) != 0) {
                            chassis[driver_2][seat_4].condition[b] = rand() * 0xa / 0x7fff + 0x4b;
                        }
                    }
                }
            }
        }
    }
    race_index = race_j;
    current_track = tracks[rules.season_tracks[race_index]];
    for (team_2 = 0; team_2 < 0xe; team_2++) {
        if (teams[team_2].control != 2 && (this_chosen_one = find_driver(team_2, 2)) > 0 && drivers[this_chosen_one].absence_races == 0) {
            this_chosen_one--;
            for (seat_4 = 0; seat_4 < 2; seat_4++) {
                driver_a = find_driver(team_2, seat_4);
                if (driver_a != 0) {
                    driver_a--;
                    if (drivers[driver_a].absence_races != 0) {
                        drivers[this_chosen_one].seat = drivers[driver_a].seat;
                        drivers[driver_a].seat = 2;
                        break;
                    }
                }
            }
        }
    }
    for (team_2 = 0; team_2 < 0xd; team_2++) {
        if (teams[team_2].position < 5) {
            for (this_chosen_one = 0; this_chosen_one < 4; this_chosen_one++) {
                switch (this_chosen_one) {
                case 0:
                    finished_car_2 = find_designer(team_2);
                    if (finished_car_2 < 0xe && designers[finished_car_2].morale < 3) {
                        designers[finished_car_2].morale = 3;
                    }
                    break;
                case 1:
                    finished_car_2 = find_engineer(team_2);
                    if (finished_car_2 < 0xe && engineers[finished_car_2].morale < 3) {
                        engineers[finished_car_2].morale = 3;
                    }
                    break;
                case 2:
                    finished_car_2 = find_mechanic(team_2);
                    if (finished_car_2 < 0xe && mechanics[finished_car_2].morale < 3) {
                        mechanics[finished_car_2].morale = 3;
                    }
                    break;
                case 3:
                    finished_car_2 = find_commercial_manager(team_2);
                    if (finished_car_2 < 0xe && commercial_managers[finished_car_2].morale < 3) {
                        commercial_managers[finished_car_2].morale = 3;
                    }
                    break;
                }
            }
        }
    }
    if (news_count() == 0) {
        add_news(0x36, 0, 0);
    }
}
