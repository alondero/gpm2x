/* From the start of the program to the first day at the desk: the kind of game, how hard it is, and which team. */
#include <string.h>

#include "art.h"
#include "game.h"
#include "settings_screen.h"
#include "stage.h"

#include "../../platform/mods.h"

#define VK_ESCAPE 0x1B
#define VK_RETURN 0x0D

extern int main_window;
extern int sponsor_order[]; /* the choice of a team keeps its list here: by last year's place */
extern unsigned char team_to_select;
extern int chosen_value;
extern unsigned int difficulty_panel_kind;
void show_options_page(int owner);
void ask_to_leave_race(void);
void draw_career_options_page(), draw_difficulty_panel(), draw_quick_start_page(), draw_select_team_panel(),
    draw_scenarios_panel(), draw_team_selection_panel(), draw_team_logo_panel(), draw_team_to_play_panel(),
    draw_customise_teams_panel();

/* The front page ----------------------------------------------------------------------------------------------------- */

static void open_options(int unused)
{
    (void)unused;
    show_options_page(main_window);
}

static void open_mods(int unused)
{
    (void)unused;
    show_mods_window();
}

static void leave(int unused)
{
    (void)unused;
    ask_to_leave_race();
}

static void draw_wordmark(float x, float y, float size)
{
    float width = text_at(x, y, FONT_DISPLAY, size, theme.text, "GRAND PRIX");

    text_at(x, y + size * 0.88f, FONT_DISPLAY, size, theme.text, "MANAGER");
    width = text_wide(FONT_DISPLAY, size, "MANAGER");
    fill_slanted(area_of(x + width + size * 0.16f, y + size * 1.02f, size * 0.74f, size * 0.76f), size * 0.18f, theme.accent);
    text_in(area_of(x + width + size * 0.2f, y + size * 1.0f, size * 0.8f, size * 0.8f), FONT_DISPLAY, size * 0.8f,
            theme.on_accent, ALIGN_CENTRE, "2");
}

static void front(struct area area)
{
    static const struct {
        int control;
        enum ui_icon icon;
        const char *name, *text;
    } ways[] = {{2, ICON_TROPHY, "New career", "Ten seasons. Pick any team on the grid."},
                {1, ICON_ZAP, "Quick start", "Name a team and go straight to the desk."},
                {3, ICON_TARGET, "Challenges", "Five contracts of three seasons, each with a goal."},
                {5, ICON_FOLDER_OPEN, "Load game", "Go on where you saved."},
                {4, ICON_GLOBE, "Network game", "Against other managers."}};
    struct area menu, line, foot;
    int i;

    draw_image(art_picture("main14.pcx"), area, 0, 1);
    fill_gradient_across(area_of(0, 0, area.w * 0.72f, area.h), 0xF80B0D11, 0x000B0D11);
    fill_gradient(area_of(0, area.h - 220, area.w, 220), 0x000B0D11, 0xD00B0D11);
    draw_wordmark(72, 62, 74);
    menu = area_of(72, 236, 470, 400);
    for (i = 0; i < 5; i++) {
        float lit;

        line = row_of(menu, i, 68, 8);
        if (ui_press(line)) {
            stage_press(ways[i].control);
        }
        lit = ui_ease(ui_name(ways, i), ui_is_hot() || ui_has_focus() ? 1.0f : 0.0f, 140);
        fill_round(line, 8, blend(fade(0xFF20242D, 0.82f), theme.accent, lit));
        if (i == 0 && lit < 1) {
            fill_round(area_of(line.x, line.y, 4, line.h), 2, theme.accent);
        }
        draw_icon_in(ways[i].icon, area_of(line.x, line.y, 72, line.h), 26, blend(theme.text, theme.on_accent, lit));
        text_at(line.x + 74, line.y + 11, FONT_NARROW_BOLD, 24, blend(theme.text, theme.on_accent, lit), ways[i].name);
        text_at(line.x + 74, line.y + 39, FONT_BODY, 14, blend(theme.soft, theme.on_accent, lit), ways[i].text);
        draw_icon_in(ICON_CHEVRON_RIGHT, area_of(line.x + line.w - 52 + 6 * lit, line.y, 40, line.h), 20,
                     blend(theme.faint, theme.on_accent, lit));
    }
    foot = area_of(72, area.h - 68, area.w - 144, 38);
    line = cut_left(&foot, 118);
    if (ui_button(line, BUTTON_QUIET, ICON_SETTINGS, "Options")) {
        stage_call(open_options, 0);
    }
    cut_left(&foot, 8);
    if (ui_button(cut_left(&foot, 88), BUTTON_QUIET, ICON_LOG_OUT, "Quit")) {
        stage_call(leave, 0);
    }
    cut_left(&foot, 8);
    if (ui_button(cut_left(&foot, 150), BUTTON_QUIET, ICON_PACKAGE,
                  mod_count() == 0 ? "Mods" : form("%d mod%s active", mod_count(), mod_count() == 1 ? "" : "s"))) {
        stage_call(open_mods, 0);
    }
}

