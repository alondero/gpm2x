/* The whole game without its window and without the player's files: everything but the entry point is linked in, so a
 * test can call any function of src/game/ and src/port/ and look at the variables of the game.
 *
 *     game_test functions    what the replacements in src/port/functions/ promise, one by one
 *     game_test save         a game that is written and read again is the same game
 *     game_test race         a race that the computer plays out, from a fixed random seed
 *     game_test career       three seasons from a fixed random seed
 *     game_test modern       the modern career beside the same seasons, and its saved games
 *     game_test livery       the liveries of the player's own, made from the pictures of the game in GPM2_FOLDER
 *
 * The parts race and career compare whole tables with digests that were taken from this program. They stay the same as long as the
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
#include "../src/platform/messages.h"
#include "../src/platform/mods.h"
#include "../src/port/setup_names.h"
#include "../src/platform/options.h"
#include "../src/platform/paint.h"
#include "../src/platform/view.h"
#include "png_writer.h"
#include "../src/port/career.h"
#include "../src/port/labels.h"
#include "../src/port/livery.h"
#include "../src/port/livery_designs.h"
#include "../src/port/livery_presets.h"
#include "own_window.h"
#include "car.h"
#include "window.h"
#include "chassis.h"
#include "control.h"
#include "course.h"
#include "driver.h"
#include "engine.h"
#include "mail.h"
#include "movie.h"
#include "network.h"
#include "network_state.h"
#include "news.h"
#include "result.h"
#include "rules.h"
#include "settings.h"
#include "sponsor.h"
#include "staff.h"
#include "team.h"
#include "text_field.h"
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
extern int page_choice_1, page_choice_2;
extern short player_team;
extern short track_points, track_path[], track_path_y[], first_finisher, laps_to_run, car_count, focus_car, race_index;
extern int page_draw, panel_draw, pit_board_car;
int pit_board_is_wanted(int car), show_pit_board_panel(int car), draw_pit_board_panel(), close_panel();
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
extern int current_window;
extern int main_framebuffer, main_saved_screen, main_memory_dc, memory_dc, window_handle;
extern char text_field_text[];
extern int mouse_x, mouse_y;
extern unsigned short race_flags;
extern unsigned char race_speed, said_qualifying_opening;
extern short ticks_between_cars, cars_on_track;
extern int session_over_ticks;
extern short race_team;
extern int picture_area[4], glyph_index, glyph_x, glyph_y;
extern unsigned char car_pictures[];
extern char regular_font[];
extern unsigned int movie_picture, palette, movie;
extern int movie_width, movie_height, movie_x, movie_y, window_dc;
extern unsigned char movie_palette[];
int draw_movie_frame(short *buffer, int chunk);
HDC create_memory_dc(void);
void *WINAPI WinGGetDIBPointer(HBITMAP bitmap, BITMAPINFO *info);
int WINAPI movie_window_message(HWND window, int message, int wparam, int lparam);
int no_key_action(void);
int play_movie(const char *name, const char *script, int rate, int x, int y, int flags, int (*when_finished)(void));
void show_area(int x, int y, int width, int height);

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

int label_letter_width(char letter);
int draw_text_field(char *text, unsigned int flags);
void place_text_cursor(void);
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
int write_save_file(int name, int mode, int show_errors);
int read_save_file(int name, int mode, int show_errors);
unsigned int copy_car_plans(int team, int seat, int other_team, int other_seat);
int ask_save_name(int handle, int name, int short_name);
void play_wave_file(unsigned int unused_flag, const char *name);
void draw_picture(int picture, int x, int y, int width, int height, unsigned char *pictures);
void draw_font_letter(char colour, char font, int width, int height);
void draw_horizontal_line(int x, int y, int length);
void draw_vertical_line(int x, int y, int length);
void draw_pixel(int x, int y);
void save_screen(void);
void restore_screen(void);
void copy_to_saved_screen(int x, int row, int width, int height);
void restore_area(int x, int row, int width, int height);
unsigned int draw_car_on_track(unsigned int car);
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int load_file_block(char *name, void *buffer, int size, char block);
int unpack_pcx(char *screen, char *data, int screen_width, int width, int height, int flags);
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
    /* Windows takes a name without a folder for a file in its own folder, where a player may not write. */
    check(GetFileAttributesA("stars.ini") != INVALID_FILE_ATTRIBUTES, "a GPM2X_INI without a folder is in the current one");
    remove("stars.ini");
}

/* The panel with the shelves of car parts: a panel, then a picture of the whole page whose see-through pixels show it. */
static void check_shelves(void)
{
    static DWORD pixels[640 * 460];
    static const unsigned int kinds[] = {0x34, 0x214}; /* the shelves; the new chassis, of which a part is drawn */
    unsigned char file[128 + 460 * 22 + 768], *at;
    RECT all = {0, 0, 640, 460};
    HWND window = hud_current_window_handle();
    HDC dc = CreateCompatibleDC(NULL);
    FILE *out;
    int i, k, row;

    memset(file, 0, sizeof(file));
    file[0] = 0x0a;
    file[1] = 5;
    file[10] = 459 & 255;
    file[11] = 459 >> 8;
    file[66] = 640 & 255;
    file[67] = 640 >> 8;
    for (at = file + 128, row = 0; row < 460; row++) {
        for (k = 0; k < 11; k++) { /* 10 runs of 63 and one of 10; a shelf in the rows 200 to 219 */
            *at++ = (unsigned char)(0xc0 | (k < 10 ? 63 : 10));
            *at++ = row >= 200 && row < 220 ? 9 : 0;
        }
    }
    out = fopen("shelves_test.pcx", "wb");
    check(out != NULL, "a picture with see-through pixels can be made");
    if (out == NULL) {
        return;
    }
    fwrite(file, 1, sizeof(file), out);
    fclose(out);
    set_option(OPTION_MODERN_HUD, 1);
    set_option(OPTION_VECTOR_UI, 1);
    set_option(OPTION_MODERN_FONTS, 1);
    picture_area[0] = 0;
    picture_area[1] = 0;
    picture_area[2] = 300;
    picture_area[3] = 460;
    for (i = 0; i < 2; i++) {
        hud_clear(window);
        hud_add_shaded_box(window, 20, 100, 80, 40, 0x700, 0, 10, 11); /* of the page behind */
        draw_panel_box(160, 42, 10, 12, "SUSPENSION");
        same(load_page_picture("shelves_test.pcx", 0, 0, 0x280, 0x1cc, kinds[i]), 1, "a picture with see-through pixels is loaded");
        for (k = 0; k < 640 * 460; k++) {
            pixels[k] = 0x00808080;
        }
        hud_render(window, dc, pixels, 640, 460, &all, 640, 460, 0);
        check(pixels[300 * 640 + 300] != 0x00808080, "the panel is still there behind it");
        check(pixels[120 * 640 + 50] != 0x00808080, "and so is what the page behind shows");
        check(pixels[210 * 640 + 200] == 0x00808080, "the picture lies on the panel");
        check((pixels[210 * 640 + 400] == 0x00808080) == (i == 0), "where the game drew it");
    }
    hud_clear(window);
    DeleteDC(dc);
    remove("shelves_test.pcx");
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

int show_message(int handle, int text, int title, int flags);
int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags);

static void CALLBACK answer_with_escape(HWND window, UINT message, UINT_PTR id, DWORD now)
{
    HWND question = own_window("gpm2x question");

    (void)window;
    (void)message;
    (void)id;
    (void)now;
    if (question != NULL) {
        SendMessageA(question, WM_KEYDOWN, VK_ESCAPE, 1);
    }
}

/* The messages of the game arrive in src/platform/messages.c; its own tests are in platform_test. */
static void check_messages(void)
{
    static const char ini[] = ".\\game_test_messages.ini";
    static struct window kept_entry;
    int kept_window = main_window, kept_current = current_window, kept_handle = window_handle, waiting;
    int kept_framebuffer = framebuffer, kept_saved = saved_screen, kept_dc = memory_dc;
    int kept_screen[] = {main_framebuffer, main_saved_screen, main_memory_dc};
    UINT_PTR timer;
    HWND window = CreateWindowExA(0, "STATIC", "", WS_POPUP | WS_VISIBLE, 0, 0, 640, 460, NULL, NULL, NULL, NULL);

    /* A question stores the page in the record of the main window and takes it back from there, with the picture that
     * belongs to that window. Other tests go on drawing into that picture. */
    kept_entry = windows[0];
    current_window = 0;
    main_framebuffer = framebuffer;
    main_saved_screen = saved_screen;
    main_memory_dc = memory_dc;
    SetEnvironmentVariableA("GPM2X_INI", ini);
    DeleteFileA(ini);
    load_options();
    main_window = (int)(INT_PTR)window;
    view_open(window, 0, 640, 460);
    same(show_message(main_window, (int)"Their security is too tight!", (int)"Security Officer", 0), 1, "a message is shown");
    same(show_message_box(main_window, "This assistant has left.", "Personnel Manager", 0), 1, "one that stopped the game does not");
    same(message_test_notices(&waiting), 2, "both are notices");
    timer = SetTimer(NULL, 0, 10, answer_with_escape);
    same(show_message(main_window, (int)"Do you still want to test?", (int)"Chief Mechanic", MB_YESNO), IDNO, "a question gives the answer");
    KillTimer(NULL, timer);
    message_test_pass_time(20000);
    same(message_test_notices(&waiting), 0, "the notices go");
    /* The view takes a window until it closes, and this one has no procedure of the view. */
    SetWindowLongA(window, GWL_WNDPROC, (LONG)(INT_PTR)view_main_proc);
    SendMessageA(window, WM_NCDESTROY, 0, 0);
    SetWindowLongA(window, GWL_WNDPROC, (LONG)(INT_PTR)DefWindowProcA);
    DestroyWindow(window);
    same(framebuffer, kept_framebuffer, "after a question the game draws into its page again");
    same(saved_screen == kept_saved && memory_dc == kept_dc, 1, "and has the rest of its screen");
    windows[0] = kept_entry;
    current_window = kept_current;
    window_handle = kept_handle;
    main_framebuffer = kept_screen[0];
    main_saved_screen = kept_screen[1];
    main_memory_dc = kept_screen[2];
    main_window = kept_window;
    DeleteFileA(ini);
}

/* A text field takes the place of its caret and of a click from the font that shows its text, and so do underlines. */
static void check_text_field(void)
{
    static const char ini[] = ".\\game_test_field.ini";
    static const char text[] = "Miller Williams";
    enum { WIDTH = 1280, HEIGHT = 200 };
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), WIDTH, -HEIGHT, 1, 32, BI_RGB}};
    RECT shown = {0, 0, 1280, 920};
    HDC dc = CreateCompatibleDC(NULL);
    DWORD *pixels = NULL, *plain = calloc(WIDTH * HEIGHT, sizeof(DWORD));
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, (void **)&pixels, NULL, 0);
    HGDIOBJ old = SelectObject(dc, bitmap);
    int kept_window = main_window, kept_framebuffer = framebuffer, kept_saved = saved_screen, kept_x = mouse_x, kept_y = mouse_y;
    int mode, letter, i, wrong;

    SetEnvironmentVariableA("GPM2X_INI", ini);
    load_options();
    main_window = 0x12345;
    framebuffer = (int)calloc(480, 640);
    saved_screen = (int)calloc(480, 640);
    memset(&text_field, 0, sizeof(text_field));
    text_field.left = 20;
    text_field.top = 30;
    text_field.right = 240;
    text_field.bottom = 48;
    text_field.text_x = 25;
    text_field.text_y = 32;
    strcpy(text_field_text, text);
    mouse_y = 40;
    for (mode = 0; mode < 4; mode++) { /* bit 0: vector_ui, bit 1: modern_fonts */
        set_option(OPTION_VECTOR_UI, mode & 1);
        set_option(OPTION_MODERN_FONTS, mode >> 1);
        wrong = 0;
        for (letter = 0; letter <= (int)strlen(text); letter++) {
            int left = WIDTH, right = 0, pass;
            if (mode == 0) { /* the original adds up the letters of its own font */
                left = 25 * 2;
                for (i = 0; i < letter; i++) {
                    left += 2 * label_letter_width(text[i]);
                }
                right = left + 2;
            }
            for (pass = 0; mode != 0 && pass < 2; pass++) {
                text_field.cursor = letter;
                hud_clear((HWND)(INT_PTR)main_window);
                draw_text_field((char *)text, pass == 0 ? 1 : 5);
                memset(pixels, 0, WIDTH * HEIGHT * sizeof(DWORD));
                hud_render((HWND)(INT_PTR)main_window, dc, pixels, WIDTH, HEIGHT, &shown, 640, 460, 0);
                GdiFlush();
                if (pass == 0) {
                    memcpy(plain, pixels, WIDTH * HEIGHT * sizeof(DWORD));
                }
            }
            for (i = 0; mode != 0 && i < WIDTH * HEIGHT; i++) {
                if (pixels[i] != plain[i]) {
                    left = min(left, i % WIDTH);
                    right = max(right, i % WIDTH + 1);
                }
            }
            mouse_x = (left + right) / 4;
            text_field.cursor = 99;
            place_text_cursor();
            wrong += (int)text_field.cursor != letter;
        }
        same(wrong, 0, mode == 0 ? "a click finds the letter in the original font"
                     : mode == 1 ? "a click on the caret finds its letter with vector_ui alone"
                     : mode == 2 ? "with modern_fonts alone" : "and with both");
        same(draw_label("Options", 100, 100, 0, 7, 6), mode >> 1, "the font of a label underlines its hotkey");
    }
    same(underlined_letter("Options", label_letter_width('O'), 6), 1, "the letter of an underline is found by its place");
    same(underlined_letter("Options", 0, 0), -1, "and none without an underline");

    hud_close_window((HWND)(INT_PTR)main_window);
    free((void *)framebuffer);
    free((void *)saved_screen);
    free(plain);
    main_window = kept_window;
    framebuffer = kept_framebuffer;
    saved_screen = kept_saved;
    mouse_x = kept_x;
    mouse_y = kept_y;
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
    DeleteFileA(ini);
}

static int write_test_text(const char *path, const char *text)
{
    FILE *file = fopen(path, "wb");

    if (file == NULL) {
        return 0;
    }
    fputs(text, file);
    fclose(file);
    return 1;
}

/* A small PCX picture of one colour, with ymax rows as the game draws them. */
static int write_test_pcx(const char *path, int width, int rows, unsigned char index, const unsigned char *palette)
{
    unsigned char header[128], palette_and_marker[769];
    FILE *file = fopen(path, "wb");
    int row, left, run;

    if (file == NULL) {
        return 0;
    }
    memset(header, 0, sizeof(header));
    header[0] = 0x0a;
    header[1] = 5;
    header[2] = 1;
    header[3] = 8;
    header[8] = 0;
    header[9] = 0;
    header[10] = (unsigned char)(rows & 255);
    header[11] = (unsigned char)(rows >> 8);
    header[12] = (unsigned char)((width - 1) & 255);
    header[13] = (unsigned char)((width - 1) >> 8);
    header[66] = (unsigned char)(width & 255);
    header[67] = (unsigned char)(width >> 8);
    fwrite(header, 1, sizeof(header), file);
    for (row = 0; row < rows; row++) {
        for (left = 0; left < width; left += run) {
            run = width - left > 63 ? 63 : width - left;
            fputc(0xc0 | run, file);
            fputc(index, file);
        }
    }
    palette_and_marker[0] = 0x0c;
    memcpy(palette_and_marker + 1, palette, 768);
    fwrite(palette_and_marker, 1, sizeof(palette_and_marker), file);
    fclose(file);
    return 1;
}

