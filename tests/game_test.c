/* The whole game without its window and without the player's files: everything but the entry point is linked in, so a
 * test can call any function of src/game/ and src/port/ and look at the variables of the game.
 *
 *     game_test functions    what the replacements in src/port/functions/ promise, one by one
 *     game_test save         a game that is written and read again is the same game
 *     game_test race         a race that the computer plays out, from a fixed random seed
 *     game_test career       three seasons from a fixed random seed
 *     game_test modern       the modern career beside the same seasons, and its saved games
 *
 * The last two compare whole tables with digests that were taken from this program. They stay the same as long as the
 * game rolls the same random numbers in the same order and does the same with them. When a change is meant to alter
 * the results, the test prints the new digests; put them in here and say in the commit why they changed.
 *
 * Texts are empty here, since they come from GPM2.EXE. A message box would wait for ever, so no team belongs to a player
 * where the game wants to tell the player something.
 */
#include <float.h>
#include <malloc.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "../src/modern/save.h"
#include "../src/platform/hud.h"
#include "../src/platform/options.h"
#include "../src/port/career.h"
#include "car.h"
#include "chassis.h"
#include "control.h"
#include "course.h"
#include "driver.h"
#include "engine.h"
#include "mail.h"
#include "network.h"
#include "network_state.h"
#include "news.h"
#include "result.h"
#include "rules.h"
#include "settings.h"
#include "sponsor.h"
#include "staff.h"
#include "team.h"
#include "track.h"

#define CARS 39
#define LENGTH(table) ((int)(sizeof(table) / sizeof((table)[0])))

extern char game_settings[], game_settings_end[], game_settings_at_start[];
extern char currency_choice[], currency_choice_end[], currency_choice_at_start[];
extern char game_folder[], last_file_name[];
extern int drive_before_save, drive_before_load;
extern char debug_kind_names[11][20], media_folder[], grouped_text[], currency_glyph, text_colour;
extern char target_weather, weather_now, car_incident[], ui_mode;
extern unsigned char session_type, season_number;
extern short track_points, track_path[], track_path_y[], first_finisher, laps_to_run, car_count, focus_car, race_index;
extern short leader_lap, cars_finished, race_view_on;
extern int control_count[], framebuffer, saved_screen, track_picture, panel_x, panel_y;
extern int control_sheet_mono, main_window;
void draw_panel_box(int x, int y, int tiles_across, int tiles_down, char *text);
void draw_split(int x, int width);
extern char regular_font[];
extern unsigned char *short_rating_bars[5], *rating_bars[10], *long_rating_bars[10];
extern unsigned char *ability_names[10], *morale_names[5], *supplier_bars[10];
void separate_rating_texts(void);
void draw_drop_down_button(int control, int line);
int draw_text();
void *hud_current_window_handle(void);
extern unsigned short race_flags;
extern unsigned char race_speed, said_qualifying_opening;
extern short ticks_between_cars, cars_on_track;
extern int session_over_ticks;

void allocate_race(void);
void keep_original_names(void);
void name_suppliers(void);
void set_part_scores(void);
void reset_game_data(void);
void start_season(void);
void start_new_season(void);
void play_out_race(void);
void race_step(void);
char finish_lap(int car);
unsigned int read_game(HFILE file);
unsigned int read_game_data(HFILE file);
int write_race_state(int file);
void read_race_state(HFILE file);
int find_driver(unsigned int team, unsigned int seat);

