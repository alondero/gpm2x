/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042cc20.

#include "rules.h"
#include "supplier.h"
#include "sponsor.h"
#include "engine.h"
#include "result.h"
#include "track.h"
#include "staff.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"
#include "numbered_part.h"

extern short mail_count[];
extern char session_type;
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_0069ced4[];
extern short DAT_0069cefc;
extern char team_names[];
extern short race_index;
extern char season_number;
extern char driver_names[];
extern short points_for_place[];
extern unsigned char part_count[];
extern short current_year;
extern int advice_seen;
extern int advice_seen_2;
extern int advice_seen_3;
extern int advice_seen_4;
extern char time_control_minutes;
extern char unread_time_control_byte;
extern char time_limit_minutes;
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int set_up_unknown_drivers();
extern int roll_new_driver_ratings();
extern int load_large_buttons();
extern int name_every_chassis();
extern int clear_team_season();
extern int reset_morale();
extern int roll_sponsor_wealth();
extern int set_up_engines();
extern int set_driver_teams();
extern int set_up_drivers();
extern int set_up_tracks();
extern int restore_original_names();
extern int set_default_gears();
extern int chassis_parts_score();
extern int ideal_centre_of_gravity();
extern int clear_setup_name();
extern int clear_car_report();
extern int set_car_reports_shown_for();
extern int add_to_ledger();
extern int trim_name();
extern int gearbox_is_strong_enough();
extern int cooling_is_good_enough();
extern int work_out_departments();
extern int give_teams_parts();
extern int newest_part();
extern int give_computer_assistants();
extern int reset_engine_test_laps();
extern int reset_chassis_test_laps();
extern int roll_haggles();
extern int set_ideal_suspension();
extern int ideal_brake_balance();
extern int add_news();
extern int reset_tv_coverage();
extern int fill_memory();
extern int memcpy();
extern int rand();
extern int sprintf();

