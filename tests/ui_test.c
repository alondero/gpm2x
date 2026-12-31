/* The modern interface without a window: its parts, and every screen in several sizes with a new game behind it.
 *
 * It works without the player's files. Texts and pictures that come from them are then empty; tools/ui_tour.py shows the
 * screens with them.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/ui/game.h"
#include "../src/ui/stage.h"
#include "../src/ui/screens/settings_screen.h"
#include "../src/platform/options.h"
#include "../src/platform/paint.h"
#include "../src/port/livery.h"
#include "../src/port/livery_editor.h"
#include "../src/port/talk.h"

#define KEY_TAB 9
#define KEY_ENTER 13
#define MOST_PIXELS (3840 * 2160)

extern char game_settings[], game_settings_end[], game_settings_at_start[];
extern char currency_choice[], currency_choice_end[], currency_choice_at_start[];
extern int page_draw, panel_draw, page_handler, panel_handler;
extern int letter_y;
extern unsigned int framebuffer;
extern int saved_screen;
extern unsigned int page_button_pictures;
extern char game_folder[];
extern char short_team_names[][10];
void draw_driver_letter(int letter_number, unsigned int amount, unsigned int races);
void draw_staff_letter(int letter_number, unsigned int amount, unsigned int races);
void allocate_race(void);
void keep_original_names(void);
void name_suppliers(void);
void set_part_scores(void);
void reset_game_data(void);

static const struct screen *const lists[] = {start_screens, home_screens, people_screens, driver_screens, talk_screens,
                                             money_screens, car_screens, factory_screens, testing_screens, race_screens, result_screens,
                                             history_screens, weekend_screens, office_screens, sponsor_screens, supplier_screens, mail_screens,
                                             livery_screens};
static unsigned int *pixels;
static int failures;

static void check(int passed, const char *what)
{
    printf("%s: %s\n", passed ? "ok" : "FAILED", what);
    failures += !passed;
}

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

/* Parts ------------------------------------------------------------------------------------------------------------- */

static int pressed, dimmed_pressed, changed, held, set;
static float level = 0.25f, scrolled_to, wanted, set_to;
static char typed[12];

static void some_parts(void)
{
    struct area list;

    pressed += ui_button(area_of(10, 10, 100, 40), BUTTON_MAIN, ICON_CHECK, "One");
    dimmed_pressed += ui_button_if(0, area_of(10, 60, 100, 40), BUTTON_PLAIN, ICON_NONE, "Two");
    changed += ui_text_field(area_of(10, 110, 200, 30), typed, sizeof(typed));
    held += ui_slider(area_of(10, 160, 200, 30), &level);
    wanted = 0.1f;
    if (ui_set_slider(area_of(10, 210, 200, 30), &wanted)) {
        set++;
        set_to = wanted;
    }
    list = ui_scroll(area_of(300, 10, 200, 100), 1000);
    scrolled_to = 10 - list.y;
    ui_scroll_end();
}

static void click(float x, float y)
{
    ui_mouse_move((int)x, (int)y, some_parts);
    ui_mouse_down(some_parts);
    ui_mouse_up(some_parts);
}

/* What no page does today: lists in lists, clips in clips, and a list lower than the handle of its bar. */
static float low_offset;
static int after_lists;

static void odd_parts(void)
{
    struct area list = ui_scroll(area_of(300, 300, 200, 24), 100);
    int i;

    low_offset = 300 - list.y;
    ui_scroll_end();
    for (i = 0; i < 7; i++) {
        ui_scroll(area_of(300, 10, 200, 100), 50);
    }
    for (i = 0; i < 7; i++) {
        ui_scroll_end();
    }
    after_lists += ui_button(area_of(10, 10, 100, 40), BUTTON_MAIN, ICON_NONE, "After");
    for (i = 0; i < 40; i++) {
        clip_push(area_of(600, 300, 50, 50));
    }
    fill(area_of(600, 300, 100, 100), 0xFF00FF00);
    for (i = 0; i < 40; i++) {
        clip_pop();
    }
    fill(area_of(700, 300, 20, 20), 0xFF0000FF);
}