int book_payment(unsigned int team, int item, int amount);
int control_with_value(int value);
int count_assistants(int team, int role);
int debug_kind_name(int kind);
int draw_aligned_text(int text, int x, int y, char colour, int width, int flags);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_grouped_number(int number, int x, int y, int font);
int draw_money(int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_two_colour_text(int text, unsigned int text_2, unsigned char colour, unsigned char colour_2, unsigned int x,
                         unsigned int y, unsigned int font);
int find_department_head(unsigned int kind, unsigned int team);
int find_free_driver(void);
int find_media_folder(void);
int find_track_point(int x, int y);
int first_free_team(void);
int hire_assistant(unsigned int role, int person);
int newest_part(int team, int component);
void pit_course_from_picture(void);
int promote_assistant(int role, int person);
int race_strength(int car);
int redraw_text(unsigned int text, int x, int y, int width, unsigned int font);
int remove_link_player(int player);
char setup_is_extreme(int car);
int show_notice(int text, int kind, int answer);
unsigned int staff_salary(unsigned int kind, int person);
int straight_aids_bonus(int team, int seat);
int team_in_position(int position);
int write_game(int file);
int write_game_data(int file);
int save_or_load(int mode, char *name);
void play_wave_file(unsigned int unused_flag, const char *name);
void set_speech_path(const char *name);
extern char sound_after_speech[], speech_file_name[];
extern unsigned int mixer_loaded;

static int failures;

static void check(int passed, const char *what)
{
    printf("%s: %s\n", passed ? "ok" : "FAILED", what);
    failures += !passed;
}

static void same(int found, int expected, const char *what)
{
    printf("%s: %s", found == expected ? "ok" : "FAILED", what);
    if (found != expected) {
        printf(" (%d instead of %d)", found, expected);
        failures++;
    }
    printf("\n");
}

/* A new game as the program makes it before the title page, but for the pictures. */
static void new_game(int seed)
{
    memcpy(game_settings, game_settings_at_start, game_settings_end - game_settings);
    memcpy(currency_choice, currency_choice_at_start, currency_choice_end - currency_choice);
    allocate_race();
    keep_original_names();
    name_suppliers();
    set_part_scores();
    srand(seed);
    reset_game_data();
}

/* Digests ------------------------------------------------------------------------------------------------------- */

static unsigned int digest(const void *start, int size)
{
    const unsigned char *bytes = start;
    unsigned int value = 2166136261u; /* FNV-1a */

    while (size-- > 0) {
        value = (value ^ *bytes++) * 16777619u;
    }
    return value;
}

struct table {
    const char *name;
    const void *start;
    int size;
    unsigned int expected;
};

static void compare_tables(const char *when, const struct table *tables, int count)
{
    for (; count-- > 0; tables++) {
        unsigned int found = digest(tables->start, tables->size);
        printf("%s: %s, %s", found == tables->expected ? "ok" : "FAILED", when, tables->name);
        if (found != tables->expected) {
            printf(" (0x%08x instead of 0x%08x)", found, tables->expected);
            failures++;
        }
        printf("\n");
    }
}

/* One by one ---------------------------------------------------------------------------------------------------- */

static void check_money(void)
{
    teams[2].cash = 1000;
    teams[2].race_ledger[12] = 0;
    same(book_payment(2, 12, 300), 0, "an expense that the team can pay gives 0");
    same(teams[2].cash, 700, "an expense lowers the cash");
    same(teams[2].race_ledger[12], 300, "an expense goes into the ledger");
    book_payment(2, 9, 50);
    book_payment(2, 0x1c, 50);
    book_payment(2, 0x1e, 50);
    same(teams[2].cash, 850, "items up to 9, 28 and 30 are income");
    book_payment(2, 10, 50);
    same(teams[2].cash, 800, "item 10 is an expense");
    same(book_payment(2, 12, 5000), 3, "an expense that is too high gives 3");
    same(teams[2].cash, 0, "and leaves no cash");
}

static void check_staff(void)
{
    static const int kinds[4] = {4, 5, 6, 7};
    static short *assistants[4];
    static unsigned char *unemployed[4];
    int i, k;

    designers[3].salary = 104;
    engineers[3].salary = 105;
    mechanics[3].salary = 106;
    commercial_managers[3].salary = 107;
    for (i = 0; i < 33; i++) {
        designers[i].team = engineers[i].team = mechanics[i].team = commercial_managers[i].team = 14;
        designers[i].seasons_without_team = engineers[i].seasons_without_team = 0;
        mechanics[i].seasons_without_team = commercial_managers[i].seasons_without_team = 0;
    }
    /* A different person for each job, so that no job can answer for another. */
    designers[4].team = engineers[5].team = mechanics[6].team = commercial_managers[7].team = 1;
    assistants[0] = designers[4].assistants;
    assistants[1] = engineers[5].assistants;
    assistants[2] = mechanics[6].assistants;
    assistants[3] = commercial_managers[7].assistants;
    designers[8].team = designers[9].team = engineers[9].team = engineers[10].team = 13;
    mechanics[10].team = mechanics[11].team = commercial_managers[11].team = commercial_managers[12].team = 13;
    unemployed[0] = &designers[8].seasons_without_team;
    unemployed[1] = &engineers[9].seasons_without_team;
    unemployed[2] = &mechanics[10].seasons_without_team;
    unemployed[3] = &commercial_managers[11].seasons_without_team;
    for (k = 0; k < 4; k++) {
        printf("kind of staff %d\n", kinds[k]);
        same(staff_salary(kinds[k], 3), 100 + kinds[k], "salary");
        same(find_department_head(kinds[k], 1), 4 + k, "head of the department");
        for (i = 0; i < 5; i++) {
            assistants[k][i] = (short)(1 << i);
        }
        same(count_assistants(1, kinds[k]), 31, "all five grades of assistants count");
        *unemployed[k] = 2;
        same(promote_assistant(kinds[k], 4 + k), 8 + k, "the successor is out of work the longest");
        same(assistants[k][0], 0, "one assistant fewer");
        same(hire_assistant(kinds[k], 4 + k), 8 + k, "hiring ends with the same choice");
        same(assistants[k][0], 0, "and takes the new assistant at once");
    }
    same(staff_salary(9, 3), 9, "salary of an unknown kind is the kind");
    same(find_department_head(9, 1), 9, "head of an unknown kind is the kind");
    same(count_assistants(1, 9), 9, "assistants of an unknown kind are the kind");
    same(promote_assistant(9, 4), 9, "promotion in an unknown kind is the kind");
}

static void check_drivers_and_teams(void)
{
    int i, j;

    for (i = 0; i < 78; i++) {
        drivers[i].team = 1;
    }
    drivers[77].team = 5;
    same(find_free_driver(), 5, "without a free driver, the team of the last one");
    drivers[20].team = drivers[30].team = 14;
    for (i = 0; i < 13; i++) {
        for (j = 4; j < 7; j++) {
            teams[i].contracts[j].is_signed = 0;
        }
    }
    same(find_free_driver(), 20, "the first free driver");
    teams[3].control = 0;
    teams[3].contracts[4].is_signed = 1;
    teams[3].contracts[4].person = 20;
    same(find_free_driver(), 30, "a free driver without a contract for the next season comes first");
    drivers[30].team = 1;
    same(find_free_driver(), 20, "one with such a contract is better than none");

    for (i = 0; i < 13; i++) {
        teams[i].position = (unsigned char)(12 - i);
    }
    same(team_in_position(12), 0, "last in the championship");
    same(team_in_position(5), 7, "sixth in the championship");
    teams[12].position = 9;
    same(team_in_position(0), 9, "a position that no team has gives that of the last team");

    memset(teams[4].part_owned[6], 0x10, 16);
    same(newest_part(4, 6), -1, "no part");
    teams[4].part_owned[6][0] = 0;
    teams[4].part_owned[6][1] = 1;
    same(newest_part(4, 6), 1, "two parts");
    for (i = 0; i < 16; i++) {
        teams[4].part_owned[6][i] = (unsigned char)i;
    }
    same(newest_part(4, 6), 15, "all sixteen parts");
}

static void check_race_strength(void)
{
    struct driver *driver = &drivers[40];
    struct chassis *worn = &chassis[2][2]; /* what chassis[1][5] is, for team 1 and car 5 */
    int i;

    memset(&cars[5], 0, sizeof(cars[5]));
    cars[5].team = 1;
    cars[5].driver = -1;
    same(race_strength(5), 0, "a car without a driver has no strength");
    cars[5].driver = 40;
    cars[5].seat = 2;
    driver->quickness = 3;
    driver->experience = 4;
    driver->stamina = 1;
    driver->intelligence = 4;
    driver->reliability = 3;
    driver->wet_weather = 2;
    teams[1].quality = 5; /* the root of 4 * 4 * 4 is 8 */
    teams[1].control = 0;
    target_weather = 0;
    season_number = 1;
    chassis[1][2].season_built = 1;
    same(race_strength(5), 20, "6 + 4 - 1 + 2 + 1 + 8");
    target_weather = 2;
    same(race_strength(5), 24, "rain counts skill in the wet twice");
    target_weather = 0;
    chassis[1][2].season_built = 0;
    same(race_strength(5), -30, "an old chassis costs 50");
    chassis[1][2].season_built = 1;
    teams[1].quality = 0;
    driver->quickness = 14;
    same(race_strength(5), 50, "more than 55 is cut to 50"); /* 28 + 4 - 1 + 2 + 1 + 27 */

    /* The player's team also counts the worst part. The original looks at the car's number as if it were the seat. */
    driver->quickness = 3;
    teams[1].quality = 5;
    teams[1].control = 1;
    for (i = 0; i < 19; i++) {
        worn->condition[i] = 100;
    }
    same(race_strength(5), 20, "perfect parts cost nothing");
    worn->condition[0] = 40;
    same(race_strength(5), 20, "nor does a part of 40 percent");
    worn->condition[0] = 39;
    same(race_strength(5), 0, "one of 39 costs 20");
    driver->quickness = 4;
    worn->condition[0] = 5;
    same(race_strength(5), 2, "one of 5 as well");
    worn->condition[0] = 4;
    same(race_strength(5), 0, "one of 4 leaves nothing");
}

static void check_setup(void)
{
    struct chassis *own = &chassis[2][1];
    int i;

    memset(&cars[7], 0, sizeof(cars[7]));
    cars[7].team = 2;
    cars[7].seat = 1;
    session_type = 5;
    own->brake_balance = 50;
    own->tyre_pressure = 90;
    same(setup_is_extreme(7), 0, "a usual setup");
    own->brake_balance = 81;
    same(setup_is_extreme(7), 1, "brakes too far to the front");
    session_type = 4;
    same(setup_is_extreme(7), 0, "the warm up does not mind");
    session_type = 5;
    own->brake_balance = 29;
    same(setup_is_extreme(7), 1, "brakes too far to the back");
    own->brake_balance = 30;
    own->tyre_pressure = 9;
    same(setup_is_extreme(7), 1, "tyres too soft");
    own->tyre_pressure = 171;
    same(setup_is_extreme(7), 1, "tyres too hard");
    own->tyre_pressure = 170;
    same(setup_is_extreme(7), 0, "the last pressure that is allowed");

    for (i = 0; i < 9; i++) {
        teams[2].line_progress[i] = (unsigned char)(10 * (i + 1));
    }
    own->driver_aids = 0;
    same(straight_aids_bonus(2, 1), 0, "no driver aids, no bonus");
    own->driver_aids = 1 << 2;
    same(straight_aids_bonus(2, 1), 7, "aid 2 gives its progress and 4");
    own->driver_aids = 1 << 5;
    same(straight_aids_bonus(2, 1), 6, "aid 5 gives its progress");
    own->driver_aids = 1 << 5 | 1 << 6;
    same(straight_aids_bonus(2, 1), 9, "aid 6 gives its progress and 2, and takes the place of aid 5");
    own->driver_aids = 1 << 1;
    cars[7].laps_since_pit = 1;
    same(straight_aids_bonus(2, 1), 2, "aid 1 helps in the first lap after a stop");
    cars[7].laps_since_pit = 2;
    same(straight_aids_bonus(2, 1), 0, "and not later");
}

static void make_file(const char *name)
{
    fclose(fopen(name, "wb"));
}

/* The game folder has the folders of the CD: wal, wav and spchexc. */
static void check_sound_files(void)
{
    char before[MAX_PATH], folder[MAX_PATH];

    GetCurrentDirectoryA(sizeof(before), before);
    GetTempPathA(sizeof(folder) - 20, folder);
    strcat(folder, "gpm2x_sounds");
    CreateDirectoryA(folder, NULL);
    SetCurrentDirectoryA(folder);
    CreateDirectoryA("wal", NULL);
    CreateDirectoryA("wav", NULL);
    make_file("wal\\both.wav");
    make_file("wav\\both.wav");
    make_file("wal\\small.wav");
    make_file("here.wav");

    settings.game_options = 1;
    play_wave_file(0, "both.wav");
    check(_stricmp(sound_after_speech, "wal\\both.wav") == 0, "music comes from the folder wal");
    settings.game_options = 3;
    play_wave_file(0, "both.wav");
    check(_stricmp(sound_after_speech, "wav\\both.wav") == 0, "better music comes from the folder wav");
    play_wave_file(0, "small.wav");
    check(_stricmp(sound_after_speech, "wal\\small.wav") == 0, "what is only in wal is played from there");
    play_wave_file(0, "here.wav");
    check(_stricmp(sound_after_speech, "here.wav") == 0, "a file in the game folder itself comes first");
    mixer_loaded = 0;
    set_speech_path("1.wav");
    check(_stricmp(speech_file_name, "spchexc\\1.wav") == 0, "speech comes from the folder spchexc");

    DeleteFileA("wal\\both.wav");
    DeleteFileA("wav\\both.wav");
    DeleteFileA("wal\\small.wav");
    DeleteFileA("here.wav");
    RemoveDirectoryA("wal");
    RemoveDirectoryA("wav");
    SetCurrentDirectoryA(before);
    RemoveDirectoryA(folder);
}

/* reset_game_data reads past its table of 48 ids. That does no harm, because the others are numbered afterwards. */
static void check_driver_ids(void)
{
    int i, wrong = 0;

    new_game(1);
    for (i = 48; i < 78; i++) {
        wrong += drivers[i].id != i;
    }
    same(drivers[47].id, 0xf, "the last driver with an id from the table");
    same(wrong, 0, "wrong ids among drivers 48 to 77");
}

static void check_network_players(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        strcpy(link_machines[i].team_name, "");
        link_players[i].number = (short)(10 + i);
        link_players[i].is_host = i == 0;
    }
    same(first_free_team(), 0, "every team is free");
    strcpy(link_machines[0].team_name, "Williams");
    strcpy(link_machines[2].team_name, "Benetton");
    same(first_free_team(), 2, "two teams are taken");

    network.players = 3;
    network.player = 2;
    same(remove_link_player(3), -1, "there is no fourth player");
    same(remove_link_player(0), 3, "the first player leaves; the caller lowers the number");
    check(link_players[0].number == 11 && link_players[1].number == 12, "the others move up");
    same(link_players[0].is_host, 1, "the new first player is the host");
    same(network.player, 1, "this computer's player moves up as well");
    network.players = network.player = 0;
}