/* Steps ------------------------------------------------------------------------------------------------------------- */

/* A page of its own for what the original asked in a panel. */
static struct area step(const char *photo, const char *title, const char *text)
{
    struct area area = area_of(0, 0, ui.width, ui.height), head;

    fill(area, theme.back);
    draw_image(art_mood(photo), area, 0, 0.35f);
    area = inset(area, 72, 0);
    head = cut_top(&area, 126);
    fill(area_of(head.x, 46, 4, 56), theme.accent);
    text_at(head.x + 20, 40, FONT_DISPLAY, 42, theme.text, title);
    text_at(head.x + 20, 84, FONT_BODY, 16, theme.soft, text);
    return area;
}

static void step_buttons(struct area *area, const char *next)
{
    struct area foot = cut_bottom(area, 92);

    foot = cut_top(&foot, 68);
    cut_top(&foot, 20);
    if (ui_button(cut_left(&foot, 130), BUTTON_PLAIN, ICON_CHEVRON_LEFT, "Back") || ui_key(VK_ESCAPE)) {
        stage_press(1);
    }
    if (ui_button(cut_right(&foot, 220), BUTTON_MAIN, ICON_NONE, next) || ui_key(VK_RETURN)) {
        stage_press(0);
    }
}

/* What set_up_new_game gives a team: 20 million on the first level; on the others an amount that depends on how good the
 * team is, less a tenth for each level. */
static int opening_budget(int team, int level)
{
    static const int millions[] = {10, 10, 7, 7, 4, 4, 2, 2, 1, 1};
    int quality = teams[team].quality;

    return level == 0 ? 20000000 : millions[quality > 9 ? 9 : quality] * 1000000 / 100 * (100 - level * 10);
}

static void levels(struct area area)
{
    static const char *const about[] = {
        "Every team starts with the same $20m, whatever its results.",
        "The budget depends on the team: 90% of its normal funds.",
        "80% of the team's normal funds, and sponsors cool off faster.",
        "70% of the team's normal funds. A small team has to sell before it can build.",
        "60% of the team's normal funds. For those who know the game by heart."};
    struct area list, line;
    int i;

    area = step("main5.pcx", "How hard should it be?", "You cannot change this later.");
    step_buttons(&area, "Continue");
    list = area_of(area.x, area.y, area.w < 860 ? area.w : 860, area.h);
    for (i = 0; i < 5; i++) {
        int is_chosen = page_choice_1 == i, k;
        float lit;

        line = row_of(list, i, 84, 12);
        if (ui_press(line) || ui_key('1' + i)) {
            stage_press(i + 2);
        }
        lit = ui_ease(ui_name(about, i), is_chosen ? 1.0f : ui_is_hot() ? 0.35f : 0, 140);
        fill_round(line, 10, blend(fade(theme.panel, 0.9f), theme.raised, lit));
        if (is_chosen || ui_has_focus()) {
            frame_round(line, 10, 2, theme.accent);
        }
        for (k = 0; k < 5; k++) {
            fill_slanted(area_of(line.x + 28 + k * 13, line.y + 50 - k * 6, 9, 14 + k * 6), 2,
                         k <= i ? theme.accent : theme.hover);
        }
        text_at(line.x + 124, line.y + 18, FONT_NARROW_BOLD, 24, theme.text, txt(0x1cbb + i));
        text_at(line.x + 124, line.y + 47, FONT_BODY, 15, theme.soft, about[i]);
        if (is_chosen) {
            draw_icon_in(ICON_CIRCLE_CHECK, area_of(line.x + line.w - 64, line.y, 48, line.h), 24, theme.accent);
        }
    }
}