static void check_odd_parts(void)
{
    ui_forget();
    ui_resize(1360, 765, 100);
    ui_draw(pixels, 1360, 765, odd_parts);
    check((pixels[320 * 1360 + 620] & 0xFFFFFF) == 0x00FF00 && (pixels[320 * 1360 + 680] & 0xFFFFFF) != 0x00FF00,
          "more clips than there is room for keep the last one");
    check((pixels[310 * 1360 + 710] & 0xFFFFFF) == 0x0000FF, "and leave none behind");
    ui_mouse_move(50, 30, odd_parts);
    ui_mouse_down(odd_parts);
    ui_mouse_up(odd_parts);
    check(after_lists == 1, "a button works after more lists in each other than there is room for");
    ui_mouse_move(496, 322, odd_parts);
    ui_mouse_down(odd_parts);
    ui_mouse_up(odd_parts);
    ui_draw(pixels, 1360, 765, odd_parts);
    check(low_offset > 60 && low_offset <= 76, "the bar of a very low list goes to its end");
    check(strcmp(money(-1234567), "-$1,234,567") == 0 && strcmp(money(1000), "$1,000") == 0, "money has its sign in front");
    check(strcmp(money(-2147483647 - 1), "-$2,147,483,648") == 0, "and so has the lowest number");
}

static void check_parts(void)
{
    ui_resize(1360, 765, 100);
    ui_draw(pixels, 1360, 765, some_parts);
    click(50, 30);
    check(pressed == 1, "a click presses a button once");
    click(50, 80);
    check(dimmed_pressed == 0, "a dimmed button does nothing");
    ui_mouse_move(50, 30, some_parts);
    ui_mouse_down(some_parts);
    ui_mouse_move(500, 500, some_parts);
    ui_mouse_up(some_parts);
    check(pressed == 1, "a button that the mouse leaves before it goes up is not pressed");
    click(100, 125);
    ui_letter('G', some_parts);
    ui_letter('P', some_parts);
    check(strcmp(typed, "GP") == 0 && changed == 2, "a text field takes letters");
    ui_key_down(8, 0, some_parts);
    check(strcmp(typed, "G") == 0, "and the backspace key");
    while (strlen(typed) < sizeof(typed) - 1) {
        ui_letter('x', some_parts);
    }
    ui_letter('y', some_parts);
    check(strlen(typed) == sizeof(typed) - 1, "but no more than fit");
    ui_mouse_move(110, 175, some_parts);
    ui_mouse_down(some_parts);
    ui_mouse_up(some_parts);
    check(held > 0 && level > 0.45f && level < 0.55f, "a slider goes where it is clicked");
    ui_mouse_move(110, 225, some_parts);
    ui_mouse_down(some_parts);
    ui_mouse_move(160, 300, some_parts);
    check(set == 0 && wanted > 0.7f, "a slider that is set at the end shows where it is");
    ui_mouse_up(some_parts);
    ui_mouse_move(170, 225, some_parts);
    check(set == 1 && set_to > 0.7f && set_to < 0.8f, "and is set once, when it is let go");
    ui_mouse_move(400, 50, some_parts);
    ui_mouse_wheel(-1, some_parts);
    ui_draw(pixels, 1360, 765, some_parts);
    check(scrolled_to > 0, "the wheel scrolls the list under the mouse");
    ui_scroll_top(area_of(300, 10, 200, 100));
    ui_draw(pixels, 1360, 765, some_parts);
    check(scrolled_to == 0, "and the list can be put back at its top");
    ui_forget();
    pressed = 0;
    ui_key_down(KEY_TAB, 0, some_parts);
    ui_key_down(KEY_ENTER, 0, some_parts);
    check(pressed == 1, "Tab goes to the first button and Enter presses it");
}

/* Screens ----------------------------------------------------------------------------------------------------------- */

static const struct screen *shown;

static void one_screen(void)
{
    shown->draw(area_of(236, 76, ui.width - 260, ui.height - 96)); /* the room beside the navigation */
}

static void whole_screen(void)
{
    shown->draw(area_of(0, 0, ui.width, ui.height));
}

static unsigned int digest(const void *start, int size, unsigned int value)
{
    const unsigned char *bytes = start;

    while (size-- > 0) {
        value = (value ^ *bytes++) * 16777619u;
    }
    return value;
}

static unsigned int whole_game(void)
{
    unsigned int value = 2166136261u;

    value = digest(teams, sizeof(teams[0]) * PLAYED_TEAMS, value);
    value = digest(drivers, sizeof(drivers[0]) * 78, value);
    value = digest(designers, sizeof(designers), value);
    value = digest(commercial_managers, sizeof(commercial_managers), value);
    value = digest(&rules, sizeof(rules), value);
    return digest(team_names, 13 * 20, value);
}

