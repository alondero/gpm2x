/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Team records: the table at virtual address 0x0069eb30, saved to disk as one block.
 *
 * Offsets, widths and strides come from the exact code: run
 * `python tools/match_records.py teams`. Names come from on-screen labels, the
 * developer page FUN_004d3a40 and the documents named beside them. A member
 * called field_XXX or unknown_XXX is one whose meaning is not proven yet.
 */
#ifndef TEAM_H
#define TEAM_H

/* A signed deal for next season. FUN_00429910 fills it from the offer screen. */
struct contract {
    unsigned char person;               /* +0x00 index in the staff or driver table; 0x21 is nobody */
    int salary;                         /* +0x02 */
    unsigned char races;                /* +0x06 */
    int race_bonus;                     /* +0x08 a commercial manager's commission */
    int championship_bonus;             /* +0x0c */
    unsigned char age;                  /* +0x10 of a chief; invent_department_head makes up 20 to 40 */
    unsigned char ability;              /* +0x11 copied from the person's record */
    char name[30];                      /* +0x12 */
    unsigned char is_signed;            /* +0x30 the deal counts only when this is not zero */
    short races_until_start;            /* +0x32 races left in the contract of the driver being replaced */
};

/* One role's share of the manufacturing lines, set by FUN_00476650 (docs/CAR-COMPONENTS.md). */
struct line_share {
    short overall;                      /* +0x00 percent */
    short active_lines;                 /* +0x02 */
    short line[10];                     /* +0x04 percent, nine lines used */
};

/* Work on one manufacturing line, by the role that does it (docs/CAR-COMPONENTS.md). */
struct line_work {
    unsigned int design;                /* +0x00 */
    unsigned int engineering;           /* +0x04 */
    unsigned int mechanics;             /* +0x08 */
};

/* A department's output for the week (docs/FINANCE.md, FUN_004c1130). */
struct department {
    int output;                         /* +0x00 */
    int available;                      /* +0x04 spent by development; reset each race */
    int capacity;                       /* +0x08 */
};

/* One seat in a finished season, copied from the driver by FUN_004c2ff0. */
struct season_seat {
    short driver;                       /* +0x00 0xff is nobody */
    unsigned short position;            /* +0x02 in the drivers' championship */
    unsigned short points;              /* +0x04 */
    short wins;                         /* +0x06 */
};

struct season_result {
    struct season_seat seats[3];        /* +0x00 */
    short points;                       /* +0x18 */
    unsigned short position;            /* +0x1a 0 is champion */
};

/* A line of a test report: string 0x2723 to 0x272a or 0x3b40 to 0x3b4c. */
struct test_remark {
    unsigned short text;                /* +0x00 string number */
    short component;                    /* +0x02 the part string 0x2724 names */
};

/* The same as struct lap_time in lap.h. */
struct run_time {
    short unknown_00;                   /* +0x00 */
    short hours;                        /* +0x02 */
    short minutes;                      /* +0x04 9999 is none */
    short seconds;                      /* +0x06 */
    short fraction;                     /* +0x08 thousandths of a second */
    char unknown_0a[2];                 /* +0x0a */
};

/* One run of a test session. finish_test_run (0x004fc400) fills it and draw_test_report_page (0x004fb680) lists it.
 * A run can earn six remarks, two more than fit, so the original can write over was_completed and the bytes behind it. */
struct test_run {
    short driver;                       /* +0x00 index in drivers */
    char setup_name[10];                /* +0x02 file name of the set-up, without folder and extension */
    unsigned char remark_count;         /* +0x0c */
    struct run_time time;               /* +0x0e from last_lap_times when the run ends */
    struct test_remark remarks[4];      /* +0x1a */
    short was_completed;                /* +0x2a */
    char unknown_2c[8];                 /* +0x2c */
};