/* Teams ------------------------------------------------------------------------------------------------------------- */

static const char *engine_text(int team)
{
    return trimmed(manufacturer_names + engines[teams[team].engine].manufacturer * 0x14);
}

static void team_card(struct area card, int team, int is_chosen, int is_advised, int level)
{
    colour of = team_colour(team);
    struct area inside = inset(card, 16, 12), head;
    float lit = ui_ease(ui_name(team_card, team), is_chosen ? 1.0f : ui_is_hot() ? 0.5f : 0, 140);

    fill_round(card, 10, blend(fade(theme.panel, 0.92f), theme.hover, lit * 0.7f));
    fill_round(area_of(card.x, card.y + 12, 4, card.h - 24), 2, of);
    if (is_chosen || ui_has_focus()) {
        frame_round(card, 10, 2, theme.text);
    }
    head = cut_top(&inside, 40);
    draw_logo(team, cut_left(&head, 40));
    cut_left(&head, 12);
    text_in(cut_top(&head, 24), FONT_NARROW_BOLD, 21, theme.text, ALIGN_LEFT, team_text(team));
    text_in(head, FONT_BODY, 12.5f, theme.soft, ALIGN_LEFT, form("%s last year", ordinal(teams[team].last_position + 1)));
    cut_top(&inside, 8);
    head = cut_top(&inside, 20);
    text_in(head, FONT_BODY_MEDIUM, 14, theme.text, ALIGN_LEFT, short_money(opening_budget(team, level)));
    text_in(head, FONT_BODY, 13, is_advised ? theme.good : theme.soft, ALIGN_RIGHT,
            is_advised ? "Suits this level" : engine_text(team));
}

static void team_details(struct area area, int team, int level)
{
    struct area inside, line, seat;
    int i;
    colour of = team_colour(team);

    fill_round(area, 12, theme.panel);
    fill_round(area_of(area.x, area.y, area.w, 6), 3, of);
    inside = inset(area, 24, 24);
    line = cut_top(&inside, 60);
    draw_logo(team, cut_left(&line, 60));
    cut_left(&line, 16);
    text_in(cut_top(&line, 34), FONT_DISPLAY, 30, theme.text, ALIGN_LEFT, team_text(team));
    text_in(cut_top(&line, 20), FONT_BODY, 14, theme.soft, ALIGN_LEFT, country_text(teams[team].home_country));
    cut_top(&inside, 16);
    line = cut_top(&inside, 128);
    for (i = 0; i < 2; i++) {
        int driver = season_driver(team, i);

        seat = column(line, i, 2, 12);
        if (driver >= 0) {
            draw_portrait(driver, cut_left(&seat, 84), 6);
            cut_left(&seat, 10);
            cut_top(&seat, 6);
            draw_flag_of(drivers[driver].country, seat.x, seat.y, 14);
            cut_top(&seat, 20);
            text_wrapped(seat, FONT_NARROW_BOLD, 17, 19, theme.text, driver_text(driver));
            text_in(cut_bottom(&seat, 22), FONT_BODY, 13, theme.soft, ALIGN_LEFT, form("Age %d", drivers[driver].age));
        }
    }
    cut_top(&inside, 14);
    ui_pair(cut_top(&inside, 26), "Engine", engine_text(team));
    ui_pair(cut_top(&inside, 26), "Championships won", grouped(teams[team].championships));
    ui_pair(cut_top(&inside, 26), "Race wins", grouped(teams[team].wins));
    cut_top(&inside, 12);
    fill(cut_top(&inside, 1), theme.line);
    cut_top(&inside, 14);
    ui_label(cut_top(&inside, 18), "Opening budget");
    text_in(cut_top(&inside, 36), FONT_NARROW_BOLD, 31, theme.text, ALIGN_LEFT, money(opening_budget(team, level)));
    text_wrapped(inside, FONT_BODY, 13.5f, 19, theme.soft,
                 level == 0 ? "On this level every team gets the same."
                            : form("What a team of this standing gets, less %d%% for the level. Sponsors and prize money are "
                                   "up to you.", level * 10));
}