int existing_link_service(int wanted, int count);

/* Without a kind that exists, the size of the blocks of a file stays 0 and the host sends empty ones for ever. */
static void check_link_choice(void)
{
    check(existing_link_service(1, 1) == 0, "a new player gets the only kind of connection, not the second one");
    check(existing_link_service(1, 2) == 1, "a kind of connection that exists is kept");
}

static void check_small_searches(void)
{
    static const int kinds[10] = {1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200};
    int i;

    for (i = 0; i < 3; i++) {
        page_controls[i].value = 50 + i;
    }
    control_count[0] = 3;
    same(control_with_value(51), 1, "the control with a value");
    same(control_with_value(60), 3, "no control has the value");
    control_count[0] = 0;

    for (i = 0; i < 10; i++) {
        same(debug_kind_name(kinds[i]), (int)debug_kind_names[i], "name of a kind of debug text");
    }
    same(debug_kind_name(0xc), (int)debug_kind_names[10], "name of several kinds");
    same(*(char *)debug_kind_name(0x400), 0, "an unknown kind has an empty name");

    /* The points lie two apart, x and y in tables of their own that overlap (src/game/variables.asm). */
    track_points = 6;
    for (i = 0; i < 6; i += 2) {
        track_path[i] = (short)(100 + i);
        track_path_y[i] = (short)(200 + i);
    }
    same(find_track_point(102, 202), 2, "a point of the track");
    same(find_track_point(102, 204), 6, "a point beside the track gives the number of points");

    media_folder[0] = 'X';
    same(find_media_folder(), 1, "the files are always found");
    same(media_folder[0], 0, "in the current folder");

    ui_mode = 0xa;
    same(show_notice(0, 0, 0), 0, "no notice over a panel");
    ui_mode = 0;
}

/* The pictures of the letters are empty here, but their widths are part of the program. */
static void check_texts(void)
{
    int text = (int)"HHHH", width;

    framebuffer = (int)calloc(480, 640);
    saved_screen = (int)calloc(480, 640);
    control_sheet_mono = (int)calloc(0x60, 0x1a * 0x1a); /* the letters of font 9 */
    width = draw_panel_text(text, 0, 0, 0, 1) - panel_x;
    check(width > 0 && width % 4 == 0, "four letters are four times as wide as one");
    same(text_colour, 1, "a text on a panel sets its colour");
    panel_x = 30;
    panel_y = 40;
    same(draw_panel_text(text, 100, 100, 0, 1), 130 + width, "a text on a panel ends where it should");
    same(draw_centred_text(text, 200, 100, 0), 200 - width / 2 + width, "a centred text");
    same(draw_two_colour_text(text, text, 3, 4, 100, 100, 0), 103 + 2 * width, "two texts in two colours, 3 apart");
    same(text_colour, 4, "the second colour stays");
    width = draw_aligned_text(text, 100, 100, 5, 0, 0) - 100;
    check(width > 0, "a text at the left");
    same(draw_aligned_text(text, 300, 100, 5, 0, 2), 300, "a text at the right ends there");
    same(draw_aligned_text(text, 300, 100, 5, 0, 4), 300 - width / 2 + width, "a text in the middle");

    draw_grouped_number(7, 10, 10, 0);
    check(strcmp(grouped_text, "7") == 0, "7");
    draw_grouped_number(123, 10, 10, 0);
    check(strcmp(grouped_text, "123") == 0, "123");
    draw_grouped_number(1234567, 10, 10, 0);
    check(strcmp(grouped_text, "1,234,567") == 0, "1,234,567");
    currency_glyph = '$';
    same(draw_money((int)"", 1000, 100, 100, 0), draw_two_colour_text((int)"$1,0", (unsigned int)"00", 1, 1, 100, 100, 0) - 3,
         "money is as wide as its text");
    width = draw_panel_text(text, 0, 0, 0, 1) - panel_x;
    same(redraw_text(text, 100, 100, 5, 0), 100 + width, "a text that replaces another");
}

