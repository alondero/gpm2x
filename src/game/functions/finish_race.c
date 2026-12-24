/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b82a0.

#include "network_state.h"
#include "part.h"
#include "track.h"
#include "staff.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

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
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern short mail_count[];
extern char raced_track;
extern char car_was_punished[];
extern char finished_track[];
extern char finished_race;
extern unsigned char pole_driver;
extern char weather_now;
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_0069ced4[];
extern char DAT_0069cee7[];
extern unsigned short DAT_0069cefc;
extern unsigned short DAT_0069cefe;
extern int DAT_0069cf08;
extern char DAT_0069cf0e[];
extern short race_index;
extern unsigned char season_number;
extern unsigned char DAT_0069cf0c;
extern short player_team;
extern unsigned char part_count[];
extern short current_year;
extern int facility_running_costs[];
extern unsigned char goods_interest[];
extern int has_setup_ideas;
extern int change_cash();
extern int load_team_logo();
extern int department_salaries();
extern int driver_salaries();
extern int contract_is_signed();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int find_driver();
extern int set_default_gears();
extern int work_out_insurance();
extern int add_to_ledger();
extern int book_payment();
extern int sort_sponsors();
extern int count_human_teams();
extern int count_absent_teams();
extern int count_computer_teams();
extern int play_music();
extern int set_computer_wings();
extern int swap_computer_technology();
extern int renew_computer_sponsors();
extern int raise_supplier_prices();
extern int improve_engines();
extern int replace_removed_part();
extern int plan_computer_contracts();
extern int work_out_departments();
extern int advance_lines();
extern int plan_rule_changes();
extern int apply_new_rules();
extern int team_in_position();
extern int clear_events();
extern int add_event(int, short, ...);
extern int send_and_start_events();
extern int punish_illegal_cars();
extern int choose_next_calendar();
extern int set_line_shares();
extern int give_teams_parts();
extern int fit_legal_driver_aids();
extern int newest_part();
extern int count_down_supply_contracts();
extern int update_sponsor_interest();
extern int offer_home_sponsors();
extern int driver_can_be_replaced();
extern int part_can_be_changed();
extern int component_has_choice();
extern int help_computer_teams();
extern int set_ideal_suspension();
extern int send_mail();
extern int add_news();
extern int set_baton_times();
extern int set_cursor();
extern int report_race_events();
extern int clear_test_benefits();
extern int memset();
extern int rand();

// Below the declarations, because above them it would change the operand order.
#include "engine.h"

// Below the declarations, because above them it would change the operand order.
#include "rules.h"