static void team_grid(struct area area, int chosen, int by_place, int level)
{
    static const unsigned char last_advised[] = {2, 5, 7, 10, 12}; /* as in draw_team_selection_row */
    int columns = area.w > 1000 ? 4 : 3, rows = (13 + columns - 1) / columns, i;
    struct area grid = area;
    float height = (area.h - (rows - 1) * 12) / rows;

    height = height > 116 ? 116 : height;
    for (i = 0; i < 13; i++) {
        struct area card = column(row_of(grid, i / columns, height, 12), i % columns, columns, 12);
        int team = by_place ? sponsor_order[i] : i;

        /* The first list has a control for each line of it, the second for each team. */
        if (ui_press(card)) {
            stage_press(i + 2);
        }
        team_card(card, team, team == chosen, by_place && i <= last_advised[level] && i >= last_advised[level] - 2, level);
    }
}

static void career_team(struct area area)
{
    struct area side;

    area = step("main2.pcx", "Choose your team", form("%s level. The budget is what the team has on the first day.",
                                                       txt(0x1cbb + game_difficulty)));
    step_buttons(&area, "Start career");
    side = cut_right(&area, 360);
    cut_right(&area, 24);
    side.h = side.h > 500 ? 500 : side.h;
    team_grid(area, page_choice_1, 1, game_difficulty);
    team_details(side, page_choice_1, game_difficulty);
}

static void quick_team(struct area area)
{
    struct area side;

    area = step("main2.pcx", "Choose your team", "The team you will give a name.");
    step_buttons(&area, "Take this team");
    side = cut_right(&area, 360);
    cut_right(&area, 24);
    side.h = side.h > 500 ? 500 : side.h;
    team_grid(area, team_to_select, 0, game_difficulty);
    team_details(side, team_to_select, game_difficulty);
}

/* The whole grid ------------------------------------------------------------------------------------------------------ */

#define GRID_ROW 0x12 /* of the original, whose handler looks where the mouse is */

static void grid(struct area area)
{
    static const float widths[] = {40, 0, 0, 190, 190, 150};
    static const char *const heads[] = {"", "Team", "Manager", "Home", "Engine", "Managed by"};
    static char names[13][2][50];
    static unsigned int shown_at;
    struct area cells[6], head, foot, line;
    float height;
    int i, k, is_new = ui.now - shown_at > 400;

    shown_at = ui.now;
    area = step("main2.pcx", "The grid", "Rename teams and managers, or change engines. You can also leave it all as it is.");
    foot = cut_bottom(&area, 84);
    foot = cut_top(&foot, 60);
    cut_top(&foot, 12);
    if (ui_button(cut_right(&foot, 220), BUTTON_MAIN, ICON_FLAG, stage_can(0x20) ? "Start game" : "Done") || ui_key(VK_RETURN)) {
        stage_press(0x1f);
    }
    if (stage_can(0x20)) {
        if (ui_button(cut_left(&foot, 150), BUTTON_PLAIN, ICON_PALETTE, "Car colours")) {
            stage_press(0x21);
        }
        cut_left(&foot, 12);
        if (ui_button(cut_left(&foot, 170), BUTTON_PLAIN, ICON_FOLDER_OPEN, "Load a line-up")) {
            stage_press(0x20);
        }
    }
    fill_round(inset(area, -16, -4), 10, fade(theme.panel, 0.9f));
    head = cut_top(&area, 28);
    ui_columns(head, widths, 6, 12, cells);
    for (k = 1; k < 6; k++) {
        ui_label(cells[k], heads[k]);
    }
    height = area.h / 13;
    for (i = 0; i < 13; i++) {
        int mouse_y = 0x57 + i * GRID_ROW + 8, is_own = teams[i].control == 1;

        line = inset(area_of(area.x, area.y + i * height, area.w, height), 0, 3);
        if (is_new) {
            strcpy(names[i][0], trimmed(stage_field(5 + 2 * i)));
            strcpy(names[i][1], trimmed(stage_field(6 + 2 * i)));
        }
        ui_columns(line, widths, 6, 12, cells);
        if (ui_press(cells[0])) {
            stage_press_point(1, 0x210, mouse_y);
        }
        ui_tip("Change the logo");
        draw_logo(i, cells[0]);
        for (k = 0; k < 2; k++) {
            if (ui_text_field(cells[1 + k], names[i][k], k == 0 ? 17 : 19)) {
                stage_text(5 + 2 * i + k, names[i][k]);
            }
        }
        if (ui_button(cells[3], BUTTON_PLAIN, ICON_NONE, country_text(teams[i].home_country))) {
            stage_press_point(4, 0x190, mouse_y);
        }
        if (ui_button(cells[4], BUTTON_PLAIN, ICON_NONE, engine_text(i))) {
            stage_press_point(3, 0x1e0, mouse_y);
        }
        if (ui_button(cells[5], is_own ? BUTTON_MAIN : BUTTON_PLAIN, is_own ? ICON_USER : ICON_NONE,
                      is_own ? "Player" : teams[i].control == 2 ? "Not entered" : "Computer")) {
            stage_press_point(2, 0x240, mouse_y);
        }
    }
}