void reset_game_data(void)
{
    int the_buffer_a[30] = {0xa, 5, 5, 5, 0xa, 0xa, 5, 5, 5, 0xa, 0xa, 0xa, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    struct rules first_rules_m = {
        0x1e,
        0x23,
        {0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 6, 6, 5, 0, 5},
        {0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 6, 6, 5, 0, 5},
        0x253,
        0,
        0,
        0,
        0,
        0x2710,
        0,
        0x10,
        {0xf, 0, 1, 0xc, 2, 4, 3, 5, 6, 7, 8, 0x10, 9, 0xa, 0xb, 0xe, 0},
    };
    int i_18;
    char quality_l[16] = {0, 0, 1, 1, 3, 3, 3, 4, 4, 5, 7, 3, 1, 5, 8, 8};
    int part_9;
    int this_component;
    char engine_3[13] = {0, 0, 6, 0xb, 3, 8, 2, 1, 4, 0xd, 0xd, 0xf, 7};
    char car_numbers_7[14][3] = {
        {3, 4, 0x1e},
        {5, 6, 0x1f},
        {1, 2, 0x20},
        {7, 8, 0x21},
        {9, 0xa, 0x22},
        {0xb, 0xc, 0x23},
        {0xe, 0xf, 0x24},
        {0x12, 0x13, 0x26},
        {0x10, 0x11, 0x25},
        {0x14, 0x15, 0x27},
        {0x16, 0x17, 0x28},
        {0x18, 0x19, 0x29},
        {0x1a, 0x1b, 0x2a},
        {0x2b, 0x2c, 0x2d},
    };
    char helmet_e[78] = {
        4, 0x1a, 2, 0x1b, 0, 0x1c, 0x1d, 7, 0x1e, 0x1f, 0x20, 1, 0xc, 0xd, 0x21, 0x22, 0x23, 0x13, 0x24, 0x12, 0x14,
        6, 0x16, 0x17, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 5, 0x15, 0x19, 3, 0xb, 0x2b, 0x2c, 0xe, 0xf, 9, 0x10,
        0x11, 0x2d, 0x2e, 0x2f, 0xa, 8, 0x18
    };
    char home_circuit_i[13] = {7, 7, 0xa, 7, 6, 7, 0xa, 7, 7, 0xa, 0xa, 7, 7};
    char home_country_27[13] = {0xd, 0xd, 6, 0xd, 9, 0xd, 6, 0xd, 0xd, 6, 6, 0xd, 0xd};
    int the_unread_cost = 0x2710;
    int unread_money = 0x32c8;
    int unread_cost = 0x4268;
    int m;
    int the_unread_money = 0x59d8;
    int unread_price = 0x7148;
    char last_position_14[14] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa, 0xb, 0xc, 0};
    /* 48 ids for 78 drivers: the loop below reads on into the helmet table, which follows this one on the stack.
     * A port has to copy that or give drivers 48 to 77 the ids they end up with. */
    int driver_ids_5[48] = {
        1, 0x1e, 0x16, 0x1f, 0, 0x20, 0x21, 6, 0x22, 0x10, 0x23, 3, 0xa, 0xb, 0x24, 0x25, 0x26, 0x11, 0x27, 0x19,
        0xc, 9, 4, 5, 0x1d, 0x28, 0x18, 0x29, 0x12, 0x2a, 2, 7, 8, 0xe, 0x2b, 0x2c, 0x17, 0x14, 0x1a, 0x15, 0x13,
        0x1b, 0x2d, 0x2e, 0x2f, 0x1c, 0xd, 0xf
    };
    int points_l[22] = {0xa, 6, 4, 3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    load_large_buttons();
    rules = first_rules_m;
    time_control_minutes = 0;
    unread_time_control_byte = 0;
    time_limit_minutes = 0;
    tyre_suppliers[0].quality = 9;
    tyre_suppliers[0].price = 0x2710;
    tyre_suppliers[1].quality = 8;
    tyre_suppliers[1].price = 0x1f40;
    tyre_suppliers[2].quality = 5;
    tyre_suppliers[2].price = 0x1b58;
    tyre_suppliers[3].quality = 3;
    tyre_suppliers[3].price = 0x1388;
    tyre_suppliers[4].quality = 0;
    tyre_suppliers[4].price = 0x3e8;
    parts_suppliers[0].quality = 9;
    parts_suppliers[0].price = 0x1388;
    parts_suppliers[1].quality = 8;
    parts_suppliers[1].price = 0x9c4;
    parts_suppliers[2].quality = 5;
    parts_suppliers[2].price = 0x3e8;
    parts_suppliers[3].quality = 3;
    parts_suppliers[3].price = 0x2ee;
    parts_suppliers[4].quality = 0;
    parts_suppliers[4].price = 0x1f4;
    fuel_suppliers[0].quality = 9;
    fuel_suppliers[0].price = 0x2ee0;
    fuel_suppliers[1].quality = 8;
    fuel_suppliers[1].price = 0x2710;
    fuel_suppliers[2].quality = 5;
    fuel_suppliers[2].price = 0x1b58;
    fuel_suppliers[3].quality = 3;
    fuel_suppliers[3].price = 0xbb8;
    fuel_suppliers[4].quality = 0;
    fuel_suppliers[4].price = 0x3e8;
    security_firms[0].quality = 9;
    security_firms[0].price = 0x2710;
    security_firms[1].quality = 8;
    security_firms[1].price = 0x1b58;
    security_firms[2].quality = 5;
    security_firms[2].price = 0xdac;
    security_firms[3].quality = 3;
    security_firms[3].price = 0x7d0;
    security_firms[4].quality = 0;
    security_firms[4].price = 0x3e8;
    security_firms[5].quality = 0;
    security_firms[5].price = 0;
    for (i_18 = 0; i_18 < 0xa; i_18++) {
        sprintf((int)numbered_parts[i_18].name, "Part %d", i_18);
        numbered_parts[i_18].value = 0;
    }
    for (i_18 = 0; i_18 < 0x4e; i_18++) {
        drivers[i_18].pays_to_drive = 0;
    }
    for (i_18 = 0; i_18 < 0xe; i_18++) {
        teams[i_18].last_position = last_position_14[i_18];
    }
    reset_tv_coverage();
    add_news(0, 0, 0);
    add_news(0x1a, 0, 0);
    race_results[0].driver = 0xffff;
    for (i_18 = 0; i_18 < 0x13; i_18++) {
        rules.newest_legal_part[i_18] = part_count[i_18] - 1;
    }
    rules.banned_driver_aids = 0x1df;
    rules.next_banned_driver_aids = DAT_0069cefc;
    rules.minimum_weight = 0x258;
    rules.newest_legal_part[16] = 0;
    rules.next_legal_part[16] = DAT_0069ced4[16];
    session_type = 0;
    season_number = 0;
    current_year = 0x7cc;
    advice_seen = 0;
    advice_seen_2 = 0;
    advice_seen_3 = 0;
    advice_seen_4 = 0;
    race_index = 0;
    reset_morale();
    for (i_18 = 0; i_18 < 0x1a; i_18++) {
        sponsors[i_18].id = i_18;
        sponsors[i_18].team = 0xe;
        sponsors[i_18].money_signed = 0;
        sponsors[i_18].country = i_18 % 0x14;
    }
    restore_original_names();
    for (i_18 = 0; i_18 < 0x16; i_18++) {
        points_for_place[i_18] = points_l[i_18];
    }
    for (i_18 = 0; i_18 < 0x20; i_18++) {
        designers[i_18].id = (char)i_18;
        designers[i_18].team = i_18 < 0xd ? i_18 : 0xd;
        designers[i_18].last_team = designers[i_18].team;
        designers[i_18].salary = 0x7a120 - teams[designers[i_18].team].quality * 0x9c40;
        designers[i_18].contract_length = 1;
        designers[i_18].contract_left = 1;
        designers[i_18].age = rand() * 0xa / 0x7fff + 0x1f;
        designers[i_18].ability = 9 - teams[designers[i_18].team].quality;
        designers[i_18].morale = 4;
        designers[i_18].race_bonus = 0x1f4;
        designers[i_18].championship_bonus = 0x1388;
        for (m = 0; m < 5; m++) {
            designers[i_18].assistants[m] = 0;
            designers[i_18].assistant_salary[m] = m * 0x1770 + 0xc738;
        }
        designers[i_18].assistants[0] = 1;
    }
    for (i_18 = 0; i_18 < 0x20; i_18++) {
        engineers[i_18].id = (char)i_18;
        engineers[i_18].team = i_18 < 0xd ? i_18 : 0xd;
        engineers[i_18].last_team = engineers[i_18].team;
        engineers[i_18].salary = 0xfde8 - teams[designers[i_18].team].quality * 0x7d0;
        engineers[i_18].contract_length = 1;
        engineers[i_18].contract_left = 1;
        engineers[i_18].age = rand() * 0xa / 0x7fff + 0x23;
        engineers[i_18].ability = 9 - teams[designers[i_18].team].quality;
        engineers[i_18].morale = 4;
        engineers[i_18].race_bonus = 0x1f4;
        engineers[i_18].championship_bonus = 0x1388;
        for (m = 0; m < 5; m++) {
            engineers[i_18].assistants[m] = 0;
            engineers[i_18].assistant_salary[m] = m * 0x1388 + 0x4e20;
        }
        engineers[i_18].assistants[0] = 2;
    }
    for (i_18 = 0; i_18 < 0x20; i_18++) {
        mechanics[i_18].id = (char)i_18;
        mechanics[i_18].team = i_18 < 0xd ? i_18 : 0xd;
        mechanics[i_18].last_team = mechanics[i_18].team;
        mechanics[i_18].salary = 0xd6d8 - teams[mechanics[i_18].team].quality * 0x7d0;
        mechanics[i_18].contract_length = 1;
        mechanics[i_18].contract_left = 1;
        mechanics[i_18].age = rand() * 0xa / 0x7fff + 0x1b;
        mechanics[i_18].ability = 9 - teams[designers[i_18].team].quality;
        mechanics[i_18].morale = 4;
        mechanics[i_18].race_bonus = 0x1f4;
        mechanics[i_18].championship_bonus = 0x1388;
        for (m = 0; m < 5; m++) {
            mechanics[i_18].assistants[m] = 0;
            mechanics[i_18].assistant_salary[m] = m * 0x1388 + 0x3a98;
        }
        mechanics[i_18].assistants[0] = 3;
    }
    for (i_18 = 0; i_18 < 0x20; i_18++) {
        commercial_managers[i_18].id = (char)i_18;
        commercial_managers[i_18].team = i_18 < 0xd ? i_18 : 0xd;
        commercial_managers[i_18].last_team = commercial_managers[i_18].team;
        commercial_managers[i_18].salary = 0x249f0 - teams[commercial_managers[i_18].team].quality * 0x1770;
        commercial_managers[i_18].contract_length = 1;
        commercial_managers[i_18].contract_left = 1;
        commercial_managers[i_18].age = rand() * 0xa / 0x7fff + 0x1b;
        commercial_managers[i_18].ability = 9 - teams[designers[i_18].team].quality;
        commercial_managers[i_18].morale = 4;
        commercial_managers[i_18].race_bonus = 0x1f4;
        commercial_managers[i_18].championship_bonus = 0x1388;
        commercial_managers[i_18].commission = 2;
        for (m = 0; m < 5; m++) {
            commercial_managers[i_18].assistants[m] = 0;
            commercial_managers[i_18].assistant_salary[m] = m * 0xfa0 + 0x7d00;
        }
        commercial_managers[i_18].assistants[0] = 1;
    }
    for (i_18 = 0; i_18 < 0x4e; i_18++) {
        drivers[i_18].id = (char)driver_ids_5[i_18];
        drivers[i_18].contract_races = 0x10;
        drivers[i_18].contract_races_left = 0x10;
        drivers[i_18].position = 0;
        drivers[i_18].season_points = 0;
        drivers[i_18].unread_67 = i_18 % 0x14;
        drivers[i_18].retired = 0;
        drivers[i_18].season_wins = 0;
        drivers[i_18].last_season_races = 0;
        drivers[i_18].season_races = 0;
        drivers[i_18].season_poles = 0;
        drivers[i_18].unread_34 = 0;
        drivers[i_18].unread_35 = 0;
        drivers[i_18].unread_36 = 0;
        drivers[i_18].latest_points = 0;
        drivers[i_18].latest_position = 7;
        drivers[i_18].last_position = 7;
        drivers[i_18].last_season_points = 0;
        drivers[i_18].absence_cause = 0;
        drivers[i_18].absence_races = 0;
        for (m = 0x13; m > 0; m--) {
            if (driver_names[i_18 * 0x15 + m] == 0x20) {
                driver_names[i_18 * 0x15 + m] = 0;
            }
            else {
                m = 0;
            }
        }
    }
    for (i_18 = 0; i_18 < 0x10; i_18++) {
        engines[i_18].horsepower = i_18 * 5 + 0x352;
        engines[i_18].weight = i_18 + 0xa;
        engines[i_18].price = 0xfa0;
        engines[i_18].unread_0a = 0x28;
        engines[i_18].contract_type = 2;
        engines[i_18].country = i_18 % 0x18;
        engines[i_18].name = (char)i_18;
        engines[i_18].team = 0;
        engines[i_18].quality = i_18 % 0xa;
    }
    set_up_engines();
    for (i_18 = 0; i_18 < 0xd; i_18++) {
        teams[i_18].name = (char)i_18;
        trim_name((int)(team_names + teams[i_18].name * 0x14), (int)(team_names + teams[i_18].name * 0x14));
        teams[i_18].quality = quality_l[i_18];
        teams[i_18].scenario = 0;
        teams[i_18].tyre_supplier = 5;
        teams[i_18].fuel_supplier = 5;
        teams[i_18].engine_races_left = 0x10;
        teams[i_18].manager = (char)i_18;
        teams[i_18].logo = (char)i_18;
        teams[i_18].livery = (char)i_18;
        teams[i_18].own_number = (char)i_18;
        teams[i_18].tests_today = 0;
        teams[i_18].races_since_test = 0;
        teams[i_18].test_went_wrong = 0;
        teams[i_18].technology_enquiries = 0;
        teams[i_18].test_benefits = 0;
        teams[i_18].newest_chassis = 0;
        set_car_reports_shown_for(i_18, -1);
        clear_setup_name(i_18, 0);
        clear_setup_name(i_18, 1);
        clear_setup_name(i_18, 2);
        teams[i_18].test_count = 0;
        teams[i_18].home_circuit = home_circuit_i[i_18];
        teams[i_18].home_country = home_country_27[i_18];
        teams[i_18].contracts[0].person = 0x21;
        teams[i_18].contracts[1].person = 0x21;
        teams[i_18].contracts[2].person = 0x21;
        teams[i_18].contracts[3].person = 0x21;
        teams[i_18].contracts[4].is_signed = 0;
        teams[i_18].contracts[5].is_signed = 0;
        teams[i_18].contracts[6].is_signed = 0;
        for (m = 0; m < 6; m++) {
            teams[i_18].facility_state[m] = 0;
        }
        for (m = 0; m < 0x13; m++) {
            teams[i_18].part_stage[m] = 0;
            teams[i_18].part_allocation[m] = 0;
            teams[i_18].part_progress[m] = 0;
            teams[i_18].part_progress_needed[m] = 0x5dc;
            teams[i_18].part_facility_hired[m] = 0;
            teams[i_18].part_stages_needed[m] = 0xa;
        }
        teams[i_18].part_progress_needed[15] = 0x64;
        teams[i_18].part_stages_needed[15] = 4;
        teams[i_18].chassis_work = 0;
        teams[i_18].chassis_work_needed = 0x19;
        teams[i_18].chassis_year = 0x7cc;
        teams[i_18].chassis_percent = 0;
        teams[i_18].technology_enquiries = 0;
        teams[i_18].absent = 0;
        for (m = 0; m < 9; m++) {
            teams[i_18].line_progress[m] = 0;
            teams[i_18].line_done[m].design = 0;
            teams[i_18].line_done[m].engineering = 0;
            teams[i_18].line_done[m].mechanics = 0;
            teams[i_18].line_needed[m].design = 0;
            teams[i_18].line_needed[m].engineering = 0;
            teams[i_18].line_needed[m].mechanics = 0;
        }
        for (m = 0; m < 0x13; m++) {
            for (this_component = 0; this_component < 0x10; this_component++) {
                teams[i_18].part_owned[m][this_component] = 0x10;
            }
            if (m < 0xb) {
                part_9 = (9 - teams[i_18].quality) / 3 + rand() * 3 / 0x7fff;
            }
            else {
                part_9 = (9 - teams[i_18].quality) / 5 + rand() * 3 / 0x7fff;
            }
            if (part_9 < 2) {
                part_9 = 2;
            }
            this_component = 0;
            do {
                teams[i_18].part_owned[m][this_component] = (char)this_component;
                this_component++;
            } while (this_component < part_9 && part_count[m] > this_component);
        LAB_0042f12b:
            ;
            teams[i_18].best_part[m] = newest_part(i_18, m);
        }
        for (m = 0; m < 7; m++) {
            teams[i_18].part_owned[10][m] = (char)m;
        }
        teams[i_18].parts_supplier = teams[i_18].quality >> 1;
        teams[i_18].parts_renewal = 5;
        teams[i_18].security_adviser = teams[i_18].quality >> 1;
        teams[i_18].fuel_supplier = teams[i_18].quality >> 1;
        teams[i_18].fuel_races = 0x10;
        teams[i_18].fuel_races_left = teams[i_18].fuel_races;
        teams[i_18].points = 0;
        teams[i_18].position = 0;
        teams[i_18].championships = 0;
        teams[i_18].races = 0;
        teams[i_18].wins = 0;
        teams[i_18].poles = 0;
        teams[i_18].total_points = 0;
        teams[i_18].season_wins = 0;
        teams[i_18].season_seconds = 0;
        teams[i_18].season_thirds = 0;
        teams[i_18].successive_wins = 0;
        teams[i_18].unread_9e6 = 0x61a8;
        mail_count[i_18] = 0;
        fill_memory((int)(teams[i_18].sponsor), 0xff, 0x1e);
        fill_memory((int)(teams[i_18].sponsor_value), 0, 0x78);
        fill_memory((int)(teams[i_18].sponsor_races_left), 0x10, 0x1e);
        fill_memory((int)(teams[i_18].goods_state), 0xff, 0x1e);
        fill_memory((int)(teams[i_18].goods_value), 0, 0x50);
        fill_memory((int)(teams[i_18].goods_races_left), 0x10, 0x14);
        memcpy((int)(teams[i_18].sponsor_value), (int)&the_buffer_a[0], 0x1e);
        fill_memory((int)(teams[i_18].race_ledger), 0, 0x80);
        fill_memory((int)(teams[i_18].year_ledger), 0, 0x80);
        for (m = 0; m < 0x1e; m++) {
            teams[i_18].sponsor_value[m] = teams[i_18].sponsor_value[m] * 0x30d40;
        }
        fill_memory((int)(teams[i_18].history), 0, 0x118);
        fill_memory((int)(teams[i_18].unread_876), 0, 0x22);
        teams[i_18].control = 0;
        teams[i_18].dismissals = 0;
        teams[i_18].merchandising_time = 0;
        teams[i_18].last_merchandising_time = teams[i_18].merchandising_time;
        teams[i_18].loan = 0;
        teams[i_18].loan_borrow = 0;
        teams[i_18].loan_repay = 0;
        teams[i_18].cash = 0x1312d00;
        teams[i_18].loan_interest = 0;
        teams[i_18].total_debt = 0;
        teams[i_18].loan_races_left = 0;
        teams[i_18].loan_instalment = 0;
        teams[i_18].loan_remaining = 0;
        teams[i_18].achievement_step = 0;
        teams[i_18].achievement_level = 0;
        teams[i_18].sponsor_income = 0;
        fill_memory((int)(teams[i_18].sponsor_offers), 0, 0x1a);
        teams[i_18].engine = engine_3[i_18];
        teams[i_18].previous_engine = teams[i_18].engine;
        teams[i_18].older_engine = teams[i_18].previous_engine;
        teams[i_18].unread_006 = 0;
        teams[i_18].engine_seasons = 1;
        teams[i_18].insurance_premium[0] = 0;
        teams[i_18].insurance_premium[2] = 0;
        teams[i_18].insurance_policy[1] = 0;
        teams[i_18].car_number[0] = car_numbers_7[i_18][0];
        teams[i_18].car_number[1] = car_numbers_7[i_18][1];
        teams[i_18].car_number[2] = car_numbers_7[i_18][2];
        for (m = 0; m < 0x1a; m++) {
            for (this_component = 0; this_component < 6; this_component++) {
                teams[i_18].sponsor_time[m][this_component] = 0;
            }
        }
        for (m = 0; m < 0x6c; m++) {
            teams[i_18].driver_talks[m] = 0;
        }
        for (m = 0; m < 0x20; m++) {
            teams[i_18].staff_talks[0][m] = 0;
            teams[i_18].staff_talks[2][m] = 0;
            teams[i_18].staff_talks[1][m] = 0;
            teams[i_18].staff_talks[3][m] = 0;
        }
        for (m = 0; m < 3; m++) {
            teams[i_18].line_share[m].active_lines = 9;
            for (this_component = 0; this_component < 0xa; this_component++) {
                teams[i_18].line_share[m].line[this_component] = 0;
            }
            teams[i_18].line_share[m].overall = 0x14;
            fill_memory((int)(chassis[i_18][m].laps_used), 0, 0x14);
            chassis[i_18][m].condition[8] = 0;
            chassis[i_18][m].condition[9] = 0;
            chassis[i_18][m].front_wing = 0x37;
            chassis[i_18][m].rear_wing = 0x3e;
            chassis[i_18][m].tyre_pressure = 0x5a;
            chassis[i_18][m].gears = 7;
            chassis[i_18][m].gear_ratio[0] = 0x24;
            chassis[i_18][m].gear_ratio[1] = 0x48;
            chassis[i_18][m].gear_ratio[5] = 0x67;
            chassis[i_18][m].season_built = 0;
            chassis[i_18][m].ballast = 0;
            chassis[i_18][m].driver_aids = 0;
            chassis[i_18][m].engine_fitted = 1;
            chassis_parts_score(i_18, m);
            chassis[i_18][m].brake_balance = ideal_brake_balance(i_18, m);
            chassis[i_18][m].centre_of_gravity = ideal_centre_of_gravity(i_18, m);
            clear_car_report(i_18, m);
            page_choice_1 = i_18;
            page_choice_2 = m;
            set_default_gears();
        }
    }
    teams[13].control = 2;
    give_teams_parts();
    roll_haggles();
    give_computer_assistants();
    for (i_18 = 0; i_18 < 0xe; i_18++) {
        work_out_departments(i_18);
    }
    for (i_18 = 0; i_18 < 0x10; i_18++) {
        commercial_managers[i_18].commission = (commercial_managers[i_18].ability >> 1) + 1;
    }
    teams[0].control = 1;
    teams[11].control = 2;
    teams[12].control = 2;
    teams[13].last_position = 0xd;
    teams[13].position = 0xd;
    teams[13].name = 0xd;
    for (i_18 = 0xd; i_18 < 0x20; i_18++) {
        designers[i_18].contract_left = 0;
        designers[i_18].contract_length = designers[i_18].contract_left;
        designers[i_18].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        designers[i_18].ability = rand() * 3 / 0x7fff;
        designers[i_18].morale = rand() * 3 / 0x7fff;
        designers[i_18].team = 0xd;
        mechanics[i_18].contract_left = 0;
        mechanics[i_18].contract_length = mechanics[i_18].contract_left;
        mechanics[i_18].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        mechanics[i_18].ability = rand() * 3 / 0x7fff;
        mechanics[i_18].morale = rand() * 3 / 0x7fff;
        mechanics[i_18].team = 0xd;
        engineers[i_18].contract_left = 0;
        engineers[i_18].contract_length = engineers[i_18].contract_left;
        engineers[i_18].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        engineers[i_18].ability = rand() * 3 / 0x7fff;
        engineers[i_18].morale = rand() * 3 / 0x7fff;
        engineers[i_18].team = 0xd;
        commercial_managers[i_18].contract_left = 0;
        commercial_managers[i_18].contract_length = commercial_managers[i_18].contract_left;
        commercial_managers[i_18].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        commercial_managers[i_18].ability = rand() * 3 / 0x7fff;
        commercial_managers[i_18].morale = rand() * 3 / 0x7fff;
        commercial_managers[i_18].team = 0xd;
    }
    name_every_chassis();
    for (i_18 = 0; i_18 < 0xd; i_18++) {
        for (m = 0; m < 0x13; m++) {
            chassis[i_18][0].condition[m] = 0x64;
            chassis[i_18][1].condition[m] = 0x64;
            chassis[i_18][2].condition[m] = 0x64;
        }
        for (m = 0; m < 0x1a; m++) {
            teams[i_18].sponsor_interest[m] = 0;
        }
    }
    roll_sponsor_wealth();
    clear_team_season();
    set_driver_teams();
    set_up_drivers();
    set_up_tracks();
    current_track = tracks[rules.season_tracks[0]];
    for (i_18 = 0; i_18 < 0xd; i_18++) {
        chassis[i_18][0].weight = chassis_parts_score(i_18, 0);
        chassis[i_18][1].weight = chassis_parts_score(i_18, 1);
        chassis[i_18][2].weight = chassis_parts_score(i_18, 2);
        set_ideal_suspension(i_18, 0);
        set_ideal_suspension(i_18, 1);
        set_ideal_suspension(i_18, 2);
        add_to_ledger(i_18, 1, 0);
        reset_chassis_test_laps(i_18);
        reset_engine_test_laps(i_18);
    }
    for (i_18 = 0; i_18 < 0x4e; i_18++) {
        drivers[i_18].helmet = helmet_e[i_18];
    }
    for (i_18 = 0; i_18 < 0xe; i_18++) {
        if (teams[i_18].control != 1) {
            for (m = 0; m < 3; m++) {
                while (gearbox_is_strong_enough(i_18, m, engines[teams[i_18].engine].horsepower) == 0) {
                    part_9 = newest_part(i_18, 2);
                    if ((unsigned char)part_count[2] - 1 > part_9) {
                        part_9++;
                        teams[i_18].part_owned[2][part_9] = (char)part_9;
                        chassis[i_18][m].part[2]++;
                    }
                    part_9 = newest_part(i_18, 6);
                    if ((unsigned char)part_count[6] - 1 > part_9) {
                        part_9++;
                        teams[i_18].part_owned[6][part_9] = (char)part_9;
                        chassis[i_18][m].part[6]++;
                    }
                }
                while (cooling_is_good_enough(i_18, m) == 0) {
                    this_component = (rand() << 2) / 0x7fff;
                    switch (this_component) {
                    case 0:
                        this_component = 0xb;
                        break;
                    case 1:
                        this_component = 0xc;
                        break;
                    case 2:
                        this_component = 0x11;
                        break;
                    default:
                        this_component = 1;
                        break;
                    }
                    part_9 = newest_part(i_18, this_component);
                    if (part_count[this_component] - 1 > part_9) {
                        part_9++;
                        teams[i_18].part_owned[this_component][part_9] = (char)part_9;
                        switch (this_component) {
                        case 0xb:
                            chassis[i_18][m].part[11]++;
                            break;
                        case 0xc:
                            chassis[i_18][m].part[12]++;
                            break;
                        case 0x11:
                            chassis[i_18][m].part[17]++;
                            break;
                        case 1:
                            chassis[i_18][m].part[1]++;
                            break;
                        }
                    }
                }
            }
        }
    }
    set_up_unknown_drivers();
    roll_new_driver_ratings();
}