/* The pictures of the game from common-format files in images\\ and mods (docs/IMAGES.md). */
static void check_image_loading(void)
{
    unsigned char palette[768], marker_palette[768], marker_png_palette[768], png[4 * 3 * 4];
    unsigned char block[0x1000], sheet[2 * 0x400], raw[0x200], one = 0;
    unsigned char marker_pixels[4] = {0x70, 0x70, 0x70, 255};
    unsigned char *framebuffer_copy = calloc(480, 640), *saved_copy = calloc(480, 640);
    char before[MAX_PATH], old_ini[MAX_PATH], base[MAX_PATH], ini[MAX_PATH], path[512];
    DWORD old_length;
    int kept_framebuffer = framebuffer, kept_saved = saved_screen;
    int i, x_start, y_start, ok;

    old_length = GetEnvironmentVariableA("GPM2X_INI", old_ini, sizeof(old_ini));
    GetCurrentDirectoryA(sizeof(before), before);
    GetTempPathA(sizeof(base) - 30, base);
    strcat(base, "gpm2x_image_game");
    CreateDirectoryA(base, NULL);
    SetCurrentDirectoryA(base);
    snprintf(ini, sizeof(ini), "%s\\images.ini", base);
    DeleteFileA(ini);
    SetEnvironmentVariableA("GPM2X_INI", ini);
    load_options();
    framebuffer = (int)framebuffer_copy;
    saved_screen = (int)saved_copy;

    CreateDirectoryA("news", NULL);
    CreateDirectoryA("images", NULL);
    CreateDirectoryA("images\\news", NULL);
    CreateDirectoryA("images\\helm1", NULL);
    CreateDirectoryA("images\\compicon", NULL);

    memset(palette, 0, sizeof(palette));
    palette[10 * 3] = 10; palette[10 * 3 + 1] = 20; palette[10 * 3 + 2] = 30;
    palette[11 * 3] = 200; palette[11 * 3 + 1] = 50; palette[11 * 3 + 2] = 60;
    palette[12 * 3] = 0; palette[12 * 3 + 1] = 255; palette[12 * 3 + 2] = 0;
    palette[255 * 3] = palette[255 * 3 + 1] = palette[255 * 3 + 2] = 255;
    for (i = 0; i < 4 * 3; i++) {
        png[i * 4] = 200; png[i * 4 + 1] = 50; png[i * 4 + 2] = 60; png[i * 4 + 3] = 255;
    }
    png[4] = 0; png[5] = 0; png[6] = 0; png[7] = 0;
    png[8] = 0; png[9] = 255; png[10] = 0; png[11] = 255;
    png[12] = 255; png[13] = 255; png[14] = 255; png[15] = 255;

    check(write_test_pcx("testpic.pcx", 4, 3, 10, palette), "an original PCX picture can be made");
    check(write_png_rgba("images\\testpic.png", 4, 3, png), "its picture in images can be made");
    memset(framebuffer_copy, 0xAA, 480 * 640);
    same(load_page_picture("testpic.pcx", 2, 1, 0, 0, 0), 1, "a picture in images replaces the PCX");
    check(framebuffer_copy[640 + 2] == 11 && framebuffer_copy[640 + 3] == 0
              && framebuffer_copy[640 + 4] == 12 && framebuffer_copy[640 + 5] == 255
              && framebuffer_copy[640 + 6] == 0xAA,
          "with its pixels, see-through ones and the palette of the PCX");

    memset(framebuffer_copy, 0xAA, 480 * 640);
    same(load_page_picture("testpic.pcx", 2, 1, 0, 0, 0x104), 1,
         "a palette-only load of a picture in images succeeds");
    ok = 1;
    for (i = 0; i < 480 * 640; i++) {
        ok &= framebuffer_copy[i] == 0xAA;
    }
    check(ok, "without changing the framebuffer");

    set_option(OPTION_IMAGE_FILES, 0);
    memset(framebuffer_copy, 0, 480 * 640);
    same(load_page_picture("testpic.pcx", 2, 1, 0, 0, 0), 1, "with the option off the PCX is loaded as before");
    check(framebuffer_copy[640 + 2] == 10 && framebuffer_copy[640 + 5] == 10,
          "with the pixels of the PCX");
    set_option(OPTION_IMAGE_FILES, 1);

    memset(marker_palette, 0, sizeof(marker_palette));
    marker_palette[10 * 3] = marker_palette[0x70 * 3] = 0; /* black, as for the pit entry of a track */
    marker_palette[10 * 3 + 1] = marker_palette[0x70 * 3 + 1] = 0;
    marker_palette[10 * 3 + 2] = marker_palette[0x70 * 3 + 2] = 0;
    /* The raw PCX trailer need not have white at index 255; the exported PNG does. */
    memcpy(marker_png_palette, marker_palette, sizeof(marker_png_palette));
    marker_png_palette[255 * 3] = marker_png_palette[255 * 3 + 1] = marker_png_palette[255 * 3 + 2] = 255;
    check(write_test_pcx("marker.pcx", 2, 2, 0x70, marker_palette), "a track picture with a pit entry can be made");
    check(write_png_indexed("images\\marker.png", 2, 2, marker_pixels, marker_png_palette),
          "and its indexed PNG in images");
    memset(framebuffer_copy, 0, 480 * 640);
    same(load_page_picture("marker.pcx", 0, 0, 0, 0, 0x10), 1, "the track picture is loaded from its PNG");
    check(framebuffer_copy[0] == 0x70 && framebuffer_copy[640] == 0x70 && framebuffer_copy[641] == 255,
          "with the pit entry marker at its own palette index and white at 255");

    check(write_test_pcx("news\\df0.pcx", 4, 3, 10, palette), "a driver portrait PCX can be made");
    check(write_png_rgba("images\\news\\df0.png", 4, 3, png), "and its PNG in images\\news");

    memset(framebuffer_copy, 0xAA, 480 * 640);
    same(load_page_picture("news\\df0.pcx", 0x10, 0x20, 0x100, 0x15e, 0x37), 1,
         "a driver portrait is loaded from its PNG as the news page does");
    x_start = 0x10 + (0x100 - 4) / 2;
    y_start = 0x20 + ((0x15e - 1) - 3) / 2;
    check(framebuffer_copy[y_start * 640 + x_start] == 11
              && framebuffer_copy[y_start * 640 + x_start + 1] == 0xAA
              && framebuffer_copy[y_start * 640 + x_start + 2] == 12
              && framebuffer_copy[y_start * 640 + x_start + 3] == 255,
          "in the place and with the see-through pixels of the original");

    check(write_png_rgba("images\\news\\df99.png", 4, 3, png), "a driver portrait in images alone can be made");
    same(load_file("news\\df99.pcx", &one, 1), 1, "and the one-byte check of the news page finds it");
    memset(framebuffer_copy, 0xAA, 480 * 640);
    same(load_page_picture("news\\df99.pcx", 0x10, 0x20, 0x100, 0x15e, 0x37), 1,
         "and the portrait itself is loaded without a PCX");
    check(framebuffer_copy[y_start * 640 + x_start] == 11, "from the PNG");

    check(write_test_text("images\\news\\df98.png", "not a picture"),
          "a non-picture with a picture name can be made");
    same(load_file("news\\df98.pcx", &one, 1), 0, "and the one-byte check does not take it for a picture");

    check(write_png_rgba("images\\helm1\\5.png", 1, 1, png), "a helmet picture can be made");
    memset(block, 0xAA, sizeof(block));
    same(load_file_block((char *)"helm1.edy", block, 0x1000, 5), 1, "a helmet block is loaded from its PNG");
    ok = 1;
    for (i = 0; i < 0x1000; i++) {
        ok &= block[i] == 11;
    }
    check(ok, "scaled to the size of a helmet and mapped to the palette");

    png[0] = 0; png[1] = 255; png[2] = 0; png[3] = 255;
    check(write_png_rgba("images\\compicon\\1.png", 1, 1, png), "a team logo picture can be made");
    memset(sheet, 0xAA, sizeof(sheet));
    same(load_file("compicon.edy", sheet, sizeof(sheet)), 1, "a sheet that is not there is loaded from its PNG blocks");
    ok = 1;
    for (i = 0; i < 0x400; i++) {
        ok &= sheet[i] == 0 && sheet[0x400 + i] == 12;
    }
    check(ok, "with the block of the PNG and empty others");

    png[0] = 200; png[1] = 50; png[2] = 60; png[3] = 255;
    png[4] = 0; png[5] = 0; png[6] = 0; png[7] = 0;
    png[8] = 0; png[9] = 255; png[10] = 0; png[11] = 255;
    png[12] = 0; png[13] = 0; png[14] = 255; png[15] = 255;
    check(write_png_rgba("images\\onlypic.png", 2, 2, png), "a picture without a PCX can be made");
    memset(framebuffer_copy, 0xAA, 480 * 640);
    same(load_page_picture("onlypic.pcx", 0, 0, 0, 0, 0), 1, "a picture in images is loaded without a PCX");
    check(framebuffer_copy[0] != 0 && framebuffer_copy[1] == 0 && framebuffer_copy[2] != 0
              && framebuffer_copy[640] != 0 && framebuffer_copy[641] != 0,
          "with a palette made from it and see-through pixels");

    check(write_test_pcx("rawtest.pcx", 4, 3, 10, palette), "a PCX picture read whole can be made");
    for (i = 0; i < 4 * 3; i++) {
        png[i * 4] = 200; png[i * 4 + 1] = 50; png[i * 4 + 2] = 60; png[i * 4 + 3] = 255;
    }
    check(write_png_rgba("images\\rawtest.png", 4, 3, png), "and its PNG in images");
    memset(raw, 0, sizeof(raw));
    same(load_file("rawtest.pcx", raw, sizeof(raw)), 1, "a PCX read whole is rebuilt from its PNG");
    check(raw[0] == 0x0a && raw[0x80] == 0xc4 && raw[0x81] == 11 && raw[0x84] == 0xc4 && raw[0x85] == 11,
          "with the header and compressed rows of the PNG");

    DeleteFileA("testpic.pcx");
    DeleteFileA("marker.pcx");
    DeleteFileA("images\\marker.png");
    DeleteFileA("rawtest.pcx");
    DeleteFileA("images\\rawtest.png");
    DeleteFileA("images\\testpic.png");
    DeleteFileA("news\\df0.pcx");
    DeleteFileA("images\\news\\df0.png");
    DeleteFileA("images\\news\\df99.png");
    DeleteFileA("images\\news\\df98.png");
    DeleteFileA("images\\helm1\\5.png");
    DeleteFileA("images\\compicon\\1.png");
    DeleteFileA("images\\onlypic.png");
    DeleteFileA(ini);
    framebuffer = kept_framebuffer;
    saved_screen = kept_saved;
    free(framebuffer_copy);
    free(saved_copy);
    SetCurrentDirectoryA(before);
    RemoveDirectoryA("news");
    RemoveDirectoryA("images\\news");
    RemoveDirectoryA("images\\helm1");
    RemoveDirectoryA("images\\compicon");
    RemoveDirectoryA("images");
    RemoveDirectoryA(base);
    if (old_length > 0) {
        SetEnvironmentVariableA("GPM2X_INI", old_ini);
    } else {
        SetEnvironmentVariableA("GPM2X_INI", NULL);
    }
}

/* The player chooses mods and their order in the options; what is chosen is what the game reads at its next start. */
static void check_mod_list(void)
{
    static struct mod_list list;
    char base[MAX_PATH], back[MAX_PATH], kept[200];
    const char *ini = settings_file(); /* the first one that a test named */
    int i, places[3] = {-1, -1, -1};

    GetCurrentDirectoryA(sizeof(back), back);
    GetTempPathA(sizeof(base) - 20, base);
    strcat(base, "gpm2x_mod_list");
    CreateDirectoryA(base, NULL);
    SetCurrentDirectoryA(base);
    CreateDirectoryA("mods", NULL);
    CreateDirectoryA("mods\\sounds", NULL);
    CreateDirectoryA("mods\\season97", NULL);
    CreateDirectoryA("mods\\a,b", NULL);
    fclose(fopen("mods\\season97\\DEFAULTS.GCF", "wb"));
    WritePrivateProfileStringA("mods", "folders", "sounds, gone", ini);
    find_mod_list(&list);
    same(list.count, 3, "a folder whose name has a comma cannot be a mod");
    for (i = 0; i < list.count; i++) {
        places[strcmp(list.entries[i].name, "gone") == 0 ? 1 : strcmp(list.entries[i].name, "season97") == 0 ? 2 : 0] = i;
    }
    check(places[0] == 0 && places[1] == 1 && places[2] == 2, "the mods of gpm2x.ini come first, in their order");
    check(list.entries[0].is_active && list.entries[1].is_active && list.entries[1].is_missing && !list.entries[2].is_active,
          "a mod that is not there any more is known as missing");
    same(list.entries[2].files, 1, "the files of a mod are counted");
    list.entries[0].is_active = 0;
    list.entries[1].is_active = 0;
    list.entries[2].is_active = 1;
    check(save_mod_list(&list), "the choice can be kept");
    GetPrivateProfileStringA("mods", "folders", "", kept, sizeof(kept), ini);
    check(strcmp(kept, "season97") == 0, "as the names that the game reads");
    for (i = 0; i < 9; i++) {
        snprintf(list.entries[i].name, sizeof(list.entries[i].name), "mod%d", i);
        list.entries[i].is_active = 1;
    }
    list.count = 9;
    check(!save_mod_list(&list), "more mods than the game reads are refused");
    check(mod_list_problem(&list) != NULL && strstr(mod_list_problem(&list), "eight") != NULL, "and the player hears why");
    list.count = 8;
    check(mod_list_problem(&list) == NULL, "eight are no problem");
    remove("mods\\season97\\DEFAULTS.GCF");
    WritePrivateProfileStringA("mods", "folders", NULL, ini);
    RemoveDirectoryA("mods\\sounds");
    RemoveDirectoryA("mods\\season97");
    RemoveDirectoryA("mods\\a,b");
    RemoveDirectoryA("mods");
    SetCurrentDirectoryA(back);
    RemoveDirectoryA(base);
}

/* The race waits at the pit board of the watched car, unless the new interface shows the board beside the race. */
static void check_pit_board(void)
{
    struct car saved = cars[2];
    int mode, saved_page = page_draw, saved_session = session_type, saved_focus = focus_car, saved_view = race_view_on;

    page_draw = 0;
    session_type = 5;
    focus_car = 2;
    race_view_on = 1;
    cars[2].laps_since_pit = 3;
    cars[2].flags &= ~0x200;
    cars[2].state = CAR_RUNNING;
    last_lap_times[2].time[MINUTES] = 1;
    check(pit_board_is_wanted(2), "the car has a pit board to show");
    for (mode = 0; mode < 4; mode++) {
        int waits = !(mode & 1) || (mode & 2);

        set_option(OPTION_MODERN_UI, mode & 1);
        set_option(OPTION_PIT_BOARD_PAUSE, mode >> 1);
        pit_board_car = -1;
        panel_draw = 0;
        same(show_pit_board_panel(2), waits, "the race waits only when the player wants it, or on the pages of 1996");
        same(pit_board_car, waits ? -1 : 2, "and otherwise the race screen learns of the board");
        if (waits) {
            same(panel_draw, (int)draw_pit_board_panel, "the panel is open");
            close_panel(4);
        }
    }
    set_option(OPTION_MODERN_UI, 1);
    set_option(OPTION_PIT_BOARD_PAUSE, 0);
    cars[2] = saved;
    page_draw = saved_page;
    session_type = (unsigned char)saved_session;
    focus_car = (short)saved_focus;
    race_view_on = saved_view;
}