/* prepare_game_data writes stars over the texts of these tables, so no two may share one. */
static void check_rating_texts(void)
{
    unsigned char **tables[6] = {short_rating_bars, rating_bars, long_rating_bars, ability_names, morale_names, supplier_bars};
    int counts[6] = {5, 10, 10, 10, 5, 10};
    unsigned char *all[50];
    int i, k, used = 0, shared = 0;

    separate_rating_texts();
    for (i = 0; i < 6; i++) {
        for (k = 0; k < counts[i]; k++) {
            all[used++] = tables[i][k];
        }
    }
    for (i = 0; i < 50; i++) {
        for (k = 0; k < i; k++) {
            shared += all[i] == all[k];
        }
    }
    same(shared, 0, "every rating has a text of its own");
    check(strcmp((char *)ability_names[8], "Outstanding") == 0, "with what it said before");
}

/* Draws a rating with the modern interface and counts the pixels that are cream, as the stars are and white letters are not. */
static int cream_pixels(int in_button)
{
    static DWORD pixels[640 * 460];
    RECT all = {0, 0, 640, 460};
    HDC dc = CreateCompatibleDC(NULL);
    int i, found = 0;

    hud_clear(hud_current_window_handle());
    if (in_button) {
        draw_drop_down_button(0, 1);
    } else {
        draw_text((int)"\x80\x80", 100, 50, 0);
    }
    memset(pixels, 0, sizeof(pixels));
    hud_render(hud_current_window_handle(), dc, pixels, 640, 460, &all, 640, 460, 1);
    DeleteDC(dc);
    for (i = 0; i < 640 * 460; i++) {
        int red = pixels[i] >> 16 & 255, blue = pixels[i] & 255;
        found += red > 200 && red - blue > 25;
    }
    return found;
}

/* Ratings are texts of stars, the letters 0x80 to 0x83 of the game's font, which no font of Windows has. */
static void check_stars(void)
{
    char *star = regular_font + 0x60 * 0x100, *page = calloc(480, 640);

    framebuffer = (int)page;
    saved_screen = (int)calloc(480, 640);
    memset(star, 0xb, 0x100);
    check(draw_text((int)"\x80\x80\x81", 100, 50, 0) == 100 + 14 + 14 + 7, "the original's stars");
    check(page[52 * 640 + 105] == 0xb && page[52 * 640 + 119] == 0xb, "are drawn as pixels");
    memset(star, 0, 0x100);

    main_window = 0x23456; /* the display list is kept by window; nothing asks Windows about this one */
    remove("stars.ini");
    SetEnvironmentVariableA("GPM2X_INI", "stars.ini");
    load_options();
    memset(page, 0, 640 * 480);
    check(draw_text((int)"\x80\x80\x81", 100, 50, 0) == 100 + 14 + 14 + 7, "drawn stars are as wide");
    strcpy((char *)short_rating_bars[1], "\x80\x80");
    memset(&page_controls[0], 0, sizeof(page_controls[0]));
    page_controls[0].left = 100;
    page_controls[0].top = 50;
    page_controls[0].right = 100 + 6 * 0x20;
    page_controls[0].value = 2;
    ui_mode = 0xb;
    check(cream_pixels(0) > 60, "a rating shows stars");
    check(cream_pixels(1) > 60, "a rating in a drop-down button shows stars, not the letters of another font");
    set_option(OPTION_MODERN_ICONS, 0);
    check(cream_pixels(0) > 60, "also without the drawn icons, since the panels would hide the pixels");
    remove("stars.ini");
}

static void check_pit_lane(void)
{
    unsigned char *picture = (unsigned char *)track_picture;
    int i;

    /* A line to the right from the pit entry: heading 3, one place to stop, the mark of the pit exit, and its end. */
    memset(picture, 0, 0x47b80);
    course.pit_entry = 4;
    course.points[4].x = 100;
    course.points[4].y = 50;
    course.pit_point_count = 0;
    picture[50 * 640 + 101] = 0x64;
    picture[50 * 640 + 102] = 0x6e;
    picture[50 * 640 + 103] = 0x69;
    picture[50 * 640 + 104] = 0x6e;
    picture[50 * 640 + 105] = 0x73;
    pit_course_from_picture();
    same(course.pit_point_count, 4, "the pit lane has four points");
    same(course.pit_places[0], 2, "the third is a place to stop");
    for (i = 0; i < 4; i++) {
        check(course.pit_points[i].x == 101 + i && course.pit_points[i].y == 50 && course.pit_points[i].heading == 3,
              "a point of the pit lane");
    }
}

/* Outside a race, race_step writes the position of a car number 39, which does not exist. In the memory behind the cars
 * that hits the header of the next block, and Windows ends the game in qualifying. */
static void check_step_of_qualifying(void)
{
    enum { BEHIND = 2 * sizeof(struct car) };
    struct car *real = cars;
    int size = (int)_msize(real), i, changed = 0;
    unsigned char *copy = malloc(size + BEHIND);
    unsigned char session_before = session_type, speed_before = race_speed, said_before = said_qualifying_opening;
    unsigned short flags_before = race_flags;
    short view_before = race_view_on, count_before = car_count, on_track_before = cars_on_track;
    short ticks_before = ticks_between_cars;
    int over_before = session_over_ticks;

    memset(copy, 0, size);
    memset(copy + size, 0xAA, BEHIND);
    cars = (struct car *)copy;
    for (i = 0; i < CARS; i++) {
        cars[i].team = (short)(i / 3);
        cars[i].seat = (unsigned char)(i % 3);
        cars[i].state = CAR_IN_GARAGE;
        cars[i].status = STATUS_QUALIFYING;
    }
    session_type = 2;
    race_flags = 0;
    race_view_on = 1;
    race_speed = 5; /* one step */
    car_count = CARS;
    cars_on_track = ticks_between_cars = session_over_ticks = 0;
    said_qualifying_opening = 1;
    race_step();
    for (i = 0; i < BEHIND; i++) {
        changed += copy[size + i] != 0xAA;
    }
    same(changed, 0, "bytes behind the cars that a step of qualifying changes");
    cars = real;
    free(copy);
    session_type = session_before;
    race_speed = speed_before;
    said_qualifying_opening = said_before;
    race_flags = flags_before;
    race_view_on = view_before;
    car_count = count_before;
    cars_on_track = on_track_before;
    ticks_between_cars = ticks_before;
    session_over_ticks = over_before;
}

/* The original shades a strip over the box of a panel, title included, and writes the title at its left. The HD box has
 * to go as well, or the title is there twice. Runs last, because it reads the options. */