static void check_screens(const char *with)
{
    static const struct { int width, height, percent; } sizes[] = {
        {1280, 720, 100}, {1024, 768, 100}, {1920, 1080, 100}, {2560, 1080, 100}, {3840, 2160, 100}, {1280, 720, 115}};
    char name[200];
    int list, i, size, count = 0, cut = 0, expected;
    unsigned int before;

    srand(77);
    expected = rand();
    srand(77);
    before = whole_game();
    for (list = 0; list < (int)(sizeof(lists) / sizeof(lists[0])); list++) {
        for (shown = lists[list]; shown->game_page != NULL; shown++) {
            ui_screen *draw = shown->kind == SCREEN_WHOLE || shown->kind == SCREEN_PANEL ? whole_screen : one_screen;

            page_draw = shown->kind == SCREEN_PANEL ? 0 : (int)shown->game_page;
            panel_draw = shown->kind == SCREEN_PANEL ? (int)shown->game_page : 0;
            printf("%s\n", shown->title != NULL ? shown->title : "without a title"); /* the last line before a crash */
            for (size = 0; size < (int)(sizeof(sizes) / sizeof(sizes[0])); size++) {
                ui_forget();
                ui_resize(sizes[size].width, sizes[size].height, (float)sizes[size].percent);
                ui_mouse_move(sizes[size].width / 2, sizes[size].height / 2, draw);
                ui_draw(pixels, sizes[size].width, sizes[size].height, draw);
                for (i = 0; i < canvas_cut_texts(); i++) {
                    if (canvas_cut_text(i)[0] == 0 || strncmp(canvas_cut_text(i), "Www", 3) == 0) {
                        continue; /* a text of the player's files, or a name that may end in dots */
                    }
                    cut++;
                    printf("  %dx%d at %d%%: \"%s\" does not fit\n", sizes[size].width, sizes[size].height,
                           sizes[size].percent, canvas_cut_text(i));
                }
            }
            count++;
        }
    }
    snprintf(name, sizeof(name), "%d screens, %s: all texts fit", count, with);
    check(cut == 0, name);
    snprintf(name, sizeof(name), "%d screens, %s: looking at them changes nothing of the game", count, with);
    check(whole_game() == before, name);
    snprintf(name, sizeof(name), "%d screens, %s: nor its next random number", count, with);
    check(rand() == expected, name);
}

/* The window of the options, which is no page of the game. */
static int tab;

static void one_tab(void)
{
    settings_draw_for_test(tab);
}

static void check_settings(void)
{
    static const int sizes[][3] = {{1280, 720, 100}, {1024, 768, 100}, {1920, 1080, 100}, {3840, 2160, 100}, {1280, 720, 115}};
    int size, i, cut = 0;

    for (tab = 0; tab < 5; tab++) {
        for (size = 0; size < (int)(sizeof(sizes) / sizeof(sizes[0])); size++) {
            ui_forget();
            ui_resize(sizes[size][0], sizes[size][1], (float)sizes[size][2]);
            ui_draw(pixels, sizes[size][0], sizes[size][1], one_tab);
            for (i = 0; i < canvas_cut_texts(); i++) {
                cut++;
                printf("  tab %d, %dx%d at %d%%: \"%s\" does not fit\n", tab, sizes[size][0], sizes[size][1], sizes[size][2],
                       canvas_cut_text(i));
            }
        }
    }
    check(cut == 0, "the options fit into every window");
}

/* The offers and answers of a negotiation, which the game only draws. */
static void check_talks(void)
{
    const struct talk_line *lines;
    int first, expected;

    letter_y = 0xf4; /* as show_driver_offer_page */
    check(talk_lines(&lines) == 0, "talks begin without a word");
    draw_driver_letter(1, 50000, 3);
    first = talk_lines(&lines);
    check(first >= 2 && !lines[0].is_answer && lines[first - 1].is_answer, "the offer to a driver and the answer are kept");
    draw_driver_letter(1, 60000, 3);
    check(talk_lines(&lines) == 2 * first, "the next offer comes below");
    letter_y = 0xf4;
    srand(5);
    rand();
    expected = rand();
    srand(5);
    draw_staff_letter(1, 50000, 1);
    check(rand() == expected, "an answer of staff takes one random number, as in 1996");
    first = talk_lines(&lines);
    check(first >= 2 && !lines[0].is_answer && lines[first - 1].is_answer, "talks with somebody else begin anew");
}

/* The livery editor ------------------------------------------------------------------------------------------------ */

/* With the pictures of the player's game and without a window: the screen of the modern interface presses the panel's
 * own controls, and the panel does what it always did. The places are those of a window of 1360 by 765. */
static void livery_screen(void)
{
    livery_screens[0].draw(area_of(0, 0, ui.width, ui.height));
}