/* Quick start ------------------------------------------------------------------------------------------------------- */

static void quick_start(struct area area)
{
    static char names[2][50];
    static unsigned int shown_at;
    struct area side, line;
    int i;

    area = step("main14.pcx", "Quick start", "Give your team its name and colours.");
    if (ui.now - shown_at > 400) { /* the page has been away */
        strcpy(names[0], stage_field(3));
        strcpy(names[1], stage_field(4));
    }
    shown_at = ui.now;
    side = cut_right(&area, 360);
    side.h = 500;
    team_details(side, 0, game_difficulty);
    line = cut_bottom(&area, 92);
    line = cut_top(&line, 68);
    cut_top(&line, 20);
    cut_right(&line, 24);
    if (ui_button(cut_left(&line, 130), BUTTON_PLAIN, ICON_CHEVRON_LEFT, "Back") || ui_key(VK_ESCAPE)) {
        stage_press(2);
    }
    if (ui_button(cut_right(&line, 220), BUTTON_MAIN, ICON_FLAG, "Start game") || ui_key(VK_RETURN)) {
        stage_press(1);
    }
    area.w = area.w > 560 ? 560 : area.w - 24;
    for (i = 0; i < 2; i++) {
        ui_label(cut_top(&area, 24), i == 0 ? "Team name" : "Your name");
        if (ui_text_field(cut_top(&area, 46), names[i], i == 0 ? 17 : 19)) {
            /* The handler reads both fields each time, and does nothing else for a field. */
            stage_text(3 + i, names[i]);
        }
        cut_top(&area, 22);
    }
    line = cut_top(&area, 72);
    draw_logo(0, cut_left(&line, 72));
    cut_left(&line, 20);
    if (ui_button(centred(cut_left(&line, 180), 180, 44), BUTTON_PLAIN, ICON_PALETTE, "Change logo")) {
        stage_press(5);
    }
    cut_left(&line, 12);
    if (ui_button(centred(cut_left(&line, 200), 200, 44), BUTTON_PLAIN, ICON_USERS, "Choose another team")) {
        stage_press(6);
    }
}