struct team {
    unsigned char name;                 /* +0x000 index in the team name table 0x0069e0f0 */
    unsigned char manager;              /* +0x001 index in the manager name table 0x0071d168 */
    unsigned char logo;                 /* +0x002 */
    unsigned char livery;               /* +0x003 0 is A in picture names such as tvs\tyreA.pcx */
    unsigned char own_number;           /* +0x004 place in the team table when the game starts */
    unsigned char engine;               /* +0x005 index in the engine table 0x0069def0 */
    unsigned char unread_006;           /* +0x006 0, 3 or 16 */
    unsigned char engine_seasons;       /* +0x007 seasons the engine contract runs, counting this one (FUN_00451a80) */
    unsigned char engine_races_left;    /* +0x008 */
    unsigned char previous_engine;      /* +0x009 "Engine: -1" */
    unsigned char older_engine;         /* +0x00a "Engine: -2" */
    unsigned char control;              /* +0x00b 0 computer, 1 player, 2 not in the championship */
    unsigned char tyre_supplier;        /* +0x00c 5 is none; docs/FINANCE.md for all four suppliers */
    char unknown_00d;                   /* +0x00d */
    unsigned char tyre_races;           /* +0x00e length of the contract */
    unsigned char tyre_races_left;      /* +0x00f */
    int tyre_cost;                      /* +0x010 per race */
    unsigned char parts_supplier;       /* +0x014 */
    unsigned char parts_renewal;        /* +0x015 10 drops parts_supplier after the race */
    char unknown_016[2];                /* +0x016 */
    unsigned char fuel_supplier;        /* +0x018 */
    char unknown_019;                   /* +0x019 */
    unsigned char fuel_races;           /* +0x01a */
    unsigned char fuel_races_left;      /* +0x01b */
    int fuel_cost;                      /* +0x01c per race */
    unsigned char security_adviser;     /* +0x020 5 is none */
    unsigned char security_races;       /* +0x021 */
    unsigned char security_races_left;  /* +0x022 */
    int security_cost;                  /* +0x024 per race */
    unsigned char home_circuit;         /* +0x028 "Home Site"; drivers and engine makers have one too */
    unsigned char home_country;         /* +0x029 */
    unsigned char facility_state[6];    /* +0x02a 1 being built, 2 built */
    unsigned char facility_races_left[6]; /* +0x030 until it is built */
    unsigned short chassis_year;        /* +0x036 season the new chassis is for */
    unsigned short chassis_work;        /* +0x038 */
    unsigned short chassis_work_needed; /* +0x03a */
    unsigned char chassis_percent;      /* +0x03c */
    unsigned char part_stage[19];       /* +0x03d by component; docs/CAR-COMPONENTS.md */
    unsigned short part_progress[19];   /* +0x050 */
    unsigned short part_progress_needed[19]; /* +0x076 */
    unsigned char part_allocation[19];  /* +0x09c percent of engineering work */
    unsigned char part_stages_needed[19]; /* +0x0af */
    unsigned char part_facility_hired[19]; /* +0x0c2 */
    unsigned char training_result[7];   /* +0x0d5 by area: 1 car, 2 driver, 3 pit stops, 4 distance, 5 improvements */
    unsigned char training_area;        /* +0x0dc */
    unsigned char test_laps;            /* +0x0dd laps for the next test, 3 to 100 */
    unsigned char tests_today;          /* +0x0de two at most */
    unsigned char races_since_test;     /* +0x0df at 4 the staff lose morale and it starts again */
    unsigned char technology_enquiries; /* +0x0e0 string 0x1edd: more only after the next race */
    unsigned char test_benefits;        /* +0x0e1 one bit for each test programme, strings 0x234b to 0x2350 */
    unsigned char test_went_wrong;      /* +0x0e2 1 when a car left the track; adds "not" to the post-test report */
    unsigned int insurance_premium[3];  /* +0x0e4 by seat; docs/FINANCE.md */
    int insurance_policy[3];            /* +0x0f0 by seat, bits */
    int insurance_cost;                 /* +0x0fc */
    unsigned char sponsor_time[26][6];  /* +0x100 by sponsor; [0] is the percentage of time given to it, string 0x1f44 */
    unsigned short sponsor_interest[26]; /* +0x19c by sponsor */
    int sponsor_income;                 /* +0x1d0 total signed (FUN_0047b0f0) */
    unsigned char sponsor_offers[26];   /* +0x1d4 offers made to each sponsor */
    unsigned char sponsor_count;        /* +0x1ee */
    unsigned char merchandising_time;   /* +0x1ef percent of the commercial department's time, string 0x1f47 */
    unsigned char sponsor[30];          /* +0x1f0 by place on the car; 0xff is empty */
    unsigned int sponsor_value[30];     /* +0x20e */
    unsigned char sponsor_races_left[30]; /* +0x286 */
    unsigned char sponsor_races[30];    /* +0x2a4 */
    unsigned char sponsor_is_one_off[30]; /* +0x2c2 by place on the car; books the money under One-off (finish_race) */
    unsigned char goods_state[20];      /* +0x2e0 merchandise: 0 sells, 0x1a costs, 0xff is empty */
    unsigned int goods_value[20];       /* +0x2f4 */
    unsigned char goods_races_left[20]; /* +0x344 */
    unsigned char goods_races[20];      /* +0x358 */
    struct line_share line_share[3];    /* +0x36c designer, engineer, mechanic */
    struct contract contracts[7];       /* +0x3b4 four chiefs, then three drivers */
    unsigned char line_progress[9];     /* +0x520 percent */
    struct line_work line_done[9];      /* +0x52a */
    struct line_work line_needed[9];    /* +0x596 */
    struct department mechanics;        /* +0x602 */
    struct department design;           /* +0x60e */
    struct department engineering;      /* +0x61a */
    unsigned char mechanics_refusals;   /* +0x626 times there was no time for the work; at 25 the mechanic loses morale */
    unsigned char designers_refusals;   /* +0x627 the same for the designer */
    unsigned char engineers_refusals;   /* +0x628 the same for the engineer */
    unsigned char best_part[19];        /* +0x629 highest part number reached, by component */
    unsigned char part_owned[19][16];   /* +0x63c by component and part number; 0x10 is empty */
    int last_merchandising_time;        /* +0x76c copy taken when the interest of the sponsors is worked out */
    unsigned char times_cheated;        /* +0x770 "Times Cheated" */
    unsigned char absent;               /* +0x771 not at this race (docs/RACE-CAR-STATE.md) */
    unsigned char dismissals;           /* +0x772 contracts bought out this season; people refuse to sign above 5 */
    unsigned char quality;              /* +0x773 0 is best */
    unsigned char scenario;             /* +0x774 short term contract chosen before the game starts, 1 to 5; 0 is a full career */
    unsigned char morale;               /* +0x775 "Team morale" */
    unsigned char position;             /* +0x776 in the championship, 0 leads */
    unsigned char successive_wins;      /* +0x777 "Successive wins" */
    unsigned char last_position;        /* +0x778 final position in the previous season */
    unsigned char championships;        /* +0x779 "Championships Won" */
    unsigned short races;               /* +0x77a "Races Participated" */
    unsigned short wins;                /* +0x77c "Total Wins" */
    unsigned short poles;               /* +0x77e "Pole Positions" */
    unsigned short total_points;        /* +0x780 "Total Points" */
    unsigned char season_wins;          /* +0x782 */
    unsigned char season_seconds;       /* +0x783 */
    unsigned char season_thirds;        /* +0x784 */
    unsigned char staff_talks[4][33];   /* +0x785 talks held, by job (designer, mechanic, engineer, commercial) and person */
    unsigned char driver_talks[109];    /* +0x809 */
    char unread_876[34];                /* +0x876 reset_game_data clears it */
    struct season_result history[10];   /* +0x898 */
    unsigned int loan;                  /* +0x9b0 "Loan amount" */
    unsigned int loan_borrow;           /* +0x9b4 "Borrow" */
    unsigned int loan_repay;            /* +0x9b8 "Repay" */
    unsigned int cash;                  /* +0x9bc "Cash in bank" */
    int loan_interest;                  /* +0x9c0 */
    int total_debt;                     /* +0x9c4 "Total Debt:" */
    unsigned int loan_races_left;       /* +0x9c8 */
    int loan_instalment;                /* +0x9cc next payment */
    int loan_remaining;                 /* +0x9d0 */
    int cash_last_race;                 /* +0x9d4 */
    int cash_last_season;               /* +0x9d8 */
    int quarter_opening_cash;           /* +0x9dc a quarter of the opening balance */
    unsigned char loan_rate;            /* +0x9e0 percent */
    int transport_cost;                 /* +0x9e2 */
    int unread_9e6;                     /* +0x9e6 reset_game_data sets 25000 */
    int race_ledger[32];                /* +0x9ea by category; docs/FINANCE.md */
    int year_ledger[32];                /* +0xa6a */
    unsigned char achievement_step;     /* +0xaea place of the points so far in the list in FUN_004108b0 */
    unsigned char achievement_level;    /* +0xaeb rises with achievement_step, 9 at most */
    unsigned short points;              /* +0xaec this season */
    unsigned char car_number[3];        /* +0xaee by seat */
    char race_driver[3];                /* +0xaf1 */
    unsigned short offences;            /* +0xaf4 caught spying; docs/CAR-COMPONENTS.md */
    unsigned short enquiries;           /* +0xaf6 teams already investigated, bits */
    short newest_chassis;               /* +0xaf8 season_built of the newest design */
    unsigned short chassis_test_laps;   /* +0xafa the newest chassis needs 300 */
    unsigned short engine_test_laps;    /* +0xafc a new engine needs 100 */
    char setup_name[3][66];             /* +0xafe */
    char unknown_bc4[2];                /* +0xbc4 */
    struct test_run tests[12];          /* +0xbc6 */
    short test_count;                   /* +0xe36 */
    short tyre_haggle;                  /* +0xe38 percent added in supplier talks */
    short fuel_haggle;                  /* +0xe3a */
    short parts_haggle;                 /* +0xe3c */
    short security_haggle;              /* +0xe3e */
    unsigned char parts_races;          /* +0xe40 length of the parts contract */
    unsigned char parts_races_left;     /* +0xe41 */
    int parts_cost;                     /* +0xe42 per race */
    unsigned char driver_championships; /* +0xe46 championships won by its drivers */
    unsigned char car_reports_for;      /* +0xe47 clear_old_car_reports compares it */
    unsigned char setup_is_known[6][3]; /* +0xe48 by setup item and seat: 1 after a lap with it, 0 when it changes */
    unsigned char difficulty;           /* +0xe5a */
    char unknown_e5b[29];               /* +0xe5b */
};

extern struct team teams[15];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int team_padding_0, team_padding_1, team_padding_2, team_padding_3, team_padding_4,
    team_padding_5;

#endif