static void livery_click(float x, float y)
{
    ui_mouse_move((int)x, (int)y, livery_screen);
    ui_mouse_down(livery_screen);
    ui_mouse_up(livery_screen);
    stage_do_wishes();
}

/* What the panel makes of a place in its square: dx and dy are pixels from the upper left corner of the square of
 * 1996, which is 64 by 64. */
static void square_colour(int hue, int dx, int dy, int *rgb)
{
    double sector = hue / 60.0, part = sector - (int)sector;
    double saturation = (dx + 0.5) / 64, value = 1 - (dy + 0.5) / 64;
    double low = value * (1 - saturation), middle = value * (1 - saturation * part);
    double high = value * (1 - saturation * (1 - part)), red, green, blue;

    switch ((int)sector % 6) {
    case 0:
        red = value; green = high; blue = low;
        break;
    case 1:
        red = middle; green = value; blue = low;
        break;
    case 2:
        red = low; green = value; blue = high;
        break;
    case 3:
        red = low; green = middle; blue = value;
        break;
    case 4:
        red = high; green = low; blue = value;
        break;
    default:
        red = value; green = low; blue = middle;
        break;
    }
    rgb[0] = (int)(red * 255 + 0.5);
    rgb[1] = (int)(green * 255 + 0.5);
    rgb[2] = (int)(blue * 255 + 0.5);
}

/* Has every group of a livery the colour it comes with? */
static int is_as_it_comes(int livery)
{
    int group, red, green, blue, was_red, was_green, was_blue;

    for (group = 0; group < livery_group_count(livery); group++) {
        if (!livery_group_colour(livery, group, &red, &green, &blue)
            || !livery_group_original(livery, group, &was_red, &was_green, &was_blue) || red != was_red || green != was_green
            || blue != was_blue) {
            return 0;
        }
    }
    return 1;
}

static unsigned int *kept;

static int differences(struct area region)
{
    int x, y, count = 0;

    for (y = (int)region.y; y < (int)(region.y + region.h); y++) {
        for (x = (int)region.x; x < (int)(region.x + region.w); x++) {
            count += pixels[y * 1360 + x] != kept[y * 1360 + x];
        }
    }
    return count;
}