static void check_strip_over_panel(void)
{
    static const char ini[] = ".\\game_test_strip.ini";
    enum { WIDTH = 640, HEIGHT = 460, GREY = 0x00808080 };
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), WIDTH, -HEIGHT, 1, 32, BI_RGB}};
    RECT shown = {0, 0, WIDTH, HEIGHT};
    HDC dc = CreateCompatibleDC(NULL);
    DWORD *pixels = NULL;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, (void **)&pixels, NULL, 0);
    HGDIOBJ old = SelectObject(dc, bitmap);
    int kept_window = main_window, kept_framebuffer = framebuffer, kept_saved = saved_screen;
    int i, step, changed[2] = {0, 0};

    SetEnvironmentVariableA("GPM2X_INI", ini);
    load_options();
    main_window = 0x12345;
    framebuffer = (int)calloc(480, 640);
    saved_screen = (int)calloc(480, 640);
    draw_panel_box(15, 34, 19, 11, "CUSTOMISE: TEAMS"); /* as on the page Customise Teams */
    for (step = 0; step < 2; step++) {
        if (step == 1) {
            draw_split(15 + 7, 19 * 32 - 14);
        }
        for (i = 0; i < WIDTH * HEIGHT; i++) {
            pixels[i] = GREY;
        }
        hud_render((HWND)(INT_PTR)main_window, dc, pixels, WIDTH, HEIGHT, &shown, WIDTH, HEIGHT, 0);
        GdiFlush();
        for (i = 0; i < WIDTH * HEIGHT; i++) {
            changed[step] += pixels[i] != GREY;
        }
    }
    check(changed[0] > 0, "a panel has an HD box");
    same(changed[1], 0, "the strip of a page takes the HD box and its title away");

    hud_close_window((HWND)(INT_PTR)main_window);
    free((void *)framebuffer);
    free((void *)saved_screen);
    main_window = kept_window;
    framebuffer = kept_framebuffer;
    saved_screen = kept_saved;
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
    DeleteFileA(ini);
}

static void check_functions(void)
{
    new_game(1);
    check_money();
    check_staff();
    check_drivers_and_teams();
    check_race_strength();
    check_setup();
    check_network_players();
    check_sound_files();
    check_driver_ids();
    check_link_choice();
    check_small_searches();
    check_texts();
    check_pit_lane();
    check_step_of_qualifying();
    check_rating_texts();
    check_stars(); /* late: from here on the options are those of a new player */
    check_strip_over_panel();
}

/* Saved games --------------------------------------------------------------------------------------------------- */

/* A game saved during a race weekend. The original makes room for 39 cars and reads as many bytes as the file says, so
 * a file with more would write past them. The sizes are those of the original. */
static void check_save_of_race(void)
{
    enum { CARS_SIZE = 60138, FILE_SIZE = 78808 };
    static const char name[] = "game_test_race.gps";
    unsigned char *saved = malloc(CARS_SIZE);
    unsigned short size = 0;
    HFILE file;
    int i;

    same(CARS * sizeof(struct car), CARS_SIZE, "size of 39 cars");
    allocate_race();
    for (i = 0; i < CARS_SIZE; i++) {
        saved[i] = (unsigned char)(i * 7 + i / 256);
    }
    memcpy(cars, saved, CARS_SIZE);
    laps_to_run = 58;
    file = _lcreat(name, 0);
    check(file != HFILE_ERROR, "the file of a race is made");
    same(write_race_state(file), 1, "the state of the race is written");
    same(_llseek(file, 0, FILE_CURRENT), FILE_SIZE, "size of the state of a race");
    _llseek(file, 4, FILE_BEGIN);
    _lread(file, &size, 2);
    same(size, CARS_SIZE, "size of the cars in the file");
    _lclose(file);
    same(write_race_state(HFILE_ERROR), 0, "a state that cannot be written gives 0");

    memset(cars, 0, CARS_SIZE);
    laps_to_run = 0;
    file = _lopen(name, OF_READ);
    read_race_state(file);
    same(_llseek(file, 0, FILE_CURRENT), FILE_SIZE, "all of the state is read");
    _lclose(file);
    DeleteFileA(name);
    check(memcmp(cars, saved, CARS_SIZE) == 0, "the cars of the race");
    same(laps_to_run, 58, "the laps of the race");
    free(saved);
}

static void check_save(void)
{
    static const char name[] = "game_test.gps";
    static struct driver saved_drivers[78];
    static struct chassis saved_chassis[15][3];
    static struct track saved_tracks[20];
    static struct sponsor saved_sponsors[26];
    int i, wrong = 0;
    HFILE file;

    new_game(7);
    season_number = 3;
    race_index = 11;
    memcpy(saved_drivers, drivers, sizeof(saved_drivers));
    memcpy(saved_chassis, chassis, sizeof(saved_chassis));
    memcpy(saved_tracks, tracks, sizeof(saved_tracks));
    memcpy(saved_sponsors, sponsors, sizeof(saved_sponsors));
    file = _lcreat(name, 0);
    check(file != HFILE_ERROR, "the file is made");
    check(write_game(file) != 0, "the names and people are written");
    check(write_game_data(file) != 0, "the state of the game is written");
    same(_llseek(file, 0, FILE_CURRENT), 187651, "size of the file");
    _lclose(file);
    same(write_game(HFILE_ERROR), 0, "a file that cannot be written gives 0");
    same(write_game_data(HFILE_ERROR), 0, "and 0 for the second part");

    new_game(8);
    season_number = 0;
    race_index = 0;
    check(memcmp(saved_drivers, drivers, sizeof(saved_drivers)) != 0, "another game has other drivers");
    file = _lopen(name, OF_READ);
    check(read_game(file) != 0, "the names and people are read");
    check(read_game_data(file) != 0, "the state of the game is read");
    _lclose(file);
    DeleteFileA(name);
    same(season_number, 3, "season");
    same(race_index, 11, "race");
    check(memcmp(saved_chassis, chassis, 0x17a0) == 0, "chassis");
    check(memcmp(saved_tracks, tracks, sizeof(saved_tracks)) == 0, "tracks");
    check(memcmp(saved_sponsors, sponsors, 0x2a4) == 0, "sponsors");
    for (i = 0; i < 78; i++) {
        wrong += memcmp(&drivers[i].character, &saved_drivers[i].character, 12) != 0 || drivers[i].age != saved_drivers[i].age
              || drivers[i].team != saved_drivers[i].team || drivers[i].salary != saved_drivers[i].salary
              || drivers[i].asking_price != saved_drivers[i].asking_price || drivers[i].wins != saved_drivers[i].wins;
    }
    same(wrong, 0, "drivers that differ");

    /* The original never sets the drives that save_or_load returns to; its runtime only failed the change. Today's
     * runtime ends the game when it is asked for a drive outside A to Z. */
    {
        char before[MAX_PATH], game[MAX_PATH], name[] = "game_test_auto.gps";
        int saved;

        GetCurrentDirectoryA(sizeof(before), before);
        strcpy(game_folder, before);
        strcpy(last_file_name, "none");
        drive_before_save = drive_before_load = 0;
        saved = save_or_load(1, name);
        same(saved, 0, "a save with no drive to return to succeeds");
        check(GetFileAttributesA(name) != INVALID_FILE_ATTRIBUTES, "the saved game is written");
        check(GetCurrentDirectoryA(sizeof(game), game) != 0 && _stricmp(game, before) == 0,
              "the folder is the same afterwards");
        DeleteFileA(name);
        DeleteFileA("squash.sss");
    }

    check_save_of_race();
}