void finish_race(void)
{
    int races_absent;
    int changed_parts;
    int roll_2;
    int new_part;
    int work_done;
    int this_failing_parts[3];
    int day_5;
    int loan_f;
    int loan_6;
    int loan_day_2;
    int loan;
    int interest;
    int c;
    int facility_l;
    int team_2;
    int roll_l;
    char unread_j;
    int the_designer;
    int amount;
    int component_5;
    int driver_2;
    int person_9;
    int engineer_a;
    int the_number;
    int the_index;
    int manager;
    int seat_driver_4;
    int facility_costs_4;

    unread_j = 0;
    amount = 0;
    set_cursor(0x7f02);
    finished_race = (char)race_index;
    *(struct track *)finished_track = current_track;
    raced_track = rules.season_tracks[race_index];
    for (the_index = 0; the_index < 0xd; the_index++) {
        add_to_ledger(the_index, 2, 0);
        mail_count[player_team] = 0;
        teams[the_index].enquiries = 0;
    }
    clear_events();
    add_news(0, 0, 0);
    if (weather_now >= 2 && rand() * 2 / 0x7fff == 0) {
        add_news(0x37, 0, 0);
    }
    punish_illegal_cars((int)car_was_punished);
    if (season_number != 9 || rules.races_in_season > race_index + 1 || network.mode != 0) {
        add_event(1, 0, 1, 0x64, -1);
    }
    drivers[pole_driver].poles++;
    drivers[pole_driver].season_poles++;
    teams[drivers[pole_driver].team].poles++;
    add_event(0xc, 0, 1, -1);
    add_event(0x17, 0, 1, -1);
    add_event(0x18, 0, 1, -1);
    add_event(8, 0, 1, -1);
    if (rules.races_in_season - 1 == race_index) {
        add_event(0x1b, 0, 1, -1);
        add_event(0x19, 0, 1, -1);
    }
    add_event(6, 0, 1, -1);
    add_event(7, 0, 1, -1);
    if (rules.races_in_season - 1 == race_index) {
        add_event(0x1d, 0, 1, -1);
    }
    if (rules.races_in_season - 1 == race_index) {
        for (the_index = 0; the_index < 0xd; the_index++) {
            if (teams[the_index].control == 1) {
                add_event(0x1f, the_index, 1, -1);
            }
        }
        if (season_number != 9 || rules.races_in_season > race_index + 1) {
            add_event(0x1e, 0, 1, -1);
        }
        raise_supplier_prices();
    }
    sort_sponsors();
    for (player_team = 0; player_team < 0xd; player_team++) {
        if (teams[player_team].control == 2) {
            continue;
        }
        mail_count[player_team] = 0;
        for (facility_l = 0; facility_l < 6; facility_l++) {
            if (teams[player_team].facility_state[facility_l] == 1) {
                teams[player_team].facility_races_left[facility_l]--;
                if (teams[player_team].facility_races_left[facility_l] == 0) {
                    teams[player_team].facility_state[facility_l] = 2;
                }
                send_mail(player_team, 0, 1, 5, facility_l, teams[player_team].facility_races_left[facility_l], -1);
            }
        }
        work_out_insurance(player_team);
        book_payment(player_team, 0x1a, teams[player_team].insurance_cost);
        memset((int)(teams[player_team].sponsor_offers), 0, 0x1a);
        memset((int)(teams[player_team].staff_talks), 0, 0x21);
        memset((int)(teams[player_team].staff_talks[1]), 0, 0x21);
        memset((int)(teams[player_team].staff_talks[3]), 0, 0x21);
        memset((int)(teams[player_team].staff_talks[2]), 0, 0x21);
        memset((int)(teams[player_team].driver_talks), 0, 0x6d);
        if (teams[player_team].last_position < 5 && teams[player_team].absent == 0) {
            book_payment(player_team, 8, (5 - teams[player_team].last_position) * 0x61a8);
        }
        teams[player_team].races_since_test++;
        if (teams[player_team].races_since_test == 4) {
            teams[player_team].races_since_test = 0;
            the_designer = find_designer(player_team);
            if (designers[the_designer].morale > 0) {
                designers[the_designer].morale--;
            }
            person_9 = find_mechanic(player_team);
            if (mechanics[person_9].morale > 0) {
                mechanics[person_9].morale--;
            }
            person_9 = find_engineer(player_team);
            if (engineers[person_9].morale > 0) {
                engineers[person_9].morale--;
            }
            person_9 = find_driver(player_team, 0) - 1;
            if (person_9 >= 0 && drivers[person_9].morale > 0) {
                drivers[person_9].morale--;
            }
            person_9 = find_driver(player_team, 1) - 1;
            if (person_9 >= 0 && drivers[person_9].morale > 0) {
                drivers[person_9].morale--;
            }
            person_9 = find_driver(player_team, 2) - 1;
            if (person_9 >= 0 && drivers[person_9].morale > 0) {
                drivers[person_9].morale--;
            }
        }
        teams[player_team].tests_today = 0;
        for (the_index = 0; the_index < 0x1e; the_index++) {
            if (teams[player_team].sponsor[the_index] != 0xff) {
                teams[player_team].sponsor_races_left[the_index]--;
                if (teams[player_team].sponsor_races_left[the_index] == 0) {
                    teams[player_team].sponsor[the_index] = 0xff;
                }
                if (teams[player_team].sponsor_races[the_index] != 0) {
                    amount = teams[player_team].sponsor_value[the_index] / teams[player_team].sponsor_races[the_index];
                    change_cash(player_team, amount);
                    if (teams[player_team].sponsor_is_one_off[the_index] == 1) {
                        add_to_ledger(player_team, 4, amount);
                    }
                    else {
                        add_to_ledger(player_team, 3, amount);
                    }
                    book_payment(player_team, 0xa, (unsigned int)(commercial_managers[find_commercial_manager(player_team)].commission * amount) / 0x64);
                }
            }
        }
        for (the_index = 0; the_index < 0x14; the_index++) {
            if (teams[player_team].goods_state[the_index] == 0) {
                teams[player_team].goods_races_left[the_index]--;
                if (teams[player_team].goods_races_left[the_index] == 0) {
                    teams[player_team].goods_state[the_index] = 0xff;
                }
                if (teams[player_team].goods_races[the_index] != 0) {
                    book_payment(player_team, 5, teams[player_team].goods_value[the_index] / teams[player_team].goods_races[the_index]);
                }
            }
            else {
                if (teams[player_team].goods_state[the_index] == 0x1a) {
                    teams[player_team].goods_races_left[the_index]--;
                    if (teams[player_team].goods_races_left[the_index] == 0) {
                        teams[player_team].goods_state[the_index] = 0xff;
                    }
                    if (teams[player_team].goods_races[the_index] != 0) {
                        book_payment(player_team, 0x1d, teams[player_team].goods_value[the_index] / teams[player_team].goods_races[the_index]);
                        for (c = 0; c < 0x1a; c++) {
                            if (teams[player_team].sponsor_time[c][0] != 0) {
                                teams[player_team].sponsor_interest[c] = teams[player_team].sponsor_interest[c] + goods_interest[c * 0x14 + the_index];
                            }
                        }
                    }
                }
            }
        }
        if (teams[player_team].absent != 0) {
            teams[player_team].absent--;
        }
        advance_lines(player_team);
        work_out_departments(player_team);
        teams[player_team].technology_enquiries = 0;
        count_down_supply_contracts(player_team);
        book_payment(player_team, 0x13, teams[player_team].parts_cost);
        book_payment(player_team, 0x11, teams[player_team].fuel_cost);
        book_payment(player_team, 0x17, teams[player_team].security_cost);
        book_payment(player_team, 0x12, teams[player_team].tyre_cost);
        book_payment(player_team, 0xb, (unsigned int)department_salaries(player_team, 4) / rules.races_in_season);
        book_payment(player_team, 0xc, (unsigned int)department_salaries(player_team, 5) / rules.races_in_season);
        book_payment(player_team, 0xd, (unsigned int)department_salaries(player_team, 6) / rules.races_in_season);
        book_payment(player_team, 0xa, (unsigned int)department_salaries(player_team, 7) / rules.races_in_season);
        book_payment(player_team, 0xe, (unsigned int)driver_salaries(player_team) / rules.races_in_season);
        book_payment(player_team, 0x14, teams[player_team].transport_cost);
        if (teams[player_team].last_position < 0xa || teams[player_team].points != 0) {
            book_payment(player_team, 9, (unsigned int)teams[player_team].transport_cost / 0xa);
        }
        if (teams[player_team].loan_remaining != 0) {
            teams[player_team].loan_races_left--;
            if (teams[player_team].loan_races_left == 0) {
                interest = teams[player_team].loan_interest + teams[player_team].loan;
                interest = (int)((unsigned int)interest - (teams[player_team].loan - teams[player_team].loan_remaining));
                loan = teams[player_team].loan;
                for (loan_day_2 = 0; loan_day_2 < 0x1f; loan_day_2++) {
                    interest -= teams[player_team].loan_rate * loan / 0x640;
                    loan -= loan / 0x20;
                }
                book_payment(player_team, 0x19, interest);
            }
            else {
                book_payment(player_team, 0x19, teams[player_team].loan_instalment);
            }
            if (teams[player_team].loan < 0x20) {
                teams[player_team].loan_remaining = 0;
            }
            else {
                teams[player_team].loan_remaining = teams[player_team].loan_remaining - (teams[player_team].loan >> 5);
            }
            teams[player_team].loan_remaining = teams[player_team].loan_remaining > 0 ? teams[player_team].loan_remaining : 0;
            if (teams[player_team].loan_races_left == 1) {
                loan_6 = teams[player_team].loan_interest + teams[player_team].loan;
                loan_6 = (int)((unsigned int)loan_6 - (teams[player_team].loan - teams[player_team].loan_remaining));
                loan_f = teams[player_team].loan;
                for (day_5 = 0; day_5 < 0x1f; day_5++) {
                    loan_6 -= teams[player_team].loan_rate * loan_f / 0x640;
                    loan_f -= loan_f / 0x20;
                }
                teams[player_team].loan_instalment = loan_6;
            }
            else {
                teams[player_team].loan_instalment = teams[player_team].loan_rate * teams[player_team].loan_remaining / 0x640 + (teams[player_team].loan >> 5);
            }
            if (teams[player_team].loan_races_left == 0) {
                teams[player_team].loan_remaining = 0;
                teams[player_team].loan_instalment = 0;
                teams[player_team].loan = 0;
                teams[player_team].loan_interest = 0;
                teams[player_team].total_debt = 0;
            }
        }
        the_designer = find_designer(player_team);
        engineer_a = find_engineer(player_team);
        person_9 = find_mechanic(player_team);
        manager = find_commercial_manager(player_team);
        the_number = 0;
        for (the_index = 0; the_index < 5; the_index++) {
            the_number += commercial_managers[manager].assistants[the_index] + engineers[engineer_a].assistants[the_index] + mechanics[person_9].assistants[the_index] + designers[the_designer].assistants[the_index];
        }
        the_number += 6;
        if (find_driver(player_team, 2) != 0) {
            the_number++;
        }
        amount = 5;
        amount = the_number * the_number * amount;
        book_payment(player_team, 0x1b, amount);
        facility_costs_4 = 0;
        for (the_index = 0; the_index < 6; the_index++) {
            team_2 = teams[player_team].facility_state[the_index];
            if (team_2 != 0) {
                facility_costs_4 += facility_running_costs[team_2];
            }
        }
        amount += facility_costs_4;
        book_payment(player_team, 0x1b, amount);
        this_failing_parts[0] = 0;
        this_failing_parts[1] = 0;
        this_failing_parts[2] = 0;
        for (the_number = 0; the_number < 3; the_number++) {
            for (the_index = 0; the_index < 0x13; the_index++) {
                if (component_has_choice(the_index) != 0 && ((short (*)[72])(&chassis[player_team][0].condition[the_index]))[the_number][0] < 5 && part_can_be_changed(player_team, the_number, the_index) != 0) {
                    this_failing_parts[the_number] |= 1 << the_index;
                }
            }
        }
        if (this_failing_parts[0] != 0 || this_failing_parts[1] != 0 || this_failing_parts[2] != 0) {
            send_mail(player_team, 0, 0xc, this_failing_parts[0], this_failing_parts[1], this_failing_parts[2], -1);
        }
        the_number = teams[player_team].chassis_percent;
        if (the_number < 0x64) {
            work_done = teams[player_team].design.available;
            if (teams[player_team].facility_state[3] == 2) {
                work_done = work_done * 6;
                work_done = work_done / 5;
            }
            teams[player_team].chassis_work = teams[player_team].chassis_work + (work_done & 0xffff);
            teams[player_team].chassis_percent = (unsigned char)(teams[player_team].chassis_work / teams[player_team].chassis_work_needed) / 0xa + teams[player_team].chassis_percent;
            if (teams[player_team].chassis_percent != the_number) {
                teams[player_team].chassis_work = 0;
            }
            if (teams[player_team].chassis_percent >= 0x64) {
                teams[player_team].newest_chassis = season_number + 1;
                if (teams[player_team].chassis_year != season_number) {
                    send_mail(player_team, 0, 1, 3, 0, -1);
                }
                else {
                    send_mail(player_team, 0, 1, 3, 1, -1);
                }
            }
            else {
                if (rules.races_in_season - 1 != race_index) {
                    if ((teams[player_team].chassis_percent - the_number) * (rules.races_in_season - race_index) + teams[player_team].chassis_percent < 0x64) {
                        send_mail(player_team, 0, 1, 1, -1);
                        if ((rand() << 2) / 0x7fff == 0 && designers[find_designer(player_team)].morale > 0) {
                            designers[find_designer(player_team)].morale--;
                        }
                    }
                    else {
                        send_mail(player_team, 0, 1, 2, teams[player_team].chassis_percent - the_number, -1);
                    }
                }
            }
        }
        if (teams[player_team].chassis_percent >= 0x64 && rules.races_in_season - 1 != race_index && teams[player_team].chassis_year != current_year) {
        }
        if (teams[player_team].control == 1) {
            if (rules.races_in_season - 1 != race_index) {
                add_event(0x22, player_team, 1, -1);
            }
        }
        else {
            if (teams[player_team].control == 0) {
                chassis[player_team][0].season_built = season_number;
                chassis[player_team][1].season_built = season_number;
                chassis[player_team][2].season_built = season_number;
            }
        }
        teams[player_team].design.available = 0;
        for (the_index = 0; the_index < 0x13; the_index++) {
            teams[player_team].part_progress[the_index] = (teams[player_team].part_allocation[the_index] * teams[player_team].engineering.available / 0x64 & 0xffff) + teams[player_team].part_progress[the_index];
            if (teams[player_team].part_progress[the_index] > teams[player_team].part_progress_needed[the_index]) {
                if (the_index < 0xb) {
                    the_number = 4;
                }
                else {
                    the_number = 2;
                }
                if ((teams[player_team].part_stage[the_index] == 2 || teams[player_team].part_stage[the_index] == 5) && teams[player_team].facility_state[the_number] == 2) {
                    teams[player_team].part_stage[the_index]++;
                }
                teams[player_team].part_stage[the_index]++;
                if (teams[player_team].part_stages_needed[the_index] <= teams[player_team].part_stage[the_index]) {
                    replace_removed_part(player_team, the_index);
                    for (facility_l = 0; facility_l < 0x10; facility_l++) {
                        if (parts[(the_index << 4) + facility_l].cost >= 0 && ((unsigned char (*)[16])(&teams[player_team].part_owned[0][facility_l]))[the_index][0] == 0x10) {
                            ((char (*)[16])(&teams[player_team].part_owned[0][facility_l]))[the_index][0] = part_count[the_index] - 1;
                            parts[(part_count[the_index] + (the_index << 4)) - 1].score = parts[(the_index << 4) + facility_l].score;
                            break;
                        }
                    }
                    teams[player_team].part_progress[the_index] = 0;
                    teams[player_team].part_allocation[the_index] = 0;
                    teams[player_team].part_progress_needed[the_index] = teams[player_team].part_progress_needed[the_index] + 0xc8;
                    if (the_index == 0xf) {
                        replace_removed_part(player_team, the_index);
                        if (part_count[the_index] - 2 == newest_part(player_team, the_index)) {
                            teams[player_team].part_owned[the_index][part_count[the_index] - 1] = part_count[the_index] - 1;
                            parts[(part_count[the_index] + (the_index << 4)) - 1].score = parts[(the_index << 4) + facility_l].score;
                        }
                        else {
                            teams[player_team].part_stage[15] = 0;
                        }
                    }
                    send_mail(player_team, 0, 1, 4, the_index, -1);
                }
                else {
                    teams[player_team].part_progress[the_index] = 0;
                }
            }
        }
        teams[player_team].engineering.available = 0;
        if (teams[player_team].control == 0) {
            if (rand() * 3 / 0x7fff == 0) {
                the_number = 0;
            }
            else {
                the_number = 1;
            }
            if (rand() * 5 / 0x7fff == 0) {
                roll_l = rand() * 5 / 0x7fff;
            }
            else {
                if (rand() * 5 / 0x7fff == 0) {
                    roll_l = -(rand() * 5 / 0x7fff);
                }
                else {
                    roll_l = 0;
                }
            }
            for (the_index = 0; the_index < 3; the_index++) {
                chassis[player_team][the_index].front_wing = rand() * 0xa / 0x7fff + 0x23;
                chassis[player_team][the_index].rear_wing = chassis[player_team][the_index].front_wing + rand() * 5 / 0x7fff;
                if (the_number != 0) {
                    chassis[player_team][the_index].gears = 0xd - chassis[player_team][the_index].gears;
                    page_choice_1 = player_team;
                    page_choice_2 = the_index;
                    set_default_gears();
                }
                chassis[player_team][the_index].tyre_pressure = roll_l + 0x5a;
            }
        }
        if (teams[player_team].control == 0) {
            teams[player_team].cash = teams[player_team].cash_last_race;
        }
        teams[player_team].cash_last_race = teams[player_team].cash;
        if (rules.races_in_season - 1 <= race_index) {
            teams[player_team].cash_last_season = teams[player_team].cash;
        }
        add_event(0x14, player_team, 1, -1);
        team_2 = 0;
        the_index = player_team;
        if (race_index == 7 || race_index == 0xf) {
            the_number = designers[find_designer(the_index)].contract_left;
            if (the_number == 1 && teams[the_index].contracts[0].person == 0x21) {
                team_2 |= 1;
            }
            the_number = engineers[find_engineer(the_index)].contract_left;
            if (the_number == 1 && teams[the_index].contracts[1].person == 0x21) {
                team_2 |= 2;
            }
            the_number = mechanics[find_mechanic(the_index)].contract_left;
            if (the_number == 1 && teams[the_index].contracts[2].person == 0x21) {
                team_2 |= 4;
            }
            the_number = commercial_managers[find_commercial_manager(the_index)].contract_left;
            if (the_number == 1 && teams[the_index].contracts[3].person == 0x21) {
                team_2 |= 8;
            }
        }
        seat_driver_4 = find_driver(the_index, 0) - 1;
        if (seat_driver_4 >= 0) {
            the_number = drivers[seat_driver_4].contract_races_left;
            if (the_number > 0 && the_number < 3 && contract_is_signed(the_index, 0) == 0) {
                team_2 |= 0x10;
            }
        }
        seat_driver_4 = find_driver(the_index, 1) - 1;
        if (seat_driver_4 >= 0) {
            the_number = drivers[seat_driver_4].contract_races_left;
            if (the_number > 0 && the_number < 3 && contract_is_signed(the_index, 1) == 0) {
                team_2 |= 0x20;
            }
        }
        seat_driver_4 = find_driver(the_index, 2);
        if (seat_driver_4 > 0) {
            the_number = drivers[seat_driver_4 - 1].contract_races_left;
            if (the_number > 1 && the_number < 4 && contract_is_signed(the_index, 2) == 0) {
                team_2 |= 0x40;
            }
        }
        if (team_2 != 0) {
            send_mail(player_team, 0, 7, 0, team_2, -1);
        }
    }
    if (rand() * 0xa / 0x7fff < 6) {
        team_2 = count_human_teams();
        player_team = rand() * team_2 / 0x7fff;
    }
    else {
        team_2 = count_computer_teams();
        player_team = rand() * team_2 / 0x7fff + count_human_teams();
    }
    if (teams[player_team].control == 1 || teams[player_team].control == 0) {
        team_2 = (teams[player_team].security_adviser >> 1) + 2;
        if (rand() * team_2 / 0x7fff == 0) {
            do {
                do {
                    component_5 = rand() * 0x13 / 0x7fff;
                } while (component_has_choice(component_5) == 0);
            } while (component_5 == 0xa);
            team_2 = newest_part(player_team, component_5);
            if (team_2 > 1) {
                add_news(0x2c, player_team, component_5);
            }
        }
    }
    if (race_index < 0xd && teams[team_in_position(0)].points - teams[team_in_position(1)].points > 0x1e && rand() * 6 / 0x7fff == 1) {
        changed_parts = 0;
        roll_2 = 0;
        for (the_index = rand() * 3 / 0x7fff + 1; the_index > 0; the_index--) {
            roll_2 = rand() * 0x13 / 0x7fff;
            if (roll_2 == 0xb) {
                roll_2++;
            }
            else {
                if (roll_2 == 0x12) {
                    roll_2--;
                }
                else {
                    if (roll_2 == 0xa) {
                        roll_2 = 7;
                    }
                    else {
                        if (roll_2 == 8) {
                            roll_2 = 5;
                        }
                        else {
                            if (roll_2 == 9) {
                                roll_2 = 7;
                            }
                            else {
                                if (roll_2 == 0x10) {
                                    roll_2 = 5;
                                }
                            }
                        }
                    }
                }
            }
            new_part = rules.newest_legal_part[roll_2] - (rand() * 3 / 0x7fff + 1);
            if (new_part > 1) {
                rules.newest_legal_part[roll_2] = (char)new_part;
                rules.next_legal_part[roll_2] = rules.newest_legal_part[roll_2];
                changed_parts |= 1 << (char)(roll_2 + 9);
            }
        }
        rules.changed_rules |= changed_parts;
        give_teams_parts();
        if (changed_parts != 0) {
            add_event(3, 0, 1, 3, changed_parts, -1);
            add_news(0x2d, 0, 0);
        }
    }
    report_race_events(1);
    if (race_index % 3 == 0) {
        swap_computer_technology();
    }
    update_sponsor_interest();
    if (race_index == 7 || race_index == 0xd) {
        plan_computer_contracts();
    }
    if (race_index == 0xd) {
        the_number = 0x10 - count_absent_teams();
        if (the_number > 0xd && rand() * 2 / 0x7fff == 0) {
            driver_2 = 0x3e7;
            for (the_index = 0; the_index < 0xd; the_index++) {
                if (teams[the_index].control == 0 && teams[the_index].points < (driver_2 & 0xffff)) {
                    team_2 = the_index;
                    driver_2 = teams[the_index].points;
                }
            }
            if (teams[team_2].points == 0 && drivers[find_driver(team_2, 0) - 1].season_points == 0 && drivers[find_driver(team_2, 1) - 1].season_points == 0) {
                driver_2 = find_driver(team_2, 2) - 1;
                if (driver_2 >= 0 && drivers[driver_2].season_points == 0) {
                    add_news(0x24, team_2, 0);
                    teams[team_2].control = 2;
                }
            }
        }
    }
    race_index++;
    if (rules.races_in_season == race_index) {
        if (rand() * 0x64 / 0x7fff > 0x14) {
            choose_next_calendar();
            add_news(0x2f, 0, 0);
        }
        if (rules.banned_driver_aids != rules.next_banned_driver_aids && (season_number != 9 || rules.races_in_season > race_index + 1)) {
            add_news(0x2e, 0, 0);
        }
        apply_new_rules();
        add_event(0x64, 0, 1, -1);
        race_index = 0;
        if (season_number != 9 || race_index != 0) {
            for (the_index = 0; the_index < 0xd; the_index++) {
                if (teams[the_index].control == 1) {
                    add_event(0x22, the_index, 1, -1);
                }
            }
        }
    }
    else {
        if (race_index == 0xd) {
            plan_rule_changes();
        }
        else {
            if (race_index == 3 && season_number == 0) {
                for (the_index = 0; the_index < 0xd; the_index++) {
                    if (teams[the_index].control == 0) {
                        set_line_shares(the_index, teams[the_index].last_position);
                    }
                }
            }
        }
    }
    if (race_index != 0) {
        renew_computer_sponsors();
    }
    else {
        if (season_number != 0) {
            improve_engines();
        }
    }
    clear_test_benefits();
    help_computer_teams();
    for (the_index = 0; the_index < 0x4e; the_index++) {
        if (teams[drivers[the_index].team].control != 2 && drivers[the_index].seat < 2 && rand() * 0x2ee / 0x7fff == 1 && driver_can_be_replaced(the_index) == 1) {
            races_absent = 1;
            if (races_absent >= 1) {
                drivers[the_index].absence_races = races_absent + 1;
                drivers[the_index].absence_cause = 0;
                add_news(0x15, the_index, drivers[the_index].absence_cause);
                send_mail(drivers[the_index].team, 0, 9, the_index, drivers[the_index].absence_cause, drivers[the_index].absence_races);
            }
        }
        if (the_index < 0xd && teams[the_index].control != 2) {
            if (teams[the_index].control == 1 && teams[the_index].cash < 0x186a0) {
                add_news(8, the_index, 0);
            }
            if (race_index == 0 && teams[the_index].position == 0) {
                teams[the_index].championships++;
                if (teams[the_index].championships == 1) {
                    add_news(0xc, the_index, 0);
                }
                else {
                    add_news(0xb, the_index, 0);
                }
            }
            if (race_index == 0xb || race_index == 0xd || race_index == 0xf) {
                for (engineer_a = 0; engineer_a < 0x10; engineer_a++) {
                    roll_l = 1;
                    if (engines[engineer_a].price == 0) {
                        for (the_number = 0; the_number < 0xd; the_number++) {
                            if (teams[the_number].position < 5 && teams[the_number].engine == engineer_a) {
                                roll_l = 0;
                            }
                        }
                    }
                    if (roll_l == 1) {
                    }
                }
            }
        }
        if (pole_driver == the_index && drivers[the_index].poles == 1) {
            add_news(0x14, the_index, 0);
        }
    }
    for (the_index = 0; the_index < 0xd; the_index++) {
        if (teams[the_index].control == 0) {
            fit_legal_driver_aids(the_index, 0);
            fit_legal_driver_aids(the_index, 1);
            fit_legal_driver_aids(the_index, 2);
            set_ideal_suspension(the_index, 0);
            set_ideal_suspension(the_index, 1);
            set_ideal_suspension(the_index, 2);
        }
    }
    current_track = tracks[rules.season_tracks[race_index]];
    offer_home_sponsors();
    add_event(9, 0, 1, 0, -1);
    if (race_index == 0) {
        for (the_index = 0; the_index < 0xd; the_index++) {
            add_event(0x21, the_index, 1, 0, -1);
        }
        add_event(0x21, 0, 1, 0x64, -1);
    }
    player_team = 0;
    load_team_logo();
    for (the_index = 0; the_index < 0xd; the_index++) {
        if (teams[the_index].control == 1 && teams[the_index].parts_renewal == 0xa) {
            send_mail(the_index, 0, 0xe, 0, teams[the_index].parts_supplier, -1);
            teams[the_index].parts_supplier = 5;
        }
    }
    if (rand() * 0x14 / 0x7fff < 0xa) {
        has_setup_ideas = 0;
    }
    else {
        has_setup_ideas = 1;
    }
    if (season_number != 9 || race_index != 0) {
        add_event(0x11, 0, 1, 0x64, -1);
    }
    play_music(0x22, 0);
    set_cursor(0x7f00);
    send_and_start_events();
    set_computer_wings();
    if (network.mode != 0) {
        set_baton_times(0x1e, 0x1e);
    }
}