/* A film of one yellow picture, in the format of Autodesk Animator. */
static void write_film(const char *name)
{
    static const unsigned char clear[6] = {6, 0, 0, 0, 0xd};
    struct movie_header header;
    struct movie_frame frame;
    unsigned char colours[6 + 4 + 256 * 3];
    int size = sizeof(colours);
    FILE *file = fopen(name, "wb");

    memset(&header, 0, sizeof(header));
    header.type = MOVIE_FLI;
    header.frames = 1;
    header.width = 320;
    header.height = 200;
    memset(&frame, 0, sizeof(frame));
    frame.size = sizeof(frame) + sizeof(colours) + sizeof(clear);
    frame.type = 0xf1fa;
    frame.chunks = 2;
    memset(colours, 0, sizeof(colours));
    memcpy(colours, &size, 4);
    colours[4] = 4; /* the colours: one block, from colour 0, all 256 */
    colours[6] = 1;
    colours[10 + 10 * 3] = colours[10 + 10 * 3 + 1] = 255; /* only colour 10, with which the other part fills the picture */
    fwrite(&header, 1, 128, file);
    fwrite(&frame, 1, sizeof(frame), file);
    fwrite(colours, 1, sizeof(colours), file);
    fwrite(clear, 1, sizeof(clear), file);
    fclose(file);
}

/* How many pixels of the window are yellow. */
static int yellow_pixels(HWND window)
{
    int width = 0, height = 0, i, found = 0;
    const DWORD *pixels = view_test_present_bits(window, &width, &height);

    GdiFlush();
    for (i = 0; i < width * height; i++) {
        found += (pixels[i] >> 16 & 255) > 60 && (pixels[i] >> 8 & 255) > 60 && (pixels[i] & 255) < 40;
    }
    return found;
}

/* The page is 638 wide, a film that fills the window 640. When the player skips it, nothing of it may stay beside the
 * page. Needs the options of a new player (with modern_ui off), whose picture the test can read. */
static void check_skipped_film(void)
{
    static const char film[] = "game_test_film.fli";
    int kept_window = main_window, kept_dc = window_dc, kept_memory = memory_dc, kept_framebuffer = framebuffer;
    int kept_current = current_window;
    struct window kept_record = windows[0];
    HWND window = CreateWindowExA(0, "STATIC", "film", WS_POPUP, 0, 0, 640, 460, NULL, NULL, NULL, NULL);

    set_option(OPTION_MODERN_UI, 0);
    set_option(OPTION_SCALE, 125);
    view_open(window, 0, 640, 460);
    main_window = (int)window;
    window_dc = (int)GetDC(window);
    memory_dc = (int)create_memory_dc();
    framebuffer = (int)WinGGetDIBPointer((HBITMAP)GetCurrentObject((HDC)memory_dc, OBJ_BITMAP), NULL);
    windows[0].handle = main_window;
    windows[0].memory_dc = memory_dc;
    current_window = 0;
    write_film(film);

    same(play_movie(film, "NULL", 10, 0, 0, 2, no_key_action), 1, "a film starts");
    check(yellow_pixels(window) > 400000, "and fills the window");
    movie_window_message(window, WM_LBUTTONDOWN, 0, 0);
    same(movie, 0, "a click ends it");
    memset((void *)framebuffer, 0, 640 * 460);
    show_area(0, 0, 640, 460);
    same(yellow_pixels(window), 0, "yellow pixels of the film beside the next page");

    DeleteFileA(film);
    DeleteDC((HDC)memory_dc);
    ReleaseDC(window, (HDC)window_dc);
    DestroyWindow(window);
    set_option(OPTION_SCALE, 0);
    set_option(OPTION_MODERN_UI, 1);
    DeleteFileA(settings_file());
    main_window = kept_window;
    window_dc = kept_dc;
    memory_dc = kept_memory;
    framebuffer = kept_framebuffer;
    current_window = kept_current;
    windows[0] = kept_record;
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
    check_messages();
    check_shelves();
    check_image_loading();
    check_text_field();
    check_pit_board();
    check_mod_list();
    check_skipped_film();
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

/* A path of today is longer than the 65 letters that a set-up's name has room for: issue #38. */
static void check_setup_names(void)
{
    char folder[MAX_PATH], path[MAX_PATH], name[MAX_PATH];
    char (*names)[66];
    static struct chassis kept[3];
    int own, i;

    new_game(9);
    own = player_team;
    names = teams[own].setup_name;
    page_choice_1 = own;
    page_choice_2 = 0;
    session_type = 0;
    GetTempPathA(sizeof(folder), folder);
    snprintf(path, sizeof(path), "%sgpm2x_test_of_long_names", folder);
    CreateDirectoryA(path, NULL);
    snprintf(name, sizeof(name), "%s\\%s", path, "a set-up with a name that is as long as names can be since Windows 95.csu");
    check(strlen(name) > 80, "the path is a long one");

    for (i = 0; i < 3; i++) {
        strcpy(names[i], "???");
    }
    same(write_save_file((int)name, 0x100, 0), 0, "a set-up is saved under a long name");
    check(strcmp(names[1], "???") == 0, "and the name of the next car stays");
    check(strlen(names[0]) < 66 && strncmp(names[0], "a set-up with", 13) == 0, "the name of the file is kept, not its folder");
    strcpy(names[0], "???");
    same(read_save_file((int)name, 0x200, 0), 0, "the set-up is loaded");
    check(strcmp(names[1], "???") == 0 && strlen(names[0]) < 66, "which leaves the next car's name alone too");
    DeleteFileA(name);
    RemoveDirectoryA(path);

    /* What a game saved by the original can have: one name that runs on into the next. */
    memset(names[0], 'x', 70);
    names[0][70] = 0;
    memcpy(kept, chassis[own], sizeof(kept));
    teams[own].mechanics.available = 1000;
    chassis[own][0].front_wing = 44;
    same(copy_car_plans(own, 0, own, 1), 1, "a set-up with such a name is copied to the next car");
    same(chassis[own][1].front_wing, 44, "with its wings");
    check(strlen(names[1]) == 65 && names[1][0] == 'x', "and as much of the name as fits");
    memcpy(chassis[own], kept, sizeof(kept));

    /* The line of a test report has ten bytes for the name. */
    memset(path, '!', sizeof(path));
    strcpy(names[2], "C:\\GPM2\\SaveGame\\monza.csu");
    name_of_test_setup(path, 10, own, 2);
    check(strcmp(path, "monza") == 0, "a test report has the name of the file only");
    strcpy(names[2], "D:long-name-of-a-file.csu");
    name_of_test_setup(path, 10, own, 2);
    check(strcmp(path, "long-name") == 0 && path[10] == '!', "cut to its room");
    memset(names, 'x', 3 * 66);
    memset(names[1], '\\', 66);
    memset(names[2], 'y', 65);
    names[2][65] = 0;
    name_of_test_setup(path, 10, own, 0);
    check(strcmp(path, "xxxxxxxxx") == 0, "and a name without an end does not run on into the next car's");
    memset(names, 0, 3 * 66);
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
    check_setup_names();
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

/* Liveries ------------------------------------------------------------------------------------------------------- */

/* The paint of the 13 layouts, as livery.c finds it in the pictures of the game: for every group the colour of 1996
 * that stands for it, and its share of the paint of the car from above in parts per thousand. */
static const int livery_colours[LIVERY_COUNT][LIVERY_GROUPS] = {
    {29, 11, 10, 70, 100, 224, 192, 0}, {26, 79, 69, 10, 150, 186, 0, 0}, {224, 69, 10, 189, 79, 220, 76, 0},
    {79, 224, 75, 10, 189, 0, 0, 0},    {29, 10, 79, 69, 222, 0, 0, 0},   {222, 68, 10, 224, 11, 0, 0, 0},
    {27, 79, 69, 10, 190, 0, 0, 0},     {79, 69, 27, 10, 190, 0, 0, 0},    {79, 224, 29, 70, 10, 189, 0, 0},
    {27, 100, 79, 70, 10, 233, 0, 0},   {222, 30, 10, 11, 69, 0, 0, 0},    {25, 69, 10, 190, 224, 0, 0, 0},
    {224, 29, 10, 69, 189, 221, 220, 0},
};
static const int livery_shares[LIVERY_COUNT][LIVERY_GROUPS] = {
    {644, 162, 71, 65, 27, 16, 15, 0}, {350, 293, 194, 105, 42, 16, 0, 0}, {517, 233, 108, 76, 34, 18, 14, 0},
    {418, 322, 175, 60, 24, 0, 0, 0},  {688, 105, 101, 56, 50, 0, 0, 0},   {658, 146, 120, 53, 23, 0, 0, 0},
    {637, 129, 120, 99, 14, 0, 0, 0},  {354, 301, 206, 124, 14, 0, 0, 0},  {326, 245, 209, 103, 84, 32, 0, 0},
    {409, 214, 193, 77, 73, 35, 0, 0},  {639, 153, 102, 54, 52, 0, 0, 0},   {715, 153, 113, 10, 9, 0, 0, 0},
    {424, 336, 88, 74, 53, 13, 11, 0},
};

static unsigned int *shown; /* what the window shows of the framebuffer */

/* The colour of 1996, as a 32-bit picture holds it. */
static unsigned int livery_plain(int index)
{
    int red, green, blue;

    livery_palette_colour(index, &red, &green, &blue);
    return paint_colour(red, green, blue);
}

/* What the window shows of a rectangle of the framebuffer, beside what it should show: the colours of the livery
 * where mask has paint (NULL is paint everywhere, and its rows are stride bytes apart) and a byte other than 0
 * stands, the colours of 1996 elsewhere. Returns how many pixels are shown in a colour of the livery; *changed is
 * how many of those are not the colour of 1996, *wrong is how many pixels are not shown as they should be. */
static int livery_shown(int livery, int scene, const unsigned char *mask, int stride, int x, int y, int width,
                        int height, int *changed, int *wrong)
{
    unsigned int table[256];
    unsigned char *bits = (unsigned char *)framebuffer;
    int row, col, count;

    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            shown[(y + row) * PAINT_WIDTH + x + col] = livery_plain(bits[(y + row) * PAINT_WIDTH + x + col]);
        }
    }
    count = paint_present(bits, shown, PAINT_WIDTH, PAINT_HEIGHT, x, y, width, height, x, y, width, height);
    livery_table(livery, scene, table);
    *changed = *wrong = 0;
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            int at = (y + row) * PAINT_WIDTH + x + col;
            int byte = bits[at];
            int painted = mask == NULL || mask[row * stride + col] != 0;
            unsigned int expected = painted && byte != 0 ? table[byte] : livery_plain(byte);

            if (shown[at] != expected) {
                (*wrong)++;
            }
            if (shown[at] != livery_plain(byte)) {
                (*changed)++;
            }
        }
    }
    return count;
}