/* Whole games from a seed --------------------------------------------------------------------------------------- */

/* Two cars of each team on the grid of the first race, in the order of the teams. */
static int put_cars_on_grid(void)
{
    int car, starters = 0;

    session_type = 5;
    race_view_on = 1;
    session_track = current_track = tracks[rules.season_tracks[race_index]];
    laps_to_run = session_track.laps;
    car_count = CARS;
    first_finisher = -1;
    target_weather = weather_now = 0;
    memset(cars, 0, CARS * sizeof(cars[0]));
    for (car = 0; car < CARS; car++) {
        cars[car].team = (short)(car / 3);
        cars[car].seat = (unsigned char)(car % 3);
        cars[car].driver = (short)(find_driver(car / 3, car % 3) - 1);
        cars[car].lap_target = laps_to_run;
        cars[car].pace = cars[car].fuel_mix = cars[car].tyre_use = 23;
        cars[car].tyres[0].compound = 9;
        cars[car].tyres[0].condition = 100;
        cars[car].stability = 100;
        cars[car].fuel_laps = 20;
        cars[car].best_minutes = 9999;
        if (car % 3 == 2 || teams[car / 3].control == 2) {
            cars[car].state = CAR_NOT_IN_SESSION;
            cars[car].status = STATUS_CANNOT_START;
            cars[car].grid_slot = cars[car].position = 99;
        }
        else {
            cars[car].state = CAR_RUNNING;
            cars[car].status = STATUS_RACE;
            cars[car].qualifying_minutes = 1;
            cars[car].qualifying_seconds = (short)(20 + starters / 4);
            cars[car].grid_slot = cars[car].position = (short)starters++;
        }
    }
    return starters;
}

/* The result rows in use, as far as the game fills them. add_race_time (FUN_00522da0) sets the members before
 * unread_10 and copies the rest from whatever was on the stack. */
static const struct finisher_list *filled_finishers(void)
{
    static struct finisher_list filled;
    int i;

    filled.count = race_finishers.count;
    for (i = 0; i < race_finishers.count; i++) {
        memcpy(&filled.rows[i], &race_finishers.rows[i], offsetof(struct finisher, unread_10));
    }
    return &filled;
}

static void check_race(void)
{
    int starters, i, best = 0, wrong = 0;

    new_game(7);
    starters = put_cars_on_grid();
    play_out_race();
    same(race_finishers.count, starters, "every car that started is in the result");
    for (i = 0; i < race_finishers.count; i++) {
        best = max(best, race_finishers.rows[i].laps);
        wrong += i > 0 && race_finishers.rows[i].laps > race_finishers.rows[i - 1].laps;
    }
    same(best, laps_to_run, "somebody went the whole distance");
    same(wrong, 0, "cars with more laps than the one in front");
    {
        const struct table tables[] = {
            {"result", filled_finishers(), sizeof(race_finishers), 0xc4632e27},
            {"race times", race_times, sizeof(race_times), 0x8154439c},
            {"cars", cars, CARS * sizeof(cars[0]), 0x28817761},
            {"chassis", chassis, sizeof(chassis), 0x6ce2e311},
        };
        compare_tables("after the race", tables, LENGTH(tables));
        same(rand(), 31235, "the next random number");
    }

    /* The leader ends the last lap. */
    new_game(7);
    starters = put_cars_on_grid();
    race_finishers.count = 0;
    cars_finished = 0;
    focus_car = 1;
    for (i = 0; i < CARS; i++) {
        cars[i].lap = (unsigned char)laps_to_run;
        cars[i].laps_since_pit = 10;
        cars[i].lap_minutes = 1;
        cars[i].lap_seconds = 30;
    }
    leader_lap = laps_to_run;
    same(finish_lap(3), 1, "the race ends for the car that ends the last lap");
    same(first_finisher, 3, "it is the winner");
    same(cars[3].lap, laps_to_run, "the lap after the race does not count");
    wrong = 0;
    for (i = 0; i < CARS; i++) {
        wrong += cars[i].status == STATUS_RACE && cars[i].state != CAR_FINISHED;
    }
    same(wrong, 0, "cars that are still racing");

    /* An ordinary lap in the middle of the race. */
    put_cars_on_grid();
    cars[4].lap = 10;
    cars[4].laps_left = 30;
    cars[4].laps_since_pit = 5;
    cars[4].lap_minutes = 1;
    cars[4].lap_seconds = 25;
    cars[4].lap_fraction = 500;
    race_times[4].time[HOURS] = 0;
    race_times[4].time[MINUTES] = 59;
    race_times[4].time[SECONDS] = 40;
    race_times[4].time[FRACTION] = 700;
    leader_lap = 20;
    same(finish_lap(4), 0, "the race goes on");
    same(cars[4].lap, 11, "one lap more");
    same(cars[4].laps_left, 29, "one lap less to go");
    same(cars[4].laps_since_pit, 6, "one lap more since the stop");
    check(cars[4].race_hours == 1 && cars[4].race_minutes == 1 && cars[4].race_seconds == 6 && cars[4].race_fraction == 200,
          "0:59:40.700 and 1:25.500 are 1:01:06.200");
    same(finish_lap(4), 0, "the line is crossed again at once");
    same(cars[4].lap, 11, "and that is no lap");
}

static void check_career(void)
{
    int i, season;

    new_game(7);
    for (i = 0; i < 13; i++) {
        if (teams[i].control == 1) {
            teams[i].control = 0;
        }
    }
    for (season = 0; season < 3; season++) {
        static const unsigned int expected[3][10] = { /* in the order of the tables below, then the random number */
            {0xf9a29e6f, 0x411eb1e6, 0x5f31967e, 0xb6d2fd43, 0x9d86bae7,
             0x32e70f7d, 0x380e6229, 0x978b7ab5, 0x93e37b08, 14622},
            {0xc4b75b15, 0x185c1744, 0xf947fe84, 0x4e9a3ada, 0x099a15d6,
             0x25800112, 0x87d19b7d, 0xad29c925, 0x6489b8ec, 10812},
            {0x340c77a9, 0xf51f18b2, 0x820fff50, 0x1d277b27, 0xb16282e6,
             0x23fcc0f6, 0xaa9e1fe5, 0x171aa0e5, 0xf3790ff9, 16824},
        };
        const struct table tables[] = {
            {"teams", teams, sizeof(teams), expected[season][0]},
            {"drivers", drivers, sizeof(drivers), expected[season][1]},
            {"chassis", chassis, sizeof(chassis), expected[season][2]},
            {"designers", designers, sizeof(designers), expected[season][3]},
            {"engineers", engineers, sizeof(engineers), expected[season][4]},
            {"mechanics", mechanics, sizeof(mechanics), expected[season][5]},
            {"commercial managers", commercial_managers, sizeof(commercial_managers), expected[season][6]},
            {"sponsors", sponsors, sizeof(sponsors), expected[season][7]},
            {"engines", engines, sizeof(engines), expected[season][8]},
        };
        char when[20];

        start_new_season();
        sprintf(when, "season %d", season + 1);
        compare_tables(when, tables, LENGTH(tables));
        same(rand(), expected[season][9], "the next random number");
    }
}

/* The modern career --------------------------------------------------------------------------------------------- */