static void check_livery(void)
{
    static const char ini[] = ".\\ui_test_livery.ini";
    static const int sizes[][3] = {{1280, 720, 100}, {1024, 768, 100}, {1920, 1080, 100},
                                   {2560, 1080, 100}, {3840, 2160, 100}, {1280, 720, 115}};
    const char *folder = getenv("GPM2_FOLDER");
    struct area car = area_of(756, 136, 224, 513); /* where the car from above is drawn */
    char environment[300];
    unsigned char *bits;
    unsigned int before;
    int rgb[3], red, green, blue, i, size, cut = 0;

    if (folder == NULL || folder[0] == 0 || strlen(folder) >= 260) {
        printf("skipped: GPM2_FOLDER must name the folder of the game, whose pictures the liveries are made from\n");
        return;
    }
    snprintf(environment, sizeof(environment), "GPM2X_INI=%s", ini);
    _putenv(environment);
    load_options();
    strcpy(game_folder, folder);
    bits = calloc(PAINT_HEIGHT, PAINT_WIDTH);
    framebuffer = (int)bits;
    saved_screen = (int)calloc(PAINT_HEIGHT, PAINT_WIDTH);
    kept = malloc(1360 * 765 * sizeof(*kept));
    page_button_pictures = (unsigned int)calloc(0x20000, 1); /* what lock_buffers gives the game */
    if (bits == NULL || saved_screen == 0 || kept == NULL || page_button_pictures == 0) {
        check(0, "the livery test has memory");
        return;
    }
    paint_open(bits);
    set_option(OPTION_LIVERY_EDITOR, 1);
    page_context = 0; /* nothing goes back to a page of teams when the editor closes */
    for (i = 0; i < PLAYED_TEAMS; i++) { /* the names of the teams, which the test has not loaded */
        memset(team_names + i * 20, 0, 20); /* as the game keeps them: a name and an end */
        memcpy(team_names + i * 20, short_team_names[i], strlen(short_team_names[i]));
    }
    ui_forget();
    ui_resize(1360, 765, 100);
    check(livery_editor_open() == 1 && ui_mode == 10, "the livery editor opens on its panel");

    before = whole_game();
    ui_draw(pixels, 1360, 765, livery_screen);
    check(whole_game() == before, "looking at it changes nothing of the game");
    memcpy(kept, pixels, 1360 * 765 * sizeof(*kept));
    livery_click(150, 180); /* the second team */
    livery_click(400, 150); /* the second group of its paint */
    livery_click(592, 345); /* the middle of the square */
    square_colour(livery_editor_hue(), 32, 32, rgb);
    if (livery_editor_team() != 1 || livery_editor_group() != 1
        || !livery_group_colour(teams[1].livery, 1, &red, &green, &blue) || red != rgb[0] || green != rgb[1]
        || blue != rgb[2]) {
        printf("  team %d, group %d, colour %d,%d,%d instead of %d,%d,%d\n", livery_editor_team(), livery_editor_group(),
               red, green, blue, rgb[0], rgb[1], rgb[2]);
    }
    check(livery_editor_team() == 1 && livery_editor_group() == 1
              && livery_group_colour(teams[1].livery, 1, &red, &green, &blue) && red == rgb[0] && green == rgb[1]
              && blue == rgb[2],
          "a click on a team, on a group of paint and in the square paints what the panel says");
    ui_draw(pixels, 1360, 765, livery_screen);
    check(differences(car) > 500, "and the car is drawn in the new colour");
    livery_click(690, 345); /* the middle of the hues */
    check(livery_editor_hue() == 182, "a click on the hues turns them");
    livery_click(1100, 511); /* the third livery of the list */
    check(livery_layout(teams[1].livery) == livery_preset_layout(2), "a click on a livery of a season gives the team its layout");

    ui_mouse_move(1100, 500, livery_screen);
    ui_mouse_wheel(-3, livery_screen);
    livery_click(1077, 408); /* the tab Layouts, whose list begins at its top */
    ui_mouse_move(1100, 500, livery_screen);
    ui_mouse_wheel(-5, livery_screen);
    livery_click(1100, 563); /* the first layout that is not of 1996 */
    check(livery_layout(teams[1].livery) == LIVERY_COUNT, "a click on a layout far down the list gives the team that layout");
    livery_click(360, 150); /* the first group of its paint */
    livery_click(560, 312);
    check(livery_editor_group() == 0 && !is_as_it_comes(teams[1].livery), "which takes a colour of its own");
    livery_click(396, 573); /* Reset */
    check(is_as_it_comes(teams[1].livery), "Reset puts the colours of the layout back");

    for (i = 0; i < 2; i++) {
        for (size = 0; size < (int)(sizeof(sizes) / sizeof(sizes[0])); size++) {
            ui_forget();
            ui_resize(sizes[size][0], sizes[size][1], (float)sizes[size][2]);
            ui_draw(pixels, sizes[size][0], sizes[size][1], livery_screen);
            for (red = 0; red < canvas_cut_texts(); red++) {
                if (canvas_cut_text(red)[0] == 0) {
                    continue; /* a text of the player's files */
                }
                cut++;
                printf("  %dx%d at %d%%: \"%s\" does not fit\n", sizes[size][0], sizes[size][1], sizes[size][2],
                       canvas_cut_text(red));
            }
        }
        ui_resize(1360, 765, 100);
        livery_click(1018, 408); /* the other tab */
    }
    check(cut == 0, "every text of the livery editor fits into every window");

    livery_click(1208, 705); /* Done */
    check(ui_mode != 10 && livery_layout(teams[1].livery) == LIVERY_COUNT, "Done keeps the livery and closes the editor");
    check(livery_editor_open() == 1 && livery_editor_team() == 0, "the editor opens again with the first team");
    livery_click(592, 345);
    check(!is_as_it_comes(teams[0].livery), "whose paint can be changed");
    livery_click(1037, 705); /* Cancel */
    check(ui_mode != 10 && is_as_it_comes(teams[0].livery) && livery_layout(teams[0].livery) == 0,
          "Cancel puts everything back");

    livery_close();
    paint_close(bits);
    free(bits);
    free((void *)saved_screen);
    free((void *)page_button_pictures);
    free(kept);
    framebuffer = 0;
    saved_screen = 0;
    page_button_pictures = 0;
    _putenv("GPM2X_INI=");
    remove(ini);
}

int main(void)
{
    int i;

    setvbuf(stdout, NULL, _IONBF, 0);
    pixels = malloc(MOST_PIXELS * 4);
    new_game(12345);
    check_parts();
    check_odd_parts();
    check_settings();
    check_screens("a new game");
    check_talks();
    for (i = 0; i < PLAYED_TEAMS; i++) {
        memcpy(team_names + i * 20, "Wwwwwwwwwwwwwwwwwww", 20);
    }
    teams[player_team].cash = -1234567890;
    race_index = 15;
    check_screens("long names and debts");
    check_livery();
    printf("%d failures\n", failures);
    return failures != 0;
}