static void logos(struct area area)
{
    struct area inside = ui_modal(660, 520, "Team logo"), foot;
    int i;

    (void)area;
    foot = cut_bottom(&inside, 44);
    if (ui_button(cut_left(&foot, 120), BUTTON_PLAIN, ICON_NONE, "Cancel") || ui_key(VK_ESCAPE)) {
        stage_press(1);
    }
    if (ui_button(cut_right(&foot, 160), BUTTON_MAIN, ICON_CHECK, "Use this logo")) {
        stage_press(0);
    }
    for (i = 0; i < 40; i++) {
        struct area tile = area_of(inside.x + i % 8 * 74.5f, inside.y + i / 8 * 74.5f, 66, 66);

        if (ui_press(tile)) {
            stage_press_at(2 + i / 8, (i % 8 * 38 + 19) / 304.0f);
        }
        if (i == chosen_value || ui_is_hot()) {
            frame_round(inset(tile, -4, -4), 12, 3, i == chosen_value ? theme.accent : theme.faint);
        }
        draw_logo_number(i, tile);
    }
}

/* Contracts of three seasons ----------------------------------------------------------------------------------------- */

static void scenarios(struct area area)
{
    static const enum ui_icon icons[] = {ICON_WRENCH, ICON_SLIDERS_HORIZONTAL, ICON_USER_ROUND, ICON_ZAP, ICON_CROWN};
    struct area list, text;
    char story[600] = "";
    int i;

    area = step("main12.pcx", "Challenges", "Three seasons to do what the people with the money expect.");
    step_buttons(&area, "Accept the contract");
    list = cut_left(&area, area.w * 0.45f);
    cut_left(&area, 24);
    for (i = 0; i < 5; i++) {
        struct area line = row_of(list, i, 72, 10);
        int is_chosen = page_choice_1 == i;

        if (ui_press(line) || ui_key('1' + i)) {
            stage_press(i + 2);
        }
        fill_round(line, 10, is_chosen || ui_is_hot() ? theme.raised : fade(theme.panel, 0.9f));
        if (is_chosen || ui_has_focus()) {
            frame_round(line, 10, 2, theme.accent);
        }
        draw_icon_in(icons[i], cut_left(&line, 72), 26, is_chosen ? theme.accent : theme.soft);
        text_in(line, FONT_NARROW_BOLD, 22, theme.text, ALIGN_LEFT, txt(1 + i));
    }
    text = cut_top(&area, 400);
    fill_round(text, 12, theme.panel);
    text = inset(text, 32, 28);
    text_in(cut_top(&text, 40), FONT_DISPLAY, 32, theme.text, ALIGN_LEFT, txt(1 + page_choice_1));
    cut_top(&text, 12);
    for (i = 0; i < 7; i++) {
        strncat(story, trimmed(txt(7 + page_choice_1 * 7 + i)), sizeof(story) - strlen(story) - 2);
        strcat(story, " ");
    }
    text_wrapped(text, FONT_BODY, 18, 28, theme.text, story);
}

/* Whose turn it is ---------------------------------------------------------------------------------------------------- */

static void turn(struct area area)
{
    struct area inside = ui_modal(460, 300, "");

    (void)area;
    draw_logo(player_team, cut_top(&inside, 84));
    cut_top(&inside, 12);
    text_in(cut_top(&inside, 42), FONT_DISPLAY, 34, theme.text, ALIGN_CENTRE, team_text(player_team));
    text_in(cut_top(&inside, 26), FONT_BODY, 16, theme.soft, ALIGN_CENTRE, form("%s, it is your turn.", manager_text(player_team)));
    if (ui_button(cut_bottom(&inside, 46), BUTTON_MAIN, ICON_NONE, "Continue") || ui_key(VK_RETURN)) {
        stage_press(0);
    }
}

const struct screen start_screens[] = {
    {draw_career_options_page, SCREEN_WHOLE, front},
    {draw_quick_start_page, SCREEN_WHOLE, quick_start},
    {draw_difficulty_panel, SCREEN_PANEL, levels},
    {draw_team_selection_panel, SCREEN_PANEL, career_team},
    {draw_select_team_panel, SCREEN_PANEL, quick_team},
    {draw_scenarios_panel, SCREEN_PANEL, scenarios},
    {draw_customise_teams_panel, SCREEN_PANEL, grid},
    {draw_team_logo_panel, SCREEN_PANEL, logos},
    {draw_team_to_play_panel, SCREEN_PANEL, turn},
    {0}};