static void choose_modern_career(int is_on)
{
    set_option(OPTION_MODERN_CAREER, is_on); /* writes into the file that GPM2X_INI names */
}

/* The computer plays out race_index, and the game counts it as finish_race and its events do. */
void record_race_result(void);
extern char finished_race, raced_track, finished_track[];

static void run_race(void)
{
    put_cars_on_grid();
    play_out_race();
    finished_race = (char)race_index;
    raced_track = (char)rules.season_tracks[race_index];
    memcpy(finished_track, &current_track, sizeof(current_track));
    session_type = 0;
    race_index++;
    record_race_result();
}

static int count_results(const struct model *model, record_id person)
{
    int i, count = 0;

    for (i = 0; i < model_count(model, TABLE_RESULT); i++) {
        count += ((struct result_row *)model_at(model, TABLE_RESULT, i))->person == person;
    }
    return count;
}

static const struct person_row *person_named(const struct model *model, int role, const char *name)
{
    int i;

    for (i = 0; i < model_count(model, TABLE_PERSON); i++) {
        const struct person_row *person = model_at(model, TABLE_PERSON, i);

        if (person->role == role && strcmp(person->name, name) == 0) {
            return person;
        }
    }
    return NULL;
}

/* A game without a player, whose drivers have names. */
extern char driver_names[], original_driver_names[], designer_names[];

static void new_named_game(int seed)
{
    int i;

    new_game(seed);
    for (i = 0; i < 78; i++) {
        sprintf(driver_names + i * 21, "Driver %d", i);
    }
    for (i = 0; i < 13; i++) {
        teams[i].control = 0;
    }
}

static int engine_state_is(const char *name, unsigned int expected)
{
    struct bytes file = {0};
    char why[WHY_SIZE];
    int is_same = save_read_file(name, &file, why) && digest(file.data, (int)file.size) == expected;

    bytes_free(&file);
    return is_same;
}

int write_save_file(int name, int mode, int show_errors);
int read_save_file(int name, int mode, int show_errors);