static void livery_blank(void)
{
    memset((void *)framebuffer, 0, PAINT_WIDTH * PAINT_HEIGHT);
    paint_clear((unsigned char *)framebuffer, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
}

/* Gives every group of a layout a colour that it did not have in 1996. */
static void livery_paint(int livery, const int *target)
{
    int group;

    for (group = 0; group < livery_group_count(livery); group++) {
        int red, green, blue;

        livery_group_original(livery, group, &red, &green, &blue);
        if (red == target[0] && green == target[1] && blue == target[2]) {
            livery_set_colour(livery, group, 30, 200, 40);
        }
        else {
            livery_set_colour(livery, group, target[0], target[1], target[2]);
        }
    }
}

/* Part of a file of the game, as the game loads it. */
static int livery_load(const char *name, long offset, int size, unsigned char *to)
{
    char path[512];
    FILE *file;
    int ok;

    sprintf(path, "%s\\%s", game_folder, name);
    file = fopen(path, "rb");
    ok = file != NULL && fseek(file, offset, SEEK_SET) == 0 && fread(to, 1, (size_t)size, file) == (size_t)size;
    if (file != NULL) {
        fclose(file);
    }
    return ok;
}

/* A whole file of the game. */
static unsigned char *livery_file(const char *name, long *size)
{
    char path[512];
    unsigned char *data = NULL;
    FILE *file;

    sprintf(path, "%s\\%s", game_folder, name);
    file = fopen(path, "rb");
    if (file != NULL) {
        if (fseek(file, 0, SEEK_END) == 0 && (*size = ftell(file)) > 128 && fseek(file, 0, SEEK_SET) == 0
            && (data = malloc((size_t)*size)) != NULL && fread(data, 1, (size_t)*size, file) != (size_t)*size) {
            free(data);
            data = NULL;
        }
        fclose(file);
    }
    return data;
}

static unsigned char *livery_pcx_run(unsigned char *at, int run, int value)
{
    *at++ = (unsigned char)(0xc0 | run);
    *at++ = (unsigned char)value;
    return at;
}

/* A picture in the game's own format, 40 by 12, for one livery. Its runs pass the end of a row, as one run of the
 * picture of a pit lane does in the game: the game's reader draws such a run beside the picture, and the next row
 * begins that many places later. Row 1 is colour 10, of which five places fall beside the picture. Row 2 is the
 * colour of the livery; it begins five places late, and fifteen of its places fall beside the picture. Row 3 is
 * the colour of the livery again, and begins fifteen places late. */
static void livery_make_pcx(const char *path, int colour)
{
    unsigned char file[2048], *at = file + 128;
    FILE *out;
    int row;

    memset(file, 0, sizeof(file));
    file[0] = 0x0a;
    file[1] = 5;
    file[2] = 1;
    file[3] = 8;
    file[8] = 39;  /* xmax */
    file[10] = 11; /* ymax */
    file[65] = 1;  /* one plane */
    file[66] = 40; /* bytes of a row */
    at = livery_pcx_run(at, 40, 0);
    at = livery_pcx_run(at, 45, 10);
    at = livery_pcx_run(at, 50, colour);
    at = livery_pcx_run(at, 30, colour);
    at = livery_pcx_run(at, 10, 0);
    for (row = 4; row < 12; row++) {
        at = livery_pcx_run(at, 40, 0);
    }
    out = fopen(path, "wb");
    if (out != NULL) {
        fwrite(file, 1, (size_t)(at - file) + 768, out);
        fclose(out);
    }
}

/* What the 32-bit picture of a window holds for a pixel of an 8-bit picture whose colour number is index and
 * whose colour is (red, green, blue): the game draws bytes, and GDI turns them into what is shown. */
static unsigned int livery_window_colour(int index, int red, int green, int blue)
{
    BITMAPINFO info;
    RGBQUAD quad;
    HDC screen, from, to;
    HBITMAP from_bitmap, to_bitmap, old_from, old_to;
    unsigned char *from_bits = NULL;
    unsigned int *to_bits = NULL, value = 0;

    screen = GetDC(NULL);
    from = CreateCompatibleDC(screen);
    to = CreateCompatibleDC(screen);
    memset(&info, 0, sizeof(info));
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = 1;
    info.bmiHeader.biHeight = 1;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 8;
    info.bmiHeader.biCompression = BI_RGB;
    from_bitmap = CreateDIBSection(screen, &info, DIB_RGB_COLORS, (void **)&from_bits, NULL, 0);
    info.bmiHeader.biBitCount = 32;
    to_bitmap = CreateDIBSection(screen, &info, DIB_RGB_COLORS, (void **)&to_bits, NULL, 0);
    old_from = (HBITMAP)SelectObject(from, from_bitmap);
    old_to = (HBITMAP)SelectObject(to, to_bitmap);
    if (from_bitmap != NULL && to_bitmap != NULL && from_bits != NULL && to_bits != NULL) {
        quad.rgbBlue = (BYTE)blue;
        quad.rgbGreen = (BYTE)green;
        quad.rgbRed = (BYTE)red;
        quad.rgbReserved = 0;
        SetDIBColorTable(from, (UINT)index, 1, &quad);
        *from_bits = (unsigned char)index;
        BitBlt(to, 0, 0, 1, 1, from, 0, 0, SRCCOPY);
        value = *to_bits;
    }
    SelectObject(from, old_from);
    SelectObject(to, old_to);
    DeleteObject(from_bitmap);
    DeleteObject(to_bitmap);
    DeleteDC(from);
    DeleteDC(to);
    ReleaseDC(NULL, screen);
    return value;
}

/* The movies of the race messages ------------------------------------------------------------------------------- */

#define MOVIE_TEST_WIDTH 320
#define MOVIE_TEST_HEIGHT 200
#define MOVIE_TEST_PIXELS (MOVIE_TEST_WIDTH * MOVIE_TEST_HEIGHT)
#define MOVIE_TEST_MOST (1 + 2 * (LIVERY_COUNT - 1))
#define MOVIE_TEST_FIRST 0x80 /* where the frames of a movie of the game begin */

struct movie_test_case {
    const char *kind; /* what the name of the movie begins with, "" for a movie of two cars */
    int livery[2];
    int custom[2];    /* the liveries of the cars that the player has changed */
    int every;        /* look at every this many frames, besides the first and the last */
};

struct movie_test {
    unsigned char *file[MOVIE_TEST_MOST], *pixels[MOVIE_TEST_MOST];
    long size[MOVIE_TEST_MOST], at[MOVIE_TEST_MOST];
    int car_of[MOVIE_TEST_MOST]; /* the car whose paint a movie tells from that of the player, -1 for the player */
    int alive[MOVIE_TEST_MOST];  /* it has a frame where the last one ended */
    int count, cars, livery[2], painted[2], six_bits;
    unsigned char *mask[2], *owners;
    int *queue;
    unsigned int table[2][256];
    unsigned int *shown;
};

struct movie_test_colour {
    double hue, chroma, luma;
    int chromatic;
};

/* The next frame of a movie, drawn into pixels as draw_movie_frame of the game draws it. 0 when the movie has no
 * frame where the last one ended. */
static int movie_test_frame(unsigned char *file, long size, long *at, unsigned char *pixels)
{
    short header[8];
    unsigned char *chunks;
    long frame_size;
    int drawn;

    if (size - *at < 16) {
        return 0;
    }
    memcpy(header, file + *at, 16);
    frame_size = (long)(file[*at] | (file[*at + 1] << 8) | (file[*at + 2] << 16) | ((long)file[*at + 3] << 24));
    if ((unsigned short)header[2] != 0xf1fa || frame_size < 16 || frame_size > size - *at
        || (chunks = malloc((size_t)(frame_size - 16) + 4)) == NULL) {
        return 0;
    }
    memcpy(chunks, file + *at + 16, (size_t)(frame_size - 16));
    movie_picture = (unsigned int)pixels;
    drawn = draw_movie_frame(header, (int)chunks);
    free(chunks);
    *at += frame_size;
    return drawn == 0;
}

/* Whether the palette of a movie keeps 6 bits of a colour, which is what the palette of its first frame says. */
static int movie_test_six_bits(const unsigned char *file, long size)
{
    const unsigned char *frame = file + MOVIE_TEST_FIRST;
    long frame_size, at = 16;
    int chunks, i;

    if (size < MOVIE_TEST_FIRST + 16) {
        return 0;
    }
    frame_size = (long)(frame[0] | (frame[1] << 8) | (frame[2] << 16) | ((long)frame[3] << 24));
    if ((frame[4] | (frame[5] << 8)) != 0xf1fa || frame_size < 16 || frame_size > size - MOVIE_TEST_FIRST) {
        return 0;
    }
    chunks = frame[6] | (frame[7] << 8);
    for (i = 0; i < chunks && at + 6 <= frame_size; i++) {
        long chunk_size = (long)(frame[at] | (frame[at + 1] << 8) | (frame[at + 2] << 16) | ((long)frame[at + 3] << 24));
        int kind = frame[at + 4] | (frame[at + 5] << 8);

        if (chunk_size < 6 || chunk_size > frame_size - at) {
            break;
        }
        if (kind == 4 || kind == 0xb) {
            return kind == 0xb;
        }
        at += chunk_size;
    }
    return 0;
}

/* Where a movie carries paint, as the rule of the scenes says: where the colours of the pictures are far apart in the
 * middle half of them, without the parts of fewer than 24 pixels. The palette of a movie has four bytes for every
 * byte of a picture: blue, green, red. A pixel of paint that was looked at is 2, and stays so when its part is kept. */
static void movie_test_mask(unsigned char **pictures, int count, unsigned char *mask, int *queue)
{
    int at;

    for (at = 0; at < MOVIE_TEST_PIXELS; at++) {
        int spread = 0, channel, i, j;

        for (channel = 0; channel < 3; channel++) {
            int values[LIVERY_COUNT];

            for (i = 0; i < count; i++) {
                values[i] = movie_palette[pictures[i][at] * 4 + 2 - channel];
            }
            for (i = 0; i < count; i++) {
                for (j = i + 1; j < count; j++) {
                    if (values[j] < values[i]) {
                        int swap = values[i];
                        values[i] = values[j];
                        values[j] = swap;
                    }
                }
            }
            if (values[count - 1 - count / 4] - values[count / 4] > spread) {
                spread = values[count - 1 - count / 4] - values[count / 4];
            }
        }
        mask[at] = (unsigned char)(spread > 48);
    }
    for (at = 0; at < MOVIE_TEST_PIXELS; at++) {
        int head = 0, tail = 0, k;

        if (mask[at] != 1) {
            continue;
        }
        mask[at] = 2;
        queue[tail++] = at;
        while (head < tail) {
            int x = queue[head] % MOVIE_TEST_WIDTH, y = queue[head] / MOVIE_TEST_WIDTH, dx, dy;

            head++;
            for (dy = -1; dy <= 1; dy++) {
                for (dx = -1; dx <= 1; dx++) {
                    int xx = x + dx, yy = y + dy;

                    if (xx >= 0 && xx < MOVIE_TEST_WIDTH && yy >= 0 && yy < MOVIE_TEST_HEIGHT
                        && mask[yy * MOVIE_TEST_WIDTH + xx] == 1) {
                        mask[yy * MOVIE_TEST_WIDTH + xx] = 2;
                        queue[tail++] = yy * MOVIE_TEST_WIDTH + xx;
                    }
                }
            }
        }
        if (tail < 24) {
            for (k = 0; k < tail; k++) {
                mask[queue[k]] = 0;
            }
        }
    }
}

static void movie_test_describe(const int *rgb, struct movie_test_colour *out)
{
    int r = rgb[0], g = rgb[1], b = rgb[2];
    int high = r > g ? (r > b ? r : b) : (g > b ? g : b);
    int low = r < g ? (r < b ? r : b) : (g < b ? g : b);
    double chroma = (double)(high - low);

    out->chroma = chroma;
    out->luma = 0.299 * r + 0.587 * g + 0.114 * b;
    out->chromatic = chroma >= 24;
    out->hue = 0.0;
    if (out->chromatic) {
        double hue;

        if (high == r) {
            hue = 60.0 * ((double)(g - b) / chroma);
        }
        else if (high == g) {
            hue = 60.0 * ((double)(b - r) / chroma) + 120.0;
        }
        else {
            hue = 60.0 * ((double)(r - g) / chroma) + 240.0;
        }
        while (hue < 0.0) {
            hue += 360.0;
        }
        while (hue >= 360.0) {
            hue -= 360.0;
        }
        out->hue = hue;
    }
}

/* How far a colour is from the colour of a group. */
static double movie_test_nearness(const struct movie_test_colour *a, const struct movie_test_colour *b)
{
    double gap = a->hue - b->hue;

    if (gap < 0.0) {
        gap = -gap;
    }
    gap = gap < 360.0 - gap ? gap : 360.0 - gap;
    if (a->chromatic && b->chromatic) {
        double chroma = a->chroma - b->chroma;
        return gap + (chroma < 0.0 ? -chroma : chroma) / 8.0;
    }
    if (!a->chromatic && !b->chromatic) {
        double luma = a->luma - b->luma;
        return luma < 0.0 ? -luma : luma;
    }
    if (a->chromatic) {
        double luma = a->luma - b->luma;
        return (luma < 0.0 ? -luma : luma) + 90.0 + a->chroma / 2.0;
    }
    {
        double luma = a->luma - b->luma;
        return (luma < 0.0 ? -luma : luma) + 90.0 + b->chroma / 2.0;
    }
}

/* What a movie shows a livery in: every colour of its palette belongs to the group of the livery whose colour of 1996
 * is nearest to it, and a group that the player changed is shown in the colour the player chose, as bright or as dark
 * as the colour was beside the colour of 1996. */
static void movie_test_table(int livery, int six_bits, unsigned int *out)
{
    int index, group, channel, groups = livery_group_count(livery);
    int original[LIVERY_GROUPS][3], was[LIVERY_GROUPS][3], target[LIVERY_GROUPS][3];
    struct movie_test_colour described[LIVERY_GROUPS];

    for (group = 0; group < groups; group++) {
        livery_group_original(livery, group, &original[group][0], &original[group][1], &original[group][2]);
        livery_group_colour(livery, group, &target[group][0], &target[group][1], &target[group][2]);
        for (channel = 0; channel < 3; channel++) {
            was[group][channel] = six_bits ? original[group][channel] & 0xfc : original[group][channel];
        }
        movie_test_describe(was[group], &described[group]);
    }
    for (index = 0; index < 256; index++) {
        int rgb[3], nearest = -1;
        double best = 0.0;
        struct movie_test_colour colour;

        rgb[0] = movie_palette[index * 4 + 2];
        rgb[1] = movie_palette[index * 4 + 1];
        rgb[2] = movie_palette[index * 4];
        movie_test_describe(rgb, &colour);
        for (group = 0; group < groups; group++) {
            double distance = movie_test_nearness(&colour, &described[group]);

            if (nearest < 0 || distance < best) {
                nearest = group;
                best = distance;
            }
        }
        out[index] = paint_colour(rgb[0], rgb[1], rgb[2]);
        if (nearest >= 0 && (target[nearest][0] != original[nearest][0] || target[nearest][1] != original[nearest][1]
                             || target[nearest][2] != original[nearest][2])) {
            double luma = 0.299 * was[nearest][0] + 0.587 * was[nearest][1] + 0.114 * was[nearest][2];
            double k = (0.299 * rgb[0] + 0.587 * rgb[1] + 0.114 * rgb[2]) / (luma > 1.0 ? luma : 1.0);
            double least = 0.0, most = 0.0;
            int shown[3];

            /* a movie is a scene: no colour is shown darker or brighter than the paint of its group is in 1996 */
            if (livery_group_shades(livery, nearest, &least, &most)) {
                if (k < least) {
                    k = least;
                }
                if (k > most) {
                    k = most;
                }
            }

            for (channel = 0; channel < 3; channel++) {
                double t = target[nearest][channel];
                double value = k <= 1.0 ? t * k : t + (255.0 - t) * (1.0 - 1.0 / k);

                if (value < 0.0) {
                    value = 0.0;
                }
                if (value > 255.0) {
                    value = 255.0;
                }
                shown[channel] = (int)(value + 0.5);
            }
            out[index] = paint_colour(shown[0], shown[1], shown[2]);
        }
    }
}

/* The next frame of every movie of the test, drawn by the game's own decoder, that of the player last. 0 when the
 * movie of the player has no frame there. */
static int movie_test_decode(struct movie_test *film)
{
    int k;

    for (k = film->count - 1; k >= 0; k--) {
        if (film->alive[k]) {
            film->alive[k] = movie_test_frame(film->file[k], film->size[k], &film->at[k], film->pixels[k]);
        }
    }
    return film->alive[0];
}

/* What the window is to show of the frames that were drawn: which pixels carry paint (owners: 0, or the car + 1), and
 * the colours of the liveries. */
static void movie_test_expect(struct movie_test *film)
{
    int car, k, at;

    memset(film->owners, 0, MOVIE_TEST_PIXELS);
    for (car = 0; car < film->cars; car++) {
        unsigned char *set[MOVIE_TEST_MOST];
        int members = 0;

        if (!film->painted[car]) {
            continue;
        }
        set[members++] = film->pixels[0];
        for (k = 1; k < film->count; k++) {
            if (film->car_of[k] == car && film->alive[k]) {
                set[members++] = film->pixels[k];
            }
        }
        movie_test_mask(set, members, film->mask[car], film->queue);
        for (at = 0; at < MOVIE_TEST_PIXELS; at++) {
            if (film->mask[car][at] && film->owners[at] == 0) {
                film->owners[at] = (unsigned char)(car + 1);
            }
        }
        movie_test_table(film->livery[car], film->six_bits, film->table[car]);
    }
}

/* How many pixels of the picture of the player are not shown as they should be; *presented is how many the paint
 * layer shows. */
static int movie_test_compare(struct movie_test *film, int *presented)
{
    int at, wrong = 0, expected = 0;

    for (at = 0; at < MOVIE_TEST_PIXELS; at++) {
        film->shown[at] = 0xdeadbeefu;
    }
    *presented = paint_present(film->pixels[0], film->shown, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT, 0, 0, MOVIE_TEST_WIDTH,
                               MOVIE_TEST_HEIGHT, 0, 0, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
    for (at = 0; at < MOVIE_TEST_PIXELS; at++) {
        unsigned int should = film->owners[at] ? film->table[film->owners[at] - 1][film->pixels[0][at]] : 0xdeadbeefu;

        expected += film->owners[at] != 0;
        if (film->shown[at] != should) {
            wrong++;
        }
    }
    return wrong + abs(*presented - expected);
}

/* What livery_movie_frame took for the movie that is played, and how many ticks of the clock that is a millisecond. */
static LONGLONG movie_test_ticks, movie_test_ticks_a_ms;

/* Plays a movie of a race message as the game does, and compares what the paint layer shows of every frame that is
 * looked at with what the test makes of the same pictures. Returns how many pixels are not shown as they should be;
 * *frames is how many frames were played, *looked how many of them were looked at, *bare how many of those had no
 * paint, and *missing is set when the movie is not there. */
static int movie_test_play(struct movie_test *film, const struct movie_test_case *play, int *frames, int *looked,
                           int *bare, int *missing)
{
    char name[64];
    int wrong = 0, frame, k, car, other, presented = 0, before = 0, first = -1;
    LARGE_INTEGER now;
    LONGLONG t0;

    QueryPerformanceFrequency(&now);
    movie_test_ticks_a_ms = now.QuadPart / 1000;
    movie_test_ticks = 0;
    *frames = *looked = *bare = 0;
    *missing = 0;
    film->cars = play->kind[0] != 0 ? 1 : 2;
    film->livery[0] = play->livery[0];
    film->livery[1] = film->cars == 2 ? play->livery[1] : play->livery[0];
    if (film->cars == 2) {
        sprintf(name, "flis\\%c%cpal.fli", 'A' + film->livery[0], 'A' + film->livery[1]);
    }
    else {
        sprintf(name, "flis\\%s%cpal.fli", play->kind, 'A' + film->livery[0]);
    }
    film->car_of[0] = -1;
    film->file[0] = livery_file(name, &film->size[0]);
    if (film->file[0] == NULL) {
        *missing = 1;
        return 0;
    }
    film->count = 1;
    for (car = 0; car < film->cars; car++) {
        int letter = film->cars == 2 ? 5 + car : 5 + (int)strlen(play->kind);

        film->painted[car] = livery_is_custom(film->livery[car]) && (car == 0 || film->livery[car] != film->livery[0]);
        if (!film->painted[car]) {
            continue;
        }
        for (other = 0; other < LIVERY_COUNT; other++) {
            char beside[64];

            if (other == film->livery[car]) {
                continue;
            }
            strcpy(beside, name);
            beside[letter] = (char)('A' + other);
            if (film->cars == 2 && film->livery[0] == film->livery[1]) {
                beside[6] = (char)('A' + other);
            }
            film->file[film->count] = livery_file(beside, &film->size[film->count]);
            if (film->file[film->count] != NULL) {
                film->car_of[film->count] = car;
                film->count++;
            }
        }
    }
    film->six_bits = movie_test_six_bits(film->file[0], film->size[0]);
    for (k = 0; k < film->count; k++) {
        film->at[k] = MOVIE_TEST_FIRST;
        film->alive[k] = 1;
        film->pixels[k] = calloc(MOVIE_TEST_PIXELS, 1);
    }
    livery_movie_start(name);
    for (frame = 1; ; frame++) {
        if (!movie_test_decode(film)) {
            break;
        }
        (*frames)++;
        QueryPerformanceCounter(&now);
        t0 = now.QuadPart;
        livery_movie_frame(frame, film->pixels[0], MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
        QueryPerformanceCounter(&now);
        movie_test_ticks += now.QuadPart - t0;
        if (frame != 1 && (play->every < 1 || frame % play->every != 0)) {
            continue;
        }
        (*looked)++;
        movie_test_expect(film);
        wrong += movie_test_compare(film, &presented);
        if (presented == 0) {
            (*bare)++;
        }
        if (frame == 1) {
            first = presented;
        }
    }

    /* The picture of the last frame is shown again, after the paint layer has forgotten it. The pictures of the
     * movies are still those of that frame. */
    for (k = 0; k < film->count; k++) {
        film->alive[k] = 1;
    }
    movie_test_expect(film);
    wrong += movie_test_compare(film, &before);
    paint_clear(film->pixels[0], 0, 0, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
    livery_movie_repaint(film->pixels[0], MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
    wrong += movie_test_compare(film, &presented);
    if (presented != before) {
        wrong++;
    }

    /* The movie begins again with its first frame. */
    for (k = 0; k < film->count; k++) {
        film->at[k] = MOVIE_TEST_FIRST;
        film->alive[k] = 1;
    }
    movie_test_decode(film);
    livery_movie_frame(1, film->pixels[0], MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
    movie_test_expect(film);
    wrong += movie_test_compare(film, &presented);
    if (presented != first) {
        wrong++;
    }

    /* A frame that is not the one the game drew is left as the game drew it. */
    film->pixels[0][1234] ^= 0x40;
    livery_movie_frame(1, film->pixels[0], MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
    if (paint_present(film->pixels[0], film->shown, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT, 0, 0, MOVIE_TEST_WIDTH,
                      MOVIE_TEST_HEIGHT, 0, 0, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT) != 0) {
        wrong++;
    }
    livery_movie_stop();
    for (k = 0; k < film->count; k++) {
        free(film->file[k]);
        free(film->pixels[k]);
    }
    return wrong;
}

extern short player_team;
void draw_sponsorship_revenue_panel(void);

/* The wheels of the car from the side, as the test finds them: the rim of a wheel is the hole that the rubber of
 * the tyre holds, and the tyre is the rubber and the mark of its maker that touches the rim. */
static int side_wheels(const unsigned char *picture, int width, int height, const unsigned char *rubber,
                       const unsigned char *mark, unsigned char *wheel, int boxes[][4], int *box_count)
{
    int size = width * height, at, x, y, k, first, last, count = 0, dx, dy;
    unsigned char *seen = calloc((size_t)size, 1);
    unsigned char *hole = calloc((size_t)size, 1);
    int *queue = (int *)malloc(sizeof(int) * (size_t)size);
    int x0, x1, y0, y1;

    *box_count = 0;
    if (seen == NULL || hole == NULL || queue == NULL) {
        free(seen);
        free(hole);
        free(queue);
        return 0;
    }
    /* what the border of the picture can reach without the rubber of the tyre */
    for (at = 0; at < size; at++) {
        hole[at] = (unsigned char)(!rubber[picture[at]]);
    }
    first = last = 0;
    for (x = 0; x < width; x++) {
        for (k = 0; k < 2; k++) {
            int edge = k == 0 ? x : (height - 1) * width + x;
            if (hole[edge] && !seen[edge]) {
                seen[edge] = 1;
                queue[last++] = edge;
            }
        }
    }
    for (y = 0; y < height; y++) {
        for (k = 0; k < 2; k++) {
            int edge = k == 0 ? y * width : y * width + width - 1;
            if (hole[edge] && !seen[edge]) {
                seen[edge] = 1;
                queue[last++] = edge;
            }
        }
    }
    while (first < last) {
        int px = queue[first] % width, py = queue[first] / width;
        first++;
        for (dy = -1; dy <= 1; dy++) {
            for (dx = -1; dx <= 1; dx++) {
                int xx = px + dx, yy = py + dy;
                if (dx != 0 && dy != 0) {
                    continue;
                }
                if (xx < 0 || xx >= width || yy < 0 || yy >= height) {
                    continue;
                }
                if (hole[yy * width + xx] && !seen[yy * width + xx]) {
                    seen[yy * width + xx] = 1;
                    queue[last++] = yy * width + xx;
                }
            }
        }
    }
    /* the holes of the rubber: the rims of the wheels */
    for (at = 0; at < size; at++) {
        hole[at] = (unsigned char)(hole[at] && !seen[at]);
    }
    memset(seen, 0, (size_t)size);
    for (at = 0; at < size; at++) {
        if (!hole[at] || seen[at]) {
            continue;
        }
        /* one rim */
        first = last = 0;
        seen[at] = 1;
        queue[last++] = at;
        while (first < last) {
            int px = queue[first] % width, py = queue[first] / width;
            first++;
            for (dy = -1; dy <= 1; dy++) {
                for (dx = -1; dx <= 1; dx++) {
                    int xx = px + dx, yy = py + dy;
                    if (dx != 0 && dy != 0) {
                        continue;
                    }
                    if (xx < 0 || xx >= width || yy < 0 || yy >= height) {
                        continue;
                    }
                    if (hole[yy * width + xx] && !seen[yy * width + xx]) {
                        seen[yy * width + xx] = 1;
                        queue[last++] = yy * width + xx;
                    }
                }
            }
        }
        if (last < 40) {
            continue; /* not the rim of a wheel */
        }
        x0 = x1 = at % width;
        y0 = y1 = at / width;
        for (k = 0; k < last; k++) {
            int px = queue[k] % width, py = queue[k] / width;
            if (px < x0) {
                x0 = px;
            }
            if (px > x1) {
                x1 = px;
            }
            if (py < y0) {
                y0 = py;
            }
            if (py > y1) {
                y1 = py;
            }
        }
        if ((x1 - x0 + 1) * 5 < (y1 - y0 + 1) * 3 || (y1 - y0 + 1) * 5 < (x1 - x0 + 1) * 3) {
            continue; /* not the rim of a wheel */
        }
        if (*box_count < 8) {
            boxes[*box_count][0] = x0;
            boxes[*box_count][1] = x1;
            boxes[*box_count][2] = y0;
            boxes[*box_count][3] = y1;
            (*box_count)++;
        }
        /* the rim, and the rubber and the mark of the tyre that touches it */
        for (k = 0; k < last; k++) {
            int px = queue[k] % width, py = queue[k] / width;
            wheel[py * width + px] = 1;
            for (dy = -1; dy <= 1; dy++) {
                for (dx = -1; dx <= 1; dx++) {
                    int xx = px + dx, yy = py + dy;
                    if ((dx != 0 && dy != 0) || xx < 0 || xx >= width || yy < 0 || yy >= height) {
                        continue;
                    }
                    if (rubber[picture[yy * width + xx]] || mark[picture[yy * width + xx]]) {
                        wheel[yy * width + xx] = 1;
                    }
                }
            }
        }
    }
    for (at = 0; at < size; at++) {
        count += wheel[at];
    }
    free(seen);
    free(hole);
    free(queue);
    return count;
}

/* Where the 13 liveries differ: the paint of 1996, as livery.c finds it. */
static void livery_clean_mask(const unsigned char **pictures, int width, int height, unsigned char *mask)
{
    int at, size = width * height, livery, channel;
    unsigned char colour[LIVERY_COUNT][3];

    for (at = 0; at < size; at++) {
        int varying = 0, dark = 1, range = 0;

        for (livery = 0; livery < LIVERY_COUNT; livery++) {
            int red, green, blue;
            livery_palette_colour(pictures[livery][at], &red, &green, &blue);
            colour[livery][0] = (unsigned char)red;
            colour[livery][1] = (unsigned char)green;
            colour[livery][2] = (unsigned char)blue;
            if (livery > 0 && pictures[livery][at] != pictures[0][at]) {
                varying = 1;
            }
        }
        for (channel = 0; channel < 3; channel++) {
            int low = 255, high = 0;
            for (livery = 0; livery < LIVERY_COUNT; livery++) {
                int value = colour[livery][channel];
                if (value < low) {
                    low = value;
                }
                if (value > high) {
                    high = value;
                }
            }
            if (high > 110) {
                dark = 0;
            }
            if (high - low > range) {
                range = high - low;
            }
        }
        mask[at] = (unsigned char)(varying && !(dark && range <= 48));
    }
}

static void check_livery(void)
{
    static const char ini[] = ".\\game_test_livery.ini", text[] = "game_test_livery.txt", save[] = "game_test_livery.gps";
    static const char sidecar[] = "game_test_livery.liv";
    static const int target[3] = {200, 30, 40}; /* what the first group of a layout is given */
    static const int paint[3] = {83, 131, 199}; /* the colour of 1996 that stands for it, number 29 */
    const char *folder = getenv("GPM2_FOLDER");
    unsigned char *bits, *other = NULL, *data = NULL, *side, *copy;
    unsigned char before[LIVERY_STATE], after[LIVERY_STATE];
    unsigned int table[256];
    const unsigned char *picture, *mask, *second, *second_mask;
    char path[512];
    FILE *file;
    long size = 0;
    double target_luma = 0.299 * target[0] + 0.587 * target[1] + 0.114 * target[2];
    int livery, group, preset, index, layout, wrong, changed, count, width, height, at, red, green, blue;

    if (folder == NULL || folder[0] == 0 || strlen(folder) >= 260) {
        printf("skipped: GPM2_FOLDER must name the folder of the game, whose pictures the liveries are made from\n");
        return;
    }
    remove(ini);
    SetEnvironmentVariableA("GPM2X_INI", ini);
    load_options();
    strcpy(game_folder, folder);
    bits = calloc(PAINT_HEIGHT, PAINT_WIDTH);
    shown = malloc(PAINT_WIDTH * PAINT_HEIGHT * sizeof(*shown));
    framebuffer = (int)bits;
    saved_screen = (int)calloc(PAINT_HEIGHT, PAINT_WIDTH);
    if (bits == NULL || shown == NULL || saved_screen == 0) {
        check(0, "the livery test has memory");
        return;
    }
    paint_open(bits);
    check(livery_load("tcars16a.edy", 0, LIVERY_COUNT * 16 * 64, car_pictures)
              && livery_load("tcars16b.edy", 0, LIVERY_COUNT * 16 * 64, car_pictures + 0x36b0),
          "the sprites of the track are loaded as the game loads them");

    /* With the option off nothing of this is there. */
    set_option(OPTION_LIVERY_EDITOR, 0);
    same(livery_open(), 0, "with the option off the pictures are not read");
    draw_picture(3 * 16 + 5, 100, 50, 8, 8, car_pictures);
    check(!paint_has(bits) && livery_active() == 0, "and a car is drawn as in 1996");

    /* The paint of the 13 layouts. */
    set_option(OPTION_LIVERY_EDITOR, 1);
    same(livery_open(), 1, "with the option on the pictures of the game are read");
    wrong = 0;
    for (livery = 0; livery < LIVERY_COUNT; livery++) {
        int groups = 0, last = 1000;

        while (groups < LIVERY_GROUPS && livery_colours[livery][groups] != 0) {
            groups++;
        }
        if (livery_group_count(livery) != groups) {
            wrong++;
            continue;
        }
        for (group = 0; group < groups; group++) {
            int share = livery_group_share(livery, group);

            livery_group_original(livery, group, &red, &green, &blue);
            if (livery_plain(livery_colours[livery][group]) != paint_colour(red, green, blue)
                || share < livery_shares[livery][group] - 1 || share > livery_shares[livery][group] + 1 || share > last) {
                wrong++;
            }
            last = share;
        }
    }
    same(wrong, 0, "the paint of every layout falls into the groups of its 1996 colours, the largest first");

    wrong = 0;
    for (livery = 0; livery < LIVERY_COUNT; livery++) {
        for (index = 0; index < 2; index++) { /* a car alone, and a car in a scene */
            livery_table(livery, index, table);
            for (at = 0; at < 256; at++) {
                if (table[at] != livery_plain(at)) {
                    wrong++;
                }
            }
        }
    }
    same(wrong, 0, "a livery that nobody changed is drawn in the 256 colours of 1996");
    same(livery_custom_count(), 0, "and none is one of the player's own");
    wrong = 0;
    for (at = 1; at < 256; at++) {
        livery_palette_colour(at, &red, &green, &blue);
        if (livery_plain(at) != livery_window_colour(at, red, green, blue)) {
            wrong++;
        }
    }
    same(wrong, 0, "which are the colours that the window shows for them");

    /* A colour of the player's own. */
    same(livery_set_colour(0, 0, target[0], target[1], target[2]), 1, "a group of a layout takes a colour");
    check(livery_is_custom(0) && livery_custom_count() == 1, "and the livery is one of the player's own");
    livery_group_colour(0, 0, &red, &green, &blue);
    check(red == target[0] && green == target[1] && blue == target[2], "which is the one that was chosen");
    livery_table(0, 0, table);
    same(table[livery_colours[0][0]], livery_window_colour(livery_colours[0][0], target[0], target[1], target[2]),
         "the colour that stands for the group is drawn as it is");
    picture = livery_view(LIVERY_VIEW_TOP, 0, 0, &width, &height, &mask);
    check(picture != NULL && mask != NULL && width == 210 && height == 480, "the car from above is there, and where its paint is");
    wrong = changed = 0;
    for (at = 0; picture != NULL && mask != NULL && at < width * height; at++) {
        int byte = picture[at];
        double was, now, k;

        if (byte == 0 || mask[at] == 0 || table[byte] == livery_plain(byte)) {
            continue;
        }
        changed++;
        livery_palette_colour(byte, &red, &green, &blue);
        was = 0.299 * red + 0.587 * green + 0.114 * blue;
        now = 0.299 * ((table[byte] >> 16) & 0xff) + 0.587 * ((table[byte] >> 8) & 0xff) + 0.114 * (table[byte] & 0xff);
        k = was / (0.299 * paint[0] + 0.587 * paint[1] + 0.114 * paint[2]);
        if (k <= 1.0 ? now - target_luma * k > 1.5 || target_luma * k - now > 1.5 : now < target_luma - 1.5) {
            wrong++;
        }
    }
    check(changed > 0 && wrong == 0, "every colour of the group is drawn as bright or as dark as it was");
    livery_reset(0);
    check(!livery_is_custom(0) && livery_custom_count() == 0, "and the layout can be put back to 1996");

    livery_set_colour(0, 0, 1, 2, 3);
    livery_set_colour(7, 1, 4, 5, 6);
    livery_get_all(before);
    livery_reset_all();
    same(livery_custom_count(), 0, "every layout is back to 1996");
    livery_set_all(before);
    livery_get_all(after);
    check(livery_custom_count() == 2 && memcmp(before, after, sizeof(before)) == 0,
          "and the colours of before come back, as a cancel puts them back");
    livery_reset_all();

    /* The liveries of the seasons since 1996. A preset of a layout of 1996 gives the group whose colour of 1996 is
     * nearest to its first pair that pair's colour; a preset of a design gives the groups of the design their
     * colours, the first pair the body. */
    wrong = 0;
    for (preset = 0; preset < LIVERY_PRESETS; preset++) {
        const unsigned char *pair = livery_presets[preset].colour[0];
        int nearest = -1, distance = 1000, other, slot;

        layout = livery_preset_layout(preset);
        slot = layout < LIVERY_COUNT ? layout : 0;
        if (layout < 0 || layout >= LIVERY_LAYOUTS || livery_preset_name(preset)[0] == 0
            || livery_preset_year(preset) < 1997 || livery_preset_year(preset) > 2026
            || livery_apply_preset(slot, preset) < 1 || !livery_is_custom(slot) || livery_layout(slot) != layout) {
            wrong++;
            continue;
        }
        for (other = 0; other < preset; other++) {
            if (strcmp(livery_preset_name(other), livery_preset_name(preset)) == 0) {
                wrong++;
            }
        }
        if (layout < LIVERY_COUNT) {
            for (group = 0; group < livery_group_count(slot); group++) {
                int gap;

                livery_group_original(slot, group, &red, &green, &blue);
                gap = abs(red - pair[0]) + abs(green - pair[1]) + abs(blue - pair[2]);
                if (gap < distance) {
                    nearest = group;
                    distance = gap;
                }
            }
            if (nearest < 0 || distance > 90) {
                wrong++;
                continue;
            }
            livery_group_colour(slot, nearest, &red, &green, &blue);
            if (red != pair[3] || green != pair[4] || blue != pair[5]) {
                wrong++;
            }
        }
        else {
            if (livery_presets[preset].pairs != livery_group_count(slot)) {
                wrong++;
                continue;
            }
            for (group = 0; group < livery_group_count(slot); group++) {
                const unsigned char *colour = livery_presets[preset].colour[group];

                livery_group_colour(slot, group, &red, &green, &blue);
                if (red != colour[3] || green != colour[4] || blue != colour[5]) {
                    wrong++;
                }
            }
        }
        livery_reset_all();
        livery_set_layout(slot, slot);
    }
    same(wrong, 0, "each of the 40 liveries since 1996 gives its layout the colours of the real car");
    livery_reset_all();

    /* The designs: the layouts that are not of 1996, which are drawn over the pictures of a livery. */
    {
        int design, slot, heading, paint, groups, expected, row, col, drawn;
        unsigned char *scene;

        wrong = 0;
        for (design = 0; design < LIVERY_DESIGNS; design++) {
            const struct livery_design *d = &livery_designs[design];
            int total = 0;

            slot = design % LIVERY_COUNT;
            if (!livery_set_layout(slot, LIVERY_COUNT + design) || livery_layout(slot) != LIVERY_COUNT + design
                || !livery_is_custom(slot) || livery_group_count(slot) != d->groups
                || strcmp(livery_layout_name(LIVERY_COUNT + design), d->name) != 0) {
                wrong++;
                continue;
            }
            for (group = 0; group < d->groups; group++) {
                livery_group_colour(slot, group, &red, &green, &blue);
                if (red != d->colour[group][0] || green != d->colour[group][1] || blue != d->colour[group][2]) {
                    wrong++;
                }
                total += livery_group_share(slot, group);
            }
            if (total < 950 || total > 1000) {
                wrong++;
            }
            /* every pixel of the paint of the car from above belongs to a group of the design, and is drawn in it */
            picture = livery_view(LIVERY_VIEW_TOP, slot, 0, &width, &height, &mask);
            if (picture == NULL || mask == NULL || width != 210 || height != 480) {
                wrong++;
                continue;
            }
            paint = groups = expected = 0;
            for (at = 0; at < width * height; at++) {
                if (mask[at] != 0) {
                    paint++;
                    if (mask[at] > d->groups) {
                        groups++;
                    }
                }
            }
            /* The car from above is taller than the framebuffer: draw the part of it that fits. */
            drawn = height < PAINT_HEIGHT ? height : PAINT_HEIGHT;
            livery_blank();
            for (row = 0; row < drawn; row++) {
                for (col = 0; col < width; col++) {
                    unsigned char byte = picture[row * width + col];
                    bits[row * PAINT_WIDTH + col] = byte;
                    if (mask[row * width + col] != 0 && byte != 0) {
                        expected++;
                    }
                }
            }
            livery_picture_drawn(slot, 0, picture, mask, 0, 0, width, drawn, 1);
            for (row = 0; row < drawn; row++) {
                for (col = 0; col < width; col++) {
                    shown[row * PAINT_WIDTH + col] = livery_plain(bits[row * PAINT_WIDTH + col]);
                }
            }
            count = paint_present(bits, shown, PAINT_WIDTH, PAINT_HEIGHT, 0, 0, width, drawn, 0, 0, width, drawn);
            if (paint < 30000 || groups != 0 || count != expected) {
                wrong++;
            }
            for (heading = 0; heading < 16; heading++) {
                if (livery_view(LIVERY_VIEW_SPRITE_A, slot, heading, &width, &height, &mask) == NULL || mask == NULL) {
                    wrong++;
                }
            }
            /* a design leaves the layouts of 1996 alone */
            livery_set_layout(slot, slot);
            if (livery_layout(slot) != slot || livery_is_custom(slot)) {
                wrong++;
            }
        }
        same(wrong, 0, "every design draws its groups over the pictures of a livery, and leaves the layouts of 1996 alone");

        /* The layout of a livery is part of what a cancel puts back, and of the file beside a saved game. */
        livery_set_layout(2, LIVERY_COUNT + 1);
        livery_set_colour(2, 1, 10, 20, 30);
        livery_get_all(before);
        livery_set_layout(2, 2);
        livery_set_all(before);
        livery_get_all(after);
        check(livery_layout(2) == LIVERY_COUNT + 1 && memcmp(before, after, sizeof(before)) == 0,
              "the design of a livery comes back with the colours, as a cancel puts them back");
        file = fopen(text, "w");
        same(file != NULL ? livery_write(file, 2, "Design") : 0, 1, "a livery with a design is written to a file");
        if (file != NULL) {
            fclose(file);
        }
        livery_set_layout(2, 2);
        livery_reset(2);
        file = fopen(text, "r");
        same(file != NULL ? livery_read(file, 1, &layout) : 0, 1, "and read again");
        if (file != NULL) {
            fclose(file);
        }
        livery_group_colour(2, 1, &red, &green, &blue);
        check(layout == 2 && livery_layout(2) == LIVERY_COUNT + 1 && red == 10 && green == 20 && blue == 30,
              "with its design and its colours");
        livery_reset_all();
        check(livery_layout(2) == 2 && !livery_is_custom(2),
              "and a reset of every livery puts the design back to the layout of 1996");

        /* A scene shows a design in the groups it gives the groups of 1996. */
        livery_set_layout(0, LIVERY_COUNT + 4);
        livery_set_colour(0, 0, target[0], target[1], target[2]);
        livery_set_colour(0, 1, 30, 200, 40);
        livery_blank();
        sprintf(path, "%s\\tvs\\pitsA.pcx", folder);
        same(load_page_picture(path, 0, 0, 0, 200, 0x34), 1, "a picture of a scene is loaded for a design");
        mask = livery_scene_mask(LIVERY_FAMILY_PITS, &width, &height);
        count = mask != NULL ? livery_shown(0, 1, mask, width, 0, 0, width, height - 1, &changed, &wrong) : 0;
        check(count > 0 && changed > 0 && wrong == 0,
              "and a design shows in it in the groups it gives the groups of 1996");
        scene = livery_scene_picture(LIVERY_FAMILY_PITS, 0, &width, &height);
        mask = livery_scene_mask(LIVERY_FAMILY_PITS, &width, &height);
        livery_blank();
        if (scene != NULL && mask != NULL) {
            for (row = 0; row < height - 1; row++) {
                memcpy(bits + row * PAINT_WIDTH, scene + row * width, width);
            }
            livery_picture_drawn(0, 1, scene, mask, 0, 0, width, height - 1, 1);
            count = livery_shown(0, 1, mask, width, 0, 0, width, height - 1, &changed, &wrong);
        }
        else {
            count = 0;
        }
        check(scene != NULL && mask != NULL && count > 0 && wrong == 0,
              "and a scene mask is drawn with the groups of the design");
        free(scene);
        livery_reset_all();
    }

    /* A livery as text, to share it, and beside a saved game. */
    livery_set_colour(0, 0, 200, 30, 40);
    livery_set_colour(5, 2, 1, 2, 3);
    livery_get_all(before);
    file = fopen(text, "w");
    same(file != NULL ? livery_write(file, -1, "Test") : 0, 2, "two liveries are written to a file");
    if (file != NULL) {
        fclose(file);
    }
    livery_reset_all();
    file = fopen(text, "r");
    same(file != NULL ? livery_read(file, 0, &layout) : 0, 1, "and read again");
    if (file != NULL) {
        fclose(file);
    }
    same(layout, 0, "the file begins with the layout of the first livery");
    livery_get_all(after);
    check(memcmp(before, after, sizeof(before)) == 0, "with every colour as it was written");

    livery_reset_all();
    livery_set_colour(9, 1, 10, 20, 30);
    file = fopen(text, "r");
    same(file != NULL ? livery_read(file, 1, &layout) : 0, 1, "one livery is taken from the file");
    if (file != NULL) {
        fclose(file);
    }
    check(layout == 0 && livery_is_custom(0) && !livery_is_custom(5) && livery_is_custom(9),
          "and the others are left as they are");

    file = fopen(text, "w");
    if (file != NULL) {
        fputs("gpm2x-livery 2\nlivery 0\n", file);
        fclose(file);
    }
    file = fopen(text, "r");
    same(file != NULL ? livery_read(file, 0, NULL) : 1, 0, "a file of another version is not read");
    if (file != NULL) {
        fclose(file);
    }

    /* A file that holds no livery leaves the liveries of the player alone. */
    livery_reset_all();
    livery_set_colour(0, 0, 200, 30, 40);
    livery_set_colour(5, 2, 1, 2, 3);
    livery_get_all(before);
    file = fopen(text, "w");
    if (file != NULL) {
        fputs("gpm2x-livery 1\n", file);
        fclose(file);
    }
    file = fopen(text, "r");
    same(file != NULL ? livery_read(file, 0, &layout) : 1, 0, "a file without a livery in it is not read");
    if (file != NULL) {
        fclose(file);
    }
    livery_get_all(after);
    check(layout == -1 && livery_custom_count() == 2 && memcmp(before, after, sizeof(before)) == 0,
          "and leaves the liveries of the player as they are");
    file = fopen(text, "w");
    if (file != NULL) {
        fputs("gpm2x-livery 1\nlivery 99\ncolour 1,2,3 4,5,6\n", file);
        fclose(file);
    }
    file = fopen(text, "r");
    same(file != NULL ? livery_read(file, 0, &layout) : 1, 0, "nor is a file whose livery is not one of the 13");
    if (file != NULL) {
        fclose(file);
    }
    same(livery_custom_count(), 2, "which leaves them as they are as well");

    /* A design line that names no design leaves the livery at its layout of 1996, and its colour lines are not taken. */
    livery_reset_all();
    file = fopen(text, "w");
    if (file != NULL) {
        fputs("gpm2x-livery 1\nlivery 0\ndesign 99\ncolour 83,131,199 200,30,40\n", file);
        fclose(file);
    }
    file = fopen(text, "r");
    same(file != NULL ? livery_read(file, 1, &layout) : 0, 1,
         "a livery whose design is not one of them is read as of 1996");
    if (file != NULL) {
        fclose(file);
    }
    livery_group_colour(0, 0, &red, &green, &blue);
    check(layout == 0 && livery_layout(0) == 0 && red == 83 && green == 131 && blue == 199 && !livery_is_custom(0),
          "and the colour lines after it are not taken");
    livery_reset_all();

    livery_reset_all();
    livery_set_colour(0, 0, 200, 30, 40);
    livery_set_colour(5, 2, 1, 2, 3);
    livery_get_all(before);
    livery_sidecar_save(save);
    file = fopen(sidecar, "r");
    check(file != NULL, "a saved game has a file of liveries beside it");
    if (file != NULL) {
        fclose(file);
    }
    livery_reset_all();
    livery_sidecar_load(save);
    livery_get_all(after);
    check(memcmp(before, after, sizeof(before)) == 0, "which brings the liveries back");
    livery_reset_all();
    livery_sidecar_save(save);
    file = fopen(sidecar, "r");
    check(file == NULL, "a saved game with the liveries of 1996 has none");
    livery_set_colour(3, 0, 9, 9, 9);
    livery_sidecar_load("game_test_livery_missing.gps");
    same(livery_custom_count(), 0, "and a saved game without one has the liveries of 1996");
    livery_set_colour(3, 0, 9, 9, 9);
    file = fopen(sidecar, "w");
    if (file != NULL) {
        fputs("gpm2x-livery 1\n", file);
        fclose(file);
    }
    livery_sidecar_load(save);
    same(livery_custom_count(), 0, "and so has a saved game whose file beside it holds no livery");

    /* The file beside a saved game is named after it, however its path is written. */
    CreateDirectoryA("livery_test.d", NULL);
    livery_set_colour(3, 0, 9, 9, 9);
    livery_sidecar_save("livery_test.d/saved");
    file = fopen("livery_test.d/saved.liv", "r");
    check(file != NULL, "a saved game named with a slash has its file beside it");
    if (file != NULL) {
        fclose(file);
    }
    DeleteFileA("livery_test.d/saved.liv");
    DeleteFileA("livery_test.liv");
    RemoveDirectoryA("livery_test.d");

    /* A car on the track. */
    livery_reset_all();
    livery_set_colour(3, 0, target[0], target[1], target[2]);
    livery_blank();
    draw_picture(3 * 16 + 5, 100, 50, 8, 8, car_pictures);
    picture = livery_view(LIVERY_VIEW_SPRITE_A, 3, 5, &width, &height, &mask);
    count = livery_shown(3, 0, mask, 8, 100, 50, 8, 8, &changed, &wrong);
    check(picture != NULL && count > 0 && changed > 0 && wrong == 0, "a car on the track is drawn in the colours of its livery");

    picture = livery_view(LIVERY_VIEW_SIDE, 4, 0, &width, &height, &mask);
    side = malloc(128 * 30);
    check(picture != NULL && side != NULL && width == 128 && height == 30, "the car from the side is there");
    if (picture != NULL && side != NULL && mask != NULL) {
        memcpy(side, picture, 128 * 30);
        livery_set_colour(4, 0, 10, 200, 60);
        draw_picture(0, 200, 60, 128, 30, side);
        count = livery_shown(4, 0, mask, 128, 200, 60, 128, 30, &changed, &wrong);
        check(count > 0 && changed > 0 && wrong == 0, "and is drawn in them wherever its picture lies");
    }
    free(side);

    /* The tyres of a car are not paint: the wheel of the car from the side and the tyres of the cars on the track keep
     * the colours they have in 1996, however the livery is changed. */
    {
        static const int tyre_rubber[7][3] = { { 11, 15, 15 }, { 27, 51, 47 }, { 27, 63, 63 }, { 27, 75, 79 },
                                              { 55, 83, 79 }, { 67, 99, 91 }, { 83, 115, 107 } };
        static const int tyre_mark[2][3] = { { 255, 219, 0 }, { 207, 115, 47 } };
        unsigned char rubber[256], mark[256];
        unsigned char *wheels[LIVERY_COUNT];
        unsigned char paint_of_1996[128 * 30];
        const unsigned char *side_pictures[LIVERY_COUNT];
        int boxes[LIVERY_COUNT][8][4];
        int box_count[LIVERY_COUNT];
        unsigned int pixels[128 * 30];
        int heading, view, found, k;

        memset(rubber, 0, sizeof(rubber));
        memset(mark, 0, sizeof(mark));
        for (index = 0; index < 256; index++) {
            livery_palette_colour(index, &red, &green, &blue);
            for (k = 0; k < 7; k++) {
                if (red == tyre_rubber[k][0] && green == tyre_rubber[k][1] && blue == tyre_rubber[k][2]) {
                    rubber[index] = 1;
                }
            }
            for (k = 0; k < 2; k++) {
                if (red == tyre_mark[k][0] && green == tyre_mark[k][1] && blue == tyre_mark[k][2]) {
                    mark[index] = 1;
                }
            }
        }
        /* the layouts of 1996, so that the pictures and the paint are the ones of 1996 */
        livery_get_all(before);
        livery_reset_all();
        for (livery = 0; livery < LIVERY_COUNT; livery++) {
            wheels[livery] = calloc(128 * 30, 1);
        }
        /* the wheels of every layout, and where the paint of every layout is */
        wrong = 0;
        for (livery = 0; livery < LIVERY_COUNT; livery++) {
            picture = livery_view(LIVERY_VIEW_SIDE, livery, 0, &width, &height, &mask);
            if (wheels[livery] == NULL || picture == NULL || mask == NULL || width != 128 || height != 30) {
                wrong++;
                continue;
            }
            count = side_wheels(picture, width, height, rubber, mark, wheels[livery], boxes[livery], &box_count[livery]);
            if (count < 150) {
                wrong++; /* the wheels of the car are found */
            }
            for (at = 0; at < width * height; at++) {
                if (wheels[livery][at] && mask[at]) {
                    wrong++; /* a wheel is not paint */
                }
            }
        }
        same(wrong, 0, "the wheels of the cars from the side are not paint");

        /* and the paint of 1996 that is not a wheel is still paint: the wheel of one team is not the paint of
         * another, and the paint of a team is not held back by a hole that is not a wheel */
        for (livery = 0; livery < LIVERY_COUNT; livery++) {
            side_pictures[livery] = livery_view(LIVERY_VIEW_SIDE, livery, 0, &width, &height, &mask);
        }
        livery_clean_mask(side_pictures, 128, 30, paint_of_1996);
        wrong = 0;
        for (livery = 0; livery < LIVERY_COUNT; livery++) {
            picture = livery_view(LIVERY_VIEW_SIDE, livery, 0, &width, &height, &mask);
            if (picture == NULL || mask == NULL) {
                wrong++;
                continue;
            }
            for (at = 0; at < width * height; at++) {
                int inside = 0;
                if (!paint_of_1996[at] || rubber[picture[at]] || mark[picture[at]]) {
                    continue; /* the paint of 1996 that is the tyre or the mark of its maker is the tyre */
                }
                for (k = 0; k < box_count[livery]; k++) {
                    if (boxes[livery][k][0] <= at % width && at % width <= boxes[livery][k][1]
                        && boxes[livery][k][2] <= at / width && at / width <= boxes[livery][k][3]) {
                        inside = 1;
                    }
                }
                if (!inside && !mask[at]) {
                    wrong++; /* the paint of 1996 outside the wheels is still paint */
                }
            }
        }
        same(wrong, 0, "and the paint of 1996 that is not a wheel is still paint");

        /* the paint of a layout is its own: the wheel of one team is not the paint of another */
        wrong = 0;
        for (livery = 0; livery < LIVERY_COUNT; livery++) {
            found = 0;
            picture = livery_view(LIVERY_VIEW_SIDE, livery, 0, &width, &height, &mask);
            if (picture == NULL || mask == NULL) {
                wrong++;
                continue;
            }
            for (at = 0; at < width * height; at++) {
                if (!mask[at] || wheels[livery] == NULL || wheels[livery][at]) {
                    continue;
                }
                for (k = 0; k < LIVERY_COUNT; k++) {
                    if (k != livery && wheels[k] != NULL && wheels[k][at]) {
                        found++;
                        break;
                    }
                }
            }
            if (found == 0) {
                wrong++; /* the paint of this layout is not held back by the wheel of another */
            }
        }
        same(wrong, 0, "and the wheel of one team is not the paint of another");

        /* and the wheel keeps the colours it has in 1996, however the livery is changed */
        wrong = 0;
        for (livery = 0; livery < LIVERY_COUNT; livery++) {
            picture = livery_view(LIVERY_VIEW_SIDE, livery, 0, &width, &height, &mask);
            if (picture == NULL || wheels[livery] == NULL) {
                wrong++;
                continue;
            }
            for (group = 0; group < livery_group_count(livery); group++) {
                livery_set_colour(livery, group, 10, 200, 60);
            }
            livery_view_pixels(LIVERY_VIEW_SIDE, livery, 0, pixels, &width, &height);
            for (at = 0; at < width * height; at++) {
                if (wheels[livery][at] && picture[at] != 0 && (pixels[at] & 0xffffff) != livery_plain(picture[at])) {
                    wrong++;
                }
            }
        }
        same(wrong, 0, "the wheels of the cars from the side keep the colours they have in 1996");

        /* and a design of its own leaves the wheel alone too: the map of a design is the map of the livery it is
         * drawn on */
        wrong = 0;
        for (livery = 0; livery < LIVERY_COUNT; livery++) {
            picture = livery_view(LIVERY_VIEW_SIDE, livery, 0, &width, &height, &mask);
            if (picture == NULL || wheels[livery] == NULL) {
                wrong++;
                continue;
            }
            if (!livery_set_layout(livery, LIVERY_COUNT + livery % LIVERY_DESIGNS)) {
                wrong++;
                continue;
            }
            livery_view_pixels(LIVERY_VIEW_SIDE, livery, 0, pixels, &width, &height);
            for (at = 0; at < width * height; at++) {
                if (wheels[livery][at] && picture[at] != 0 && (pixels[at] & 0xffffff) != livery_plain(picture[at])) {
                    wrong++;
                }
            }
            livery_set_layout(livery, livery);
        }
        same(wrong, 0, "and the wheels of a car with a design of its own keep the colours they have in 1996");

        /* and the tyres of the cars on the track are not paint either */
        wrong = 0;
        for (livery = 0; livery < LIVERY_COUNT; livery++) {
            for (view = LIVERY_VIEW_SPRITE_A; view <= LIVERY_VIEW_SPRITE_B; view++) {
                for (heading = 0; heading < 16; heading++) {
                    picture = livery_view(view, livery, heading, &width, &height, &mask);
                    if (picture == NULL || mask == NULL) {
                        wrong++;
                        continue;
                    }
                    for (at = 0; at < width * height; at++) {
                        if (mask[at] && (rubber[picture[at]] || mark[picture[at]])) {
                            wrong++;
                        }
                    }
                }
            }
        }
        same(wrong, 0, "and the tyres of the cars on the track are not paint either");

        for (livery = 0; livery < LIVERY_COUNT; livery++) {
            free(wheels[livery]);
        }
        livery_set_all(before);
    }

    /* What is drawn over a car is not shown in the colours of its livery. */
    livery_blank();
    draw_picture(3 * 16 + 5, 100, 50, 8, 8, car_pictures);
    picture = livery_view(LIVERY_VIEW_SPRITE_A, 3, 5, &width, &height, &mask);
    count = livery_shown(3, 0, mask, 8, 100, 50, 8, 8, &changed, &wrong);
    copy = malloc(64);
    if (picture != NULL && mask != NULL && copy != NULL) {
        int left;

        memcpy(copy, mask, 64);
        memset(regular_font + 4, 0x0f, 4); /* the second letter of a font of 2 by 2 */
        glyph_index = 1;
        glyph_x = 100;
        glyph_y = 50;
        draw_font_letter(7, 0, 2, 2);
        copy[0] = copy[1] = copy[8] = copy[9] = 0;
        glyph_index = 0x0b;
        draw_horizontal_line(102, 50, 6);
        for (index = 2; index < 8; index++) {
            copy[index] = 0;
        }
        draw_vertical_line(100, 52, 6);
        for (index = 2; index < 8; index++) {
            copy[index * 8] = 0;
        }
        draw_pixel(101, 53);
        copy[3 * 8 + 1] = 0;
        left = livery_shown(3, 0, copy, 8, 100, 50, 8, 8, &changed, &wrong);
        check(wrong == 0 && left < count, "a letter, a line and a pixel over the car are drawn as the game draws them");
    }
    free(copy);

    /* What was saved with the screen comes back with it. */
    livery_blank();
    draw_picture(3 * 16 + 5, 100, 50, 8, 8, car_pictures);
    picture = livery_view(LIVERY_VIEW_SPRITE_A, 3, 5, &width, &height, &mask);
    count = livery_shown(3, 0, mask, 8, 100, 50, 8, 8, &changed, &wrong);
    save_screen();
    livery_blank();
    check(!paint_has(bits), "the screen is cleared");
    restore_screen();
    check(livery_shown(3, 0, mask, 8, 100, 50, 8, 8, &changed, &wrong) == count && wrong == 0,
          "what was saved with the screen comes back with it");
    save_screen();
    draw_picture(3 * 16 + 6, 100, 50, 8, 8, car_pictures); /* another sprite of the same livery over it */
    restore_screen();
    check(livery_shown(3, 0, mask, 8, 100, 50, 8, 8, &changed, &wrong) == count && wrong == 0,
          "even when the same livery drew another of its pictures in between");
    paint_clear(bits, 100, 50, 8, 8);
    restore_area(100, 50, 7, 7);
    check(livery_shown(3, 0, mask, 8, 100, 50, 8, 8, &changed, &wrong) == count && wrong == 0,
          "and an area that is put back brings the paint of its pixels");

    /* What the game copies to the saved screen takes the paint of its pixels with it. */
    livery_blank();
    save_screen(); /* the saved screen holds no paint where the car is about to be drawn */
    draw_picture(3 * 16 + 6, 300, 200, 8, 8, car_pictures);
    second = livery_view(LIVERY_VIEW_SPRITE_A, 3, 6, &width, &height, &second_mask);
    count = livery_shown(3, 0, second_mask, 8, 300, 200, 8, 8, &changed, &wrong);
    copy_to_saved_screen(300, 200, 7, 7);
    livery_blank();
    restore_area(300, 200, 7, 7);
    check(second != NULL && count > 0 && livery_shown(3, 0, second_mask, 8, 300, 200, 8, 8, &changed, &wrong) == count
              && wrong == 0,
          "and what is copied to the saved screen brings the paint of its pixels");

    /* A picture of a car from above, as a page of the game loads it. The game draws one row less than the picture
     * has, so a part of its height is asked for, as the pages do that show a car. */
    livery_blank();
    other = calloc(PAINT_HEIGHT, PAINT_WIDTH);
    sprintf(path, "%s\\cars\\carovr3.pcx", folder);
    data = livery_file("cars\\carovr3.pcx", &size);
    same(load_page_picture(path, 100, 0, 0, 200, 0x34), 1, "the picture of a car from above is loaded");
    check(data != NULL && other != NULL, "and its file is read");
    if (data != NULL && other != NULL) {
        int columns = data[0x42] | (data[0x43] << 8), rows = data[10] | (data[11] << 8), drawn = 0, row, same_picture;

        unpack_pcx((char *)other, (char *)data + 128, 100, 100 + columns, 200, 0x34);
        for (at = 0; at < 200 * PAINT_WIDTH; at++) {
            drawn += bits[at] != 0;
        }
        check(rows == 479 && drawn > 0 && memcmp(bits, other, PAINT_WIDTH * PAINT_HEIGHT) == 0,
              "as the game's own reader draws it");
        picture = livery_view(LIVERY_VIEW_TOP, 3, 0, &width, &height, &mask);
        same_picture = picture != NULL && width == columns && height == rows + 1;
        for (row = 0; same_picture && row < 200; row++) {
            same_picture = memcmp(picture + row * columns, other + row * PAINT_WIDTH + 100, columns) == 0;
        }
        check(same_picture, "the picture that was read for the livery is the one that was drawn");
        count = livery_shown(3, 0, mask, columns, 100, 0, columns, 200, &changed, &wrong);
        check(mask != NULL && count > 0 && changed > 0 && wrong == 0, "and shown in the colours of its livery");
    }

    /* A scene: a car in front of other things. */
    livery_blank();
    memset(other, 0, PAINT_WIDTH * PAINT_HEIGHT);
    free(data);
    sprintf(path, "%s\\tvs\\pitsA.pcx", folder);
    data = livery_file("tvs\\pitsA.pcx", &size);
    livery_set_colour(0, 0, target[0], target[1], target[2]);
    same(load_page_picture(path, 0, 0, 0, 200, 0x34), 1, "a picture of a car in a scene is loaded");
    check(data != NULL && other != NULL, "and its file is read");
    if (data != NULL && other != NULL) {
        int columns = data[0x42] | (data[0x43] << 8), rows = data[10] | (data[11] << 8), row, same_picture;
        unsigned char *scene;

        unpack_pcx((char *)other, (char *)data + 128, 0, columns, rows, 0x34);
        check(memcmp(bits, other, PAINT_WIDTH * PAINT_HEIGHT) == 0, "as the game's own reader draws it");
        scene = livery_scene_picture(LIVERY_FAMILY_PITS, 0, &width, &height);
        same_picture = scene != NULL && width == columns && height == rows + 1;
        for (row = 0; same_picture && row < rows; row++) {
            same_picture = memcmp(scene + row * columns, other + row * PAINT_WIDTH, columns) == 0;
        }
        free(scene);
        check(same_picture, "the picture that was read for the livery is the one that was drawn");
        mask = livery_scene_mask(LIVERY_FAMILY_PITS, &width, &height);
        check(mask != NULL && width == columns && height == rows + 1, "the paint of the scene is found");
        count = mask != NULL ? livery_shown(0, 1, mask, columns, 0, 0, columns, rows, &changed, &wrong) : 0;
        check(count > 0 && changed > 0 && wrong == 0, "and shown in the colours of its livery");

        /* Of the picture only what lies in the picture area is drawn. */
        livery_blank();
        memset(other, 0, PAINT_WIDTH * PAINT_HEIGHT);
        picture_area[0] = 100;
        picture_area[1] = 65;
        picture_area[2] = 110;
        picture_area[3] = 55;
        same(load_page_picture(path, 0, 0, 0, 200, 0x214), 1, "a part of it is loaded");
        unpack_pcx((char *)other, (char *)data + 128, 0, columns, rows, 0x214);
        check(memcmp(bits, other, PAINT_WIDTH * PAINT_HEIGHT) == 0, "as the game's own reader draws it");
        count = mask != NULL ? livery_shown(0, 1, mask + 65 * columns + 100, columns, 100, 65, 111, 56, &changed, &wrong) : 0;
        check(count > 0 && changed > 0 && wrong == 0, "and shown in the colours of its livery");
    }

    /* Every scene of the game: the nine pictures of a race message and the three of the news, each livery in each. */
    {
        static const struct {
            enum livery_family family;
            const char *name;
            int letters;
        } every[] = {
            { LIVERY_FAMILY_TYRE, "tvs\\tyre", 1 },
            { LIVERY_FAMILY_END, "tvs\\end", 1 },
            { LIVERY_FAMILY_OVER, "tvs\\over", 1 },
            { LIVERY_FAMILY_PITS, "tvs\\pits", 1 },
            { LIVERY_FAMILY_SPIN, "tvs\\spin", 1 },
            { LIVERY_FAMILY_ENGB, "tvs\\engb", 1 },
            { LIVERY_FAMILY_RECORD, "tvs\\record_", 1 },
            { LIVERY_FAMILY_TENS, "tvs\\tens", 1 },
            { LIVERY_FAMILY_STALL, "tvs\\stall", 1 },
            { LIVERY_FAMILY_NEWS, "news\\13", 1 },
            { LIVERY_FAMILY_NEWS_WIDE, "news\\13", 2 },
            { LIVERY_FAMILY_LEAVES, "news\\leaves", 1 }
        };
        int k, scenes = (int)(sizeof(every) / sizeof(every[0])), missing = 0, bare = 0, spoiled = 0;

        livery_close(); /* the scenes are found again, and none of them is kept for what follows */
        livery_open();
        for (k = 0; k < scenes; k++) {
            mask = livery_scene_mask(every[k].family, &width, &height);
            if (mask == NULL) {
                missing++;
                continue;
            }
            for (livery = 0; livery < LIVERY_COUNT; livery++) {
                int rows = height - 1, loaded;

                livery_reset_all();
                livery_paint(livery, target);
                if (every[k].letters == 2) {
                    sprintf(path, "%s\\%s%c%c.pcx", folder, every[k].name, 'A' + livery, 'A' + livery);
                }
                else {
                    sprintf(path, "%s\\%s%c.pcx", folder, every[k].name, 'A' + livery);
                }
                livery_blank();
                loaded = load_page_picture(path, 0, 0, 0, 200, 0x34);
                count = loaded ? livery_shown(livery, 1, mask, width, 0, 0, width, rows, &changed, &wrong) : 0;
                if (!loaded || wrong != 0) {
                    if (spoiled++ == 0) {
                        printf("  the scene %s with livery %d: loaded %d, %d of %d pixels not as they should be\n",
                               every[k].name, livery, loaded, wrong, width * rows);
                    }
                }
                else if (count == 0 || changed == 0) {
                    bare++;
                }
            }
        }
        livery_reset_all();
        same(missing, 0, "the paint of each of the 12 scenes of the game is found");
        same(bare, 0, "every livery has paint in every scene");
        same(spoiled, 0, "and is shown in every scene in the colours it was given");

        /* Where the game puts them: a picture of a race message in the television, and one of the news. */
        mask = livery_scene_mask(LIVERY_FAMILY_END, &width, &height);
        sprintf(path, "%s\\tvs\\endB.pcx", folder);
        livery_blank();
        livery_paint(1, target);
        same(load_page_picture(path, 0x115, 0x25, 0x140, 0xc8, 0x14), 1, "a picture of a race message is loaded as the game loads it");
        count = mask != NULL ? livery_shown(1, 1, mask, width, 0x115, 0x25, width, height - 1, &changed, &wrong) : 0;
        check(count > 0 && changed > 0 && wrong == 0, "and shown in the colours of its livery");
        mask = livery_scene_mask(LIVERY_FAMILY_NEWS_WIDE, &width, &height);
        sprintf(path, "%s\\news\\13CC.pcx", folder);
        livery_blank();
        livery_paint(2, target);
        same(load_page_picture(path, 0x1a, 0x40, 0x24e, 0xc8, 0x27), 1, "a picture of the news is loaded as the game loads it");
        count = mask != NULL ? livery_shown(2, 1, mask, width, 0x1a, 0x40 + (0xc8 - height) / 2, width, height - 1, &changed, &wrong) : 0;
        check(count > 0 && changed > 0 && wrong == 0, "and shown in the colours of its livery");
        livery_reset_all();
        livery_close();
        livery_open();
    }

    /* The movies of the race messages: flis\pitsApal.fli for one car, flis\abpal.fli for two. The game draws every
     * frame; the test draws the same frames with the game's own decoder, beside the movies that show another livery,
     * and tells what the window is to show of them. */
    {
        static const struct movie_test_case cases[] = {
            { "tyre", { 0, 0 }, { 1, 0 }, 1 }, { "spin", { 0, 0 }, { 1, 0 }, 1 }, { "engb", { 0, 0 }, { 1, 0 }, 1 },
            { "crsh", { 0, 0 }, { 1, 0 }, 1 }, { "pits", { 0, 0 }, { 1, 0 }, 1 }, { "tens", { 0, 0 }, { 1, 0 }, 1 },
            { "cheq", { 0, 0 }, { 1, 0 }, 1 },
            { "", { 0, 1 }, { 1, 1 }, 1 }, /* two liveries of the player */
            { "", { 0, 0 }, { 1, 0 }, 1 }, /* one livery on both cars */
            { "", { 2, 0 }, { 0, 1 }, 1 }, /* only the second car */
            { "", { 4, 5 }, { 0, 0 }, 1 }  /* none */
        };
        static const int second_target[3] = { 30, 200, 40 };
        struct movie_test film;
        int surfaces = paint_any(), k, missing = 0, bare = 0, looked = 0, blank = 0, slow = 0, spoiled = 0, leaked = 0,
            played = 0;

        film.shown = malloc(MOVIE_TEST_PIXELS * sizeof(*film.shown));
        film.queue = malloc(MOVIE_TEST_PIXELS * sizeof(*film.queue));
        film.owners = malloc(MOVIE_TEST_PIXELS);
        film.mask[0] = malloc(MOVIE_TEST_PIXELS);
        film.mask[1] = malloc(MOVIE_TEST_PIXELS);
        check(film.shown != NULL && film.queue != NULL && film.owners != NULL && film.mask[0] != NULL
                  && film.mask[1] != NULL,
              "the test of the movies has memory");
        if (film.shown != NULL && film.queue != NULL && film.owners != NULL && film.mask[0] != NULL
            && film.mask[1] != NULL) {
            movie_width = MOVIE_TEST_WIDTH;
            movie_height = MOVIE_TEST_HEIGHT;
            movie_x = 0;
            movie_y = 0;
            for (k = 0; k < LENGTH(cases); k++) {
                int case_frames = 0, case_looked = 0, case_bare = 0, case_missing = 0, wrong;

                livery_reset_all();
                if (cases[k].custom[0]) {
                    livery_paint(cases[k].livery[0], target);
                }
                if (cases[k].custom[1]) {
                    livery_paint(cases[k].livery[1], second_target);
                }
                wrong = movie_test_play(&film, &cases[k], &case_frames, &case_looked, &case_bare, &case_missing);
                /* The game shows a frame of a movie for 100 ms, and recolouring one takes 4 to 14 ms. A part of
                 * paint that was kept used to be looked at again from each of its pixels, which made the crash
                 * movie, whose car is large, take a quarter of a second a frame. */
                if (movie_test_ticks > (LONGLONG)case_frames * movie_test_ticks_a_ms * 50) {
                    slow++;
                }

                if (case_missing) {
                    missing++;
                    continue;
                }
                played++;
                if (cases[k].custom[0] || cases[k].custom[1]) {
                    looked += case_looked;
                    bare += case_bare;
                }
                else if (case_looked > 0 && case_bare == case_looked) {
                    blank++;
                }
                if (wrong != 0 && spoiled++ == 0) {
                    printf("  the movie %s%c%c: %d pixels of %d frames are not shown as they should be\n", cases[k].kind,
                           'A' + cases[k].livery[0], 'A' + cases[k].livery[1], wrong, case_frames);
                }
                if (paint_any() != surfaces) {
                    leaked++;
                }
            }
            same(missing, 0, "the movies of the race messages are there");
            same(played, LENGTH(cases), "and every one of them was played");
            same(leaked, 0, "each leaves no surface of the paint layer behind when it stops");
            same(spoiled, 0, "every movie is shown in the colours its liveries were given, and only where they are told apart");
            check(looked > 0 && bare * 2 < looked,
                  "and every movie of a livery of the player has paint in most of the frames that were looked at");
            same(blank, 1, "while the movie that shows no livery of the player has none");
            same(slow, 0, "and no movie takes half of the time that the game shows it in");

            /* What shows no livery of the player, or is not a movie of a race message, is not opened at all. */
            livery_reset_all();
            livery_movie_start("flis\\pitsApal.fli");
            livery_movie_frame(1, film.owners, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
            livery_movie_repaint(film.owners, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
            check(paint_any() == surfaces, "a movie that shows no livery of the player is not opened");
            livery_paint(0, target);
            livery_movie_start("flis\\6b.fli");
            livery_movie_frame(1, film.owners, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
            livery_movie_start("flis\\pitsZpal.fli");
            livery_movie_frame(1, film.owners, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
            livery_movie_start("flis\\pitspal.fli");
            livery_movie_frame(1, film.owners, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
            livery_movie_start("flis\\pitsApal.flc");
            livery_movie_frame(1, film.owners, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
            livery_movie_start(NULL);
            livery_movie_frame(1, film.owners, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
            check(paint_any() == surfaces, "and neither is a movie that is not one of a race message");

            /* With the option off a movie is left as the game drew it. */
            set_option(OPTION_LIVERY_EDITOR, 0);
            livery_close();
            livery_movie_start("flis\\pitsApal.fli");
            livery_movie_frame(1, film.owners, MOVIE_TEST_WIDTH, MOVIE_TEST_HEIGHT);
            check(paint_any() == surfaces, "with the option off no movie is opened");
            set_option(OPTION_LIVERY_EDITOR, 1);
            livery_open();
        }
        free(film.shown);
        free(film.queue);
        free(film.owners);
        free(film.mask[0]);
        free(film.mask[1]);
        DeleteObject((HGDIOBJ)palette);
        palette = 0;
        livery_reset_all();
    }

    /* A picture whose runs pass the end of a row, as the picture of a pit lane does in the game: the paint is found
     * where the game draws it, which is not where the data of the file lies. */
    {
        static const int colours[LIVERY_COUNT] = {11, 224, 222, 10, 29, 220, 25, 233, 221, 26, 27, 30, 69};
        char made[] = "livery_test_game", made_tvs[] = "livery_test_game\\tvs";

        CreateDirectoryA(made, NULL);
        CreateDirectoryA(made_tvs, NULL);
        for (index = 0; index < LIVERY_COUNT; index++) {
            sprintf(path, "%s\\tyre%c.pcx", made_tvs, 'A' + index);
            livery_make_pcx(path, colours[index]);
        }
        strcpy(game_folder, made);
        livery_blank();
        livery_set_colour(0, 1, target[0], target[1], target[2]);
        mask = livery_scene_mask(LIVERY_FAMILY_TYRE, &width, &height);
        sprintf(path, "%s\\tvs\\tyreA.pcx", made);
        same(load_page_picture(path, 0, 0, 0, 12, 0x34), 1, "a picture whose runs pass the end of a row is loaded");
        count = mask != NULL ? livery_shown(0, 1, mask, 40, 0, 0, 40, 11, &changed, &wrong) : 0;
        for (at = 0, index = 0; mask != NULL && at < 40 * 11; at++) {
            index += (bits[(at / 40) * PAINT_WIDTH + at % 40] == colours[0]) != (mask[at] != 0);
        }
        check(mask != NULL && width == 40 && height == 12 && count > 0 && changed == count && wrong == 0 && index == 0,
              "and its paint is where the game drew it");
        strcpy(game_folder, folder);
        livery_close(); /* the scene of the folder that was made is not kept */
        livery_open();
        for (index = 0; index < LIVERY_COUNT; index++) {
            sprintf(path, "%s\\tyre%c.pcx", made_tvs, 'A' + index);
            DeleteFileA(path);
        }
        RemoveDirectoryA(made_tvs);
        RemoveDirectoryA(made);
    }

    /* The race: the picture that stands for every team but the one that is followed. */
    new_game(1);
    network.mode = 0;
    race_flags = 0x10;
    race_team = 0;
    cars[0].state = CAR_RUNNING;
    cars[0].hidden = 0;
    cars[0].x = 100;
    cars[0].y = 50;
    cars[0].heading = 5;
    cars[0].seat = 0;
    cars[0].track_position = 0;
    cars[0].team = 2;
    livery_blank();
    livery_set_colour(5, 0, target[0], target[1], target[2]); /* the pictures that stand for every team but one */
    livery_set_colour(0, 0, target[0], target[1], target[2]); /* and the livery of the team that is followed */
    draw_picture(5 + 0x50, 100, 50, 8, 8, car_pictures);
    check(paint_present(bits, shown, PAINT_WIDTH, PAINT_HEIGHT, 100, 50, 8, 8, 100, 50, 8, 8) > 0,
          "the picture that stands for every team but one is the picture of a livery");
    livery_blank();
    same(draw_car_on_track(0), 1, "a car is drawn on the track");
    same(paint_present(bits, shown, PAINT_WIDTH, PAINT_HEIGHT, 100, 50, 8, 8, 100, 50, 8, 8), 0,
         "and keeps the colours of the game");
    cars[0].team = race_team;
    draw_car_on_track(0);
    check(paint_present(bits, shown, PAINT_WIDTH, PAINT_HEIGHT, 100, 50, 8, 8, 100, 50, 8, 8) > 0,
          "while the car of the team that is followed is drawn in the colours of its livery");
    cars[0].track_position = 1;
    livery_blank();
    draw_car_on_track(0);
    check(paint_present(bits, shown, PAINT_WIDTH, PAINT_HEIGHT, 100, 50, 8, 8, 100, 50, 8, 8) > 0,
          "with either set of sprites");

    /* What shows through the see-through parts of the picture that stands for every team keeps its own livery, and a
     * car that is not on the screen takes none away. */
    {
        unsigned char under[64];
        int painted = 0, through = 0;

        second = livery_view(LIVERY_VIEW_SPRITE_B, 5, 5, &width, &height, &second_mask); /* the picture of the other car */
        livery_blank();
        cars[0].team = 2; /* a car of another team, which stands for every team but the one that is followed */
        cars[0].track_position = 0;
        draw_picture(0, 100, 50, 8, 8, car_pictures); /* a car of another heading, in the colours of its livery */
        for (at = 0; at < 64; at++) {
            int x = 100 + at % 8, y = 50 + at / 8;

            under[at] = (unsigned char)paint_present(bits, shown, PAINT_WIDTH, PAINT_HEIGHT, x, y, 1, 1, x, y, 1, 1);
            painted += under[at];
            through += under[at] && second != NULL && second[at] == 0;
        }
        same(draw_car_on_track(0), 1, "another car is drawn over it");
        for (at = 0, wrong = 0; at < 64; at++) {
            int x = 100 + at % 8, y = 50 + at / 8;

            wrong += (paint_present(bits, shown, PAINT_WIDTH, PAINT_HEIGHT, x, y, 1, 1, x, y, 1, 1) != 0)
                != (under[at] != 0 && second != NULL && second[at] == 0);
        }
        check(painted > 0 && through > 0 && wrong == 0,
              "which keeps the livery of what shows through its see-through parts, and has none of its own");
        livery_blank();
        draw_picture(0, 0, 50, 8, 8, car_pictures);
        cars[0].x = -3;
        same(draw_car_on_track(0), 1, "a car that stands half outside the screen is a car on the track");
        same(paint_present(bits, shown, PAINT_WIDTH, PAINT_HEIGHT, 0, 50, 8, 8, 0, 50, 8, 8), painted,
             "and takes no livery away from what is drawn there");
        cars[0].x = 100;
    }

    /* A page of the desk, while there is something to draw on. */
    memset(teams[player_team].sponsor, 0xFF, sizeof(teams[player_team].sponsor));
    memset(teams[player_team].goods_state, 0xFF, sizeof(teams[player_team].goods_state));
    draw_sponsorship_revenue_panel(); /* divided by the highest income */
    check(1, "the sponsors' reports open for a team without any income to come");

    livery_close();
    paint_close(bits);
    free(bits);
    free(other);
    free(data);
    free(shown);
    free((void *)saved_screen);
    DeleteFileA(text);
    DeleteFileA(sidecar);
    DeleteFileA(ini);
}

int main(int count, char **arguments)
{
    static const struct { const char *name; void (*run)(void); } parts[] = {
        {"functions", check_functions}, {"save", check_save}, {"race", check_race}, {"career", check_career},
        {"modern", check_modern}, {"livery", check_livery},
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
    printf("usage: game_test functions|save|race|career|modern|livery\n");
    return 2;
}
