/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The calendar, the settings of a game and the rating bars.
 *
 * Starting values of the original program; see README.md in this folder for what the licence covers.
 */

/* How many parts exist for each component. */
unsigned char part_count[19] = {16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 7, 6, 16, 7, 7, 6, 2, 6, 2};

/* Bars of the letter x that show a rating. prepare_game_data shortens these texts in place, so they must be writable. */
unsigned char *short_rating_bars[5] = {
    "xxxxx",
    "xxxxx",
    "xxxxx",
    "xxxxx",
    "xxxxx"
};

unsigned char *rating_bars[10] = {
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx"
};

unsigned char *long_rating_bars[10] = {
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx",
    "xxxxxxxxxx"
};

/* The first 0x132 bytes of a saved game after its version (fn_004b00d0.c). */
struct game_settings {
    short unknown_00[4];                /* +0x000 */
    short current_year;                 /* +0x008 */
    int advice_seen[4];                 /* +0x00a one bit for each piece of advice */
    unsigned char winning_teams[40];    /* +0x01a these five by season */
    short team_points[40];              /* +0x042 */
    unsigned char winning_drivers[40];  /* +0x092 */
    unsigned char winning_driver_teams[40]; /* +0x0ba */
    short driver_points[40];            /* +0x0e2 */
};

struct game_settings game_settings = {{17, 0, 12, 4}, 1995};

struct game_choices {
    short currency;                     /* +0x00 0 dollars, 1 pounds, 2 yen */
    short unknown_02;                   /* +0x02 always 26 */
    short career_length;                /* +0x04 seasons */
    short difficulty;                   /* +0x06 */
    char time_control_minutes;          /* +0x08 */
    char unread_time_control_byte;      /* +0x09 */
    char time_limit_minutes;            /* +0x0a */
};

struct game_choices currency_choice = {0, 26, 40, 0};

unsigned int sponsor_money_total = 160000000;

/* Day and month of each race in the first season. */
unsigned char race_days[17] = {10, 31, 7, 28, 5, 19, 2, 16, 30, 14, 28, 11, 25, 8, 22, 13, 20};

unsigned char race_months[17] = {2, 2, 3, 3, 4, 4, 5, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9};

/* Days that start_season adds to race_days, by year modulo 4; all 0. It counts up to 17 races in a row of 12. */
char season_day_shifts[4][12] = {0};

/* Price of a trip for tests, from the country of the row to that of the column (country_names). 16 to 19 have no track. */
int testing_costs[21][21] = {
    {0, 120000, 120000, 120000, 80000, 40000, 120000, 40000, 120000, 120000, 80000, 120000, 120000, 120000, 120000, 40000, 0, 0, 0, 0, 120000},
    {120000, 0, 40000, 40000, 180000, 120000, 40000, 120000, 40000, 40000, 180000, 40000, 40000, 40000, 40000, 120000, 0, 0, 0, 0, 100000},
    {120000, 40000, 0, 40000, 180000, 120000, 40000, 120000, 40000, 40000, 180000, 40000, 40000, 40000, 40000, 120000, 0, 0, 0, 0, 100000},
    {120000, 40000, 40000, 0, 180000, 120000, 40000, 120000, 40000, 40000, 180000, 40000, 40000, 40000, 40000, 120000, 0, 0, 0, 0, 100000},
    {80000, 180000, 180000, 180000, 0, 80000, 180000, 80000, 180000, 180000, 40000, 180000, 180000, 180000, 180000, 80000, 0, 0, 0, 0, 100000},
    {40000, 120000, 120000, 120000, 80000, 0, 120000, 40000, 120000, 120000, 80000, 120000, 120000, 120000, 120000, 40000, 0, 0, 0, 0, 120000},
    {120000, 40000, 40000, 40000, 180000, 120000, 0, 120000, 40000, 40000, 180000, 40000, 40000, 40000, 40000, 120000, 0, 0, 0, 0, 100000},
    {40000, 120000, 120000, 120000, 80000, 40000, 120000, 0, 120000, 120000, 80000, 120000, 120000, 120000, 120000, 40000, 0, 0, 0, 0, 120000},
    {120000, 40000, 40000, 40000, 180000, 120000, 40000, 120000, 0, 40000, 180000, 40000, 40000, 40000, 40000, 120000, 0, 0, 0, 0, 100000},
    {120000, 40000, 40000, 40000, 180000, 120000, 40000, 120000, 40000, 0, 180000, 40000, 40000, 40000, 40000, 120000, 0, 0, 0, 0, 100000},
    {80000, 180000, 180000, 180000, 40000, 80000, 180000, 80000, 180000, 180000, 0, 180000, 180000, 180000, 180000, 80000, 0, 0, 0, 0, 100000},
    {120000, 40000, 40000, 40000, 180000, 120000, 40000, 120000, 40000, 40000, 180000, 0, 40000, 40000, 40000, 120000, 0, 0, 0, 0, 100000},
    {120000, 40000, 40000, 40000, 180000, 120000, 40000, 120000, 40000, 40000, 180000, 40000, 0, 40000, 40000, 120000, 0, 0, 0, 0, 100000},
    {120000, 40000, 40000, 40000, 180000, 120000, 40000, 120000, 40000, 40000, 180000, 40000, 40000, 0, 40000, 120000, 0, 0, 0, 0, 100000},
    {120000, 40000, 40000, 40000, 180000, 120000, 40000, 120000, 40000, 40000, 180000, 40000, 40000, 40000, 0, 120000, 0, 0, 0, 0, 100000},
    {40000, 120000, 120000, 120000, 80000, 40000, 120000, 40000, 120000, 120000, 80000, 120000, 120000, 120000, 120000, 0, 0, 0, 0, 0, 120000},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {120000, 100000, 100000, 100000, 100000, 120000, 100000, 120000, 100000, 100000, 100000, 100000, 100000, 100000, 100000, 120000, 0, 0, 0, 0, 0}
};

/* Dollars, by facility: to build, back when sold, and for each race. */
unsigned int facility_build_costs[6] = {250000, 500000, 1000000, 2000000, 2500000, 250000};

unsigned int facility_sale_values[6] = {100000, 300000, 500000, 1000000, 1000000, 100000};

unsigned int facility_running_costs[6] = {5000, 10000, 10000, 5000, 7000, 5000};

/* Top of each shelf of four components. The 19 components need five. */
int part_shelf_y[6] = {88, 157, 219, 283, 10, 400};

int has_setup_ideas = 1;
char shown_news_count = 0;
unsigned char more_news_waiting = 0;
unsigned char waiting_news_count = 0;