static void check_modern(void)
{
    static const char ini[] = ".\\game_test_modern.ini", plain[] = "game_test_plain.sss";
    static char name[] = "game_test_modern.gps", old_name[] = "game_test_1996.gps";
    static struct team saved_teams[15];
    static struct driver saved_drivers[78];
    char why[WHY_SIZE] = "", winner[TEXT_SIZE];
    const struct model *model;
    const struct person_row *person;
    const struct event_row *event;
    struct bytes bytes = {0};
    unsigned int plain_digest;
    uint64_t before;
    record_id id, venue;
    int i, slot, random_with, random_without, first_calendar;

    remove(ini);
    SetEnvironmentVariableA("GPM2X_INI", ini);
    load_options();
    same(option(OPTION_MODERN_CAREER), 0, "without a choice of the player there is no modern career");
    new_named_game(7);
    career_refresh();
    check(career_model() == NULL, "and nobody keeps one");

    /* The game does not notice that somebody watches. A new game leaves some values of the last one in the tables, so the
     * first game of the program differs from the later ones: play one that does not count. */
    for (i = 0; i < 2; i++) {
        new_named_game(7);
        run_race();
        start_new_season();
    }
    random_without = rand();
    memcpy(saved_teams, teams, sizeof(teams));
    memcpy(saved_drivers, drivers, sizeof(drivers));
    choose_modern_career(1);
    new_named_game(7);
    career_refresh();
    run_race();
    career_refresh();
    start_new_season();
    career_refresh();
    random_with = rand();
    same(random_with, random_without, "the career rolls no random number of the game");
    check(memcmp(saved_teams, teams, sizeof(teams)) == 0 && memcmp(saved_drivers, drivers, sizeof(drivers)) == 0,
          "and changes no table");

    /* A season with races. */
    new_named_game(7);
    check(career_model() == NULL, "a new game ends the old career");
    career_refresh();
    model = career_model();
    check(model != NULL && model_check(model, why, sizeof(why)), "the career of a new game is right");
    same(model_count(model, TABLE_EVENT), rules.races_in_season, "races of the season");
    before = model_digest(model);
    career_refresh();
    check(model_digest(model) == before, "a second look changes nothing");

    /* Another folder of mods: the records of the packs are new ones, with numbers that no pack had before. */
    id = ((struct pack_row *)model_at(model, TABLE_PACK, model_count(model, TABLE_PACK) - 1))->id;
    WritePrivateProfileStringA("mods", "folders", "first, second", ini);
    career_refresh();
    same(model_count(model, TABLE_PACK), 3, "two mods and the game");
    check(strcmp(((struct pack_row *)model_at(model, TABLE_PACK, 0))->name, "first") == 0
              && strcmp(((struct pack_row *)model_at(model, TABLE_PACK, 1))->name, "second") == 0, "in their order");
    check(((struct pack_row *)model_at(model, TABLE_PACK, 0))->id > id, "with numbers that no pack had before");
    before = model_digest(model);
    career_refresh();
    check(model_digest(model) == before, "the same mods change nothing");
    WritePrivateProfileStringA("mods", "folders", "second, first", ini);
    career_refresh();
    check(strcmp(((struct pack_row *)model_at(model, TABLE_PACK, 0))->name, "second") == 0, "another order is another choice");
    WritePrivateProfileStringA("mods", "folders", NULL, ini);
    career_refresh();
    same(model_count(model, TABLE_PACK), 1, "without mods only the game is left");
    first_calendar = rules.season_tracks[0];
    for (i = 0; i < 3; i++) {
        run_race();
    }
    career_refresh();
    for (slot = 0; drivers[slot].result[2] != 0; slot++) {
    }
    sprintf(winner, "Driver %d", (unsigned char)drivers[slot].id);
    person = person_named(model, ROLE_DRIVER, winner);
    check(person != NULL, "the winner is in the career");
    id = person->id;
    i = count_results(model, id);
    check(i >= 1, "with a result");

    /* The game moves drivers inside its table. The career must not take them for others. */
    {
        struct driver kept = drivers[slot];

        before = model_digest(model);
        drivers[slot] = drivers[77];
        drivers[77] = kept;
        career_refresh();
        check(model_digest(model) == before, "a driver in another place of the table is the same driver");
        drivers[77] = drivers[slot];
        drivers[slot] = kept;
    }

    /* The last race: the calendar of the next season is there before the season ends. */
    race_index = rules.races_in_season - 1;
    career_refresh();
    run_race();
    race_index = 0;
    venue = ((struct event_row *)model_find(model, TABLE_EVENT, offsetof(struct event_row, round), 1))->venue;
    rules.season_tracks[0] = first_calendar == 5 ? 6 : 5;
    career_refresh();
    event = model_find(model, TABLE_EVENT, offsetof(struct event_row, round), 1);
    same(event->venue, venue, "the season that ended keeps its calendar");
    check(count_results(model, id) >= i, "and its results");
    i = count_results(model, id);
    start_new_season();
    career_refresh();
    same(model_count(model, TABLE_SEASON), 2, "a new season begins");
    same(((struct season_row *)model_at(model, TABLE_SEASON, 0))->progress, PROGRESS_FINISHED, "the first one is over");
    same(count_results(model, id), i, "the results of the first season stay, though the game cleared them");
    check(drivers[slot].result[0] == 0xff, "(it did)");
    event = model_find(model, TABLE_EVENT, offsetof(struct event_row, round), 1);
    check(event->season == ((struct season_row *)model_at(model, TABLE_SEASON, 1))->id && event->venue != venue,
          "the new season has the new calendar");

    /* A whole career, in which drivers retire and change teams, and staff is hired. */
    {
        int season, race, wrong = 0, seconds = 0, people, driver_count;

        new_named_game(11);
        for (season = 0; season < 10; season++) {
            for (race = 0; race < 2; race++) {
                career_refresh();
                run_race();
            }
            career_refresh();
            model = career_model();
            before = model_digest(model);
            career_refresh();
            seconds += model_digest(model) != before;
            wrong += !model_check(model, why, sizeof(why));
            race_index = 0;
            start_new_season();
        }
        career_refresh();
        same(wrong, 0, "seasons with something wrong in the career");
        same(seconds, 0, "seasons where a second look changes something");
        same(model_count(model, TABLE_SEASON), 10, "ten seasons");
        same(((struct career_row *)model_at(model, TABLE_CAREER, 0))->phase, PHASE_ENDED, "and then the career is over");
        for (i = 0, people = driver_count = 0; i < model_count(model, TABLE_PERSON); i++) {
            person = model_at(model, TABLE_PERSON, i);
            people += person->role == ROLE_DRIVER;
            driver_count += person->role == ROLE_DRIVER && person->state == PERSON_EMPLOYED;
        }
        same(people, 78, "nobody of the 78 drivers got lost, and nobody is there twice");
        check(driver_count >= 26 && driver_count <= 39, "the teams have their drivers");
        same(model_count(model, TABLE_DRIVER), 78, "with one record each");
        for (i = 0, wrong = 0; i < model_count(model, TABLE_SEASON); i++) {
            id = ((struct season_row *)model_at(model, TABLE_SEASON, i))->id;
            wrong += model_find_two(model, TABLE_STANDING, offsetof(struct standing_row, season), id,
                                    offsetof(struct standing_row, position), 1) == NULL;
        }
        same(wrong, 0, "seasons without a champion");
        new_named_game(7);
        career_refresh();
        run_race();
        race_index = 0;
        start_new_season();
        career_refresh();
        model = career_model();
    }

    /* Someone invented takes place 32 of the staff, and then somebody else does. */
    strcpy(designer_names + 32 * 20, "First Invented");
    designers[4].id = 32;
    career_refresh();
    person = person_named(model, ROLE_DESIGNER, "First Invented");
    check(person != NULL, "an invented designer is in the career");
    id = person ? person->id : 0;
    strcpy(designer_names + 32 * 20, "Second Invented");
    career_refresh();
    person = person_named(model, ROLE_DESIGNER, "Second Invented");
    check(person != NULL && person->id != id && person_named(model, ROLE_DESIGNER, "First Invented") != NULL,
          "the next one is somebody else");
    check(model_check(model, why, sizeof(why)), "the career is still right");

    /* Saving and loading through the game's own function. */
    GetCurrentDirectoryA(MAX_PATH, game_folder);
    strcpy(last_file_name, "none");
    same(save_or_load(1, name), 0, "the career is saved");
    check(is_modern_save(name), "as a modern save");
    same(write_save_file((int)plain, 1, 0), 0, "the state of the 1996 game is written for comparison");
    same(save_read_file(plain, &bytes, why), 1, "and read");
    plain_digest = digest(bytes.data, (int)bytes.size);
    before = model_digest(model);
    choose_modern_career(0);
    same(save_or_load(1, old_name), 0, "without the option the game is saved");
    check(!is_modern_save(old_name), "as in 1996");

    choose_modern_career(1);
    new_named_game(99);
    career_refresh();
    check(career_open(name, plain, why), "the modern save is opened");
    check(engine_state_is(plain, plain_digest), "it has the state of the 1996 game, byte for byte");
    new_named_game(99);
    same(read_save_file((int)plain, 8, 0), 0, "the 1996 game takes it");
    career_loaded(1);
    model = career_model();
    check(model_digest(model) == before, "the career is the one that was saved, and the tables agree with it");
    same(season_number, 1, "in the second season");

    /* A game of 1996 becomes a career: the end of the first season is all that it kept. */
    teams[3].history[0].position = 2;
    teams[3].history[0].points = 40;
    teams[3].history[0].seats[0].driver = 5;
    teams[3].history[0].seats[0].position = 0;
    teams[3].history[0].seats[0].points = 30;
    teams[3].history[0].seats[1].driver = teams[3].history[0].seats[2].driver = 0xff;
    career_loaded(0);
    model = career_model();
    check(model != NULL && model_check(model, why, sizeof(why)), "a game of 1996 becomes a career");
    same(model_count(model, TABLE_SEASON), 2, "with the season before");
    check(((struct season_row *)model_at(model, TABLE_SEASON, 0))->is_summary, "as a summary");
    person = person_named(model, ROLE_DRIVER, "Driver 5");
    id = ((struct season_row *)model_at(model, TABLE_SEASON, 0))->id;
    {
        const struct standing_row *standing = model_find_two(model, TABLE_STANDING, offsetof(struct standing_row, season), id,
                                                             offsetof(struct standing_row, person), person->id);
        check(standing != NULL && standing->position == 1 && standing->points == 30, "whose champion is there");
    }
    before = model_digest(model);
    career_loaded(0);
    check(model_digest(career_model()) == before, "the same game always becomes the same career");

    /* What is not a whole save changes nothing. */
    bytes_free(&bytes);
    same(save_read_file(name, &bytes, why), 1, "the save is read");
    bytes.data[bytes.size / 2] ^= 4;
    same(save_write_file("game_test_damaged.gps", &bytes, why), 1, "and damaged");
    check(!career_open("game_test_damaged.gps", plain, why) && strstr(why, "damaged") != NULL, "it is not opened");
    check(engine_state_is(plain, plain_digest) && model_digest(career_model()) == before, "and nothing changed");
    same(career_save(name, "no_such_file.sss", why), 0, "without the state of the game nothing is saved");
    check(is_modern_save(name), "and the old save stays");

    /* In a network game the file goes to the others. */
    network.mode = 1;
    DeleteFileA(old_name);
    same(save_or_load(1, old_name), 0, "a network game is saved");
    check(!is_modern_save(old_name), "in the format that all players know");
    network.mode = 0;

    bytes_free(&bytes);
    career_forget();
    DeleteFileA(name);
    DeleteFileA(old_name);
    DeleteFileA(plain);
    DeleteFileA("game_test_damaged.gps");
    DeleteFileA("squash.sss");
    DeleteFileA(ini);
}

int main(int count, char **arguments)
{
    static const struct { const char *name; void (*run)(void); } parts[] = {
        {"functions", check_functions}, {"save", check_save}, {"race", check_race}, {"career", check_career},
        {"modern", check_modern},
    };
    int i;

    setvbuf(stdout, NULL, _IONBF, 0); /* so that the last line before a crash is there */
    _controlfp(_PC_53, _MCW_PC);      /* as Visual C++ sets it; the runtime of Clang's build chooses 64 bits */
    for (i = 0; i < LENGTH(parts); i++) {
        if (count == 2 && strcmp(arguments[1], parts[i].name) == 0) {
            parts[i].run();
            return failures != 0;
        }
    }
    printf("usage: game_test functions|save|race|career|modern\n");
    return 2;
}
