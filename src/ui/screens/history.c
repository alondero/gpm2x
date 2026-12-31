/* The end of a season and of a career, and what is remembered of them. */
#include <string.h>

#include "art.h"
#include "game.h"
#include "people.h"
#include "score.h"
#include "stage.h"

#define FIRST_YEAR 1996
#define SEASONS 10 /* of a career; teams[].history has no more */
#define GOLD 0xFFF2C14E
#define SILVER 0xFFC4CCD8
#define BRONZE 0xFFCF8A55

extern unsigned char past_winning_teams[], past_winning_drivers[], past_winning_driver_teams[];
extern int page_choice_3;
int winning_team_points(int place);
int winning_driver_points(int place);
char *driver_name_from_byte(int driver);
void draw_achievement_page(), draw_achievement_graph_page(), draw_past_winners_page(), draw_high_scores_page(),
    draw_season_end_page(), draw_drivers_roll_page(), draw_teams_roll_page(), draw_calendar_roll_page(), draw_career_end_page();

static const char *old_driver(int byte)
{
    return trimmed(driver_name_from_byte(byte));
}

static colour medal(int place)
{
    return place == 0 ? GOLD : place == 1 ? SILVER : place == 2 ? BRONZE : theme.soft;
}

/* The career ----------------------------------------------------------------------------------------------------------- */

/* On the evening of the last race the season that has just ended is in the table already, but not in season_number. */
static int seasons_done(void)
{
    int count = season_number + (race_index == 0 && page_context == 10);

    return count > SEASONS ? SEASONS : count;
}

static void season_line(struct area line, int season)
{
    static const float widths[] = {56, 70, 70, 0, 0, 0};
    const struct season_result *result = &teams[player_team].history[season];
    struct area cells[6], half;
    int seat;

    ui_columns(inset(line, 12, 0), widths, 6, 20, cells);
    number_in(cells[0], FONT_NARROW_BOLD, 20, theme.text, ALIGN_LEFT, form("%d", FIRST_YEAR + season));
    text_in(cells[1], FONT_NARROW_BOLD, 20, medal((short)result->position), ALIGN_LEFT, ordinal((short)result->position + 1));
    number_in(cells[2], FONT_BODY_BOLD, 15, theme.text, ALIGN_RIGHT, grouped(result->points));
    for (seat = 0; seat < 3; seat++) {
        struct area cell = centred(cells[3 + seat], cells[3 + seat].w, 40);

        half = cut_top(&cell, 21);
        if (result->seats[seat].driver == 0xff) {
            text_in(half, FONT_BODY, 14, theme.faint, ALIGN_LEFT, "Nobody");
            continue;
        }
        text_in(half, FONT_BODY_BOLD, 14, theme.text, ALIGN_LEFT, old_driver(result->seats[seat].driver));
        text_in(cell, FONT_BODY, 12.5f, theme.soft, ALIGN_LEFT,
                form("%s, %d points%s", ordinal((short)result->seats[seat].position + 1), (short)result->seats[seat].points,
                     result->seats[seat].wins == 0 ? "" : form(", %d win%s", result->seats[seat].wins, result->seats[seat].wins == 1 ? "" : "s")));
    }
}

/* One column for a season: as high as its points, with the place on top. */
static void career_chart(struct area area, int count)
{
    struct area inside = ui_card(area, "Points and championship position"), names = cut_bottom(&inside, 24);
    int i, most = 1;

    for (i = 0; i < count; i++) {
        most = teams[player_team].history[i].points > most ? teams[player_team].history[i].points : most;
    }
    fill(area_of(inside.x, inside.y + inside.h, inside.w, 1), theme.line);
    for (i = 0; i < SEASONS; i++) {
        struct area place = column(inside, i, SEASONS, 12), year = column(names, i, SEASONS, 12);
        const struct season_result *result = &teams[player_team].history[i];
        float height;

        number_in(year, FONT_BODY, 13, i < count ? theme.soft : theme.faint, ALIGN_CENTRE, form("%d", FIRST_YEAR + i));
        if (i >= count) {
            continue;
        }
        height = 4 + (inside.h - 50) * result->points / most;
        fill_round(area_of(place.x, place.y + place.h - height, place.w, height), 3, theme.accent);
        text_in(area_of(place.x - 6, place.y + place.h - height - 44, place.w + 12, 24), FONT_NARROW_BOLD, 18,
                medal((short)result->position), ALIGN_CENTRE, ordinal((short)result->position + 1));
        number_in(area_of(place.x - 6, place.y + place.h - height - 21, place.w + 12, 18), FONT_BODY, 13, theme.soft, ALIGN_CENTRE,
                  form("%d", (int)result->points));
    }
}

static void career(struct area area)
{
    static const float widths[] = {56, 70, 70, 0, 0, 0};
    static const char *const names[] = {"Season", "Position", "Points", "Driver 1", "Driver 2", "Test driver"};
    const struct team *team = &teams[player_team];
    int count = seasons_done(), i, k;
    struct area line, cells[6], list;

    if (page_context == 10) {
        event_continue(&area, "Continue", 1);
    }
    if (count == 0) {
        ui_empty(area, ICON_HISTORY, "Your first season", "After each season its results are added here.");
        return;
    }
    line = cut_top(&area, 58);
    ui_stat(column(line, 0, 5, 16), "Championships", grouped(team->championships), NULL, 0);
    ui_stat(column(line, 1, 5, 16), "Races", grouped(team->races), NULL, 0);
    ui_stat(column(line, 2, 5, 16), "Wins", grouped(team->wins), NULL, 0);
    ui_stat(column(line, 3, 5, 16), "Pole positions", grouped(team->poles), NULL, 0);
    ui_stat(column(line, 4, 5, 16), "Points", grouped((int)team->total_points + team->points), NULL, 0);
    cut_top(&area, 14);
    career_chart(cut_top(&area, 236), count);
    cut_top(&area, 16);
    if (area.h > count * 50.0f + 48) {
        area.h = count * 50.0f + 48;
    }
    fill_round(area, 10, theme.panel);
    area = inset(area, 14, 10);
    line = cut_top(&area, 24);
    cut_right(&line, scroll_bar(area, count * 50.0f));
    ui_columns(inset(line, 12, 0), widths, 6, 20, cells);
    for (k = 0; k < 6; k++) {
        text_in(cells[k], FONT_BODY_MEDIUM, 12.5f, theme.soft, k == 2 ? ALIGN_RIGHT : ALIGN_LEFT, names[k]);
    }
    list = ui_scroll(area, count * 50.0f);
    for (i = 0; i < count; i++) {
        line = row_of(list, i, 50, 0);
        ui_row(line, i, 0, 0);
        season_line(line, count - 1 - i); /* the latest first */
    }
    ui_scroll_end();
}

/* Champions of past seasons ---------------------------------------------------------------------------------------------- */

static void past_winners(struct area area)
{
    static const float widths[] = {60, 0, 60, 0, 0, 60};
    static const char *const names[] = {"Season", "Constructors' champion", "Points", "World champion", "Drove for", "Points"};
    int count = season_number, i, k;
    struct area line, cells[6], list;

    line = cut_top(&area, 38);
    if (ui_button(cut_right(&line, 160), BUTTON_PLAIN, ICON_LIST_ORDERED, "Best seasons")) {
        stage_press(2);
    }
    text_in(line, FONT_BODY, 14.5f, theme.soft, ALIGN_LEFT, "Who won the championships since your career began.");
    cut_top(&area, 14);
    if (count == 0) {
        ui_empty(area, ICON_TROPHY, "No champions yet", form("The first ones are known at the end of %d.", current_year));
        return;
    }
    if (area.h > count * 48.0f + 48) {
        area.h = count * 48.0f + 48;
    }
    fill_round(area, 10, theme.panel);
    area = inset(area, 14, 10);
    line = cut_top(&area, 24);
    cut_right(&line, scroll_bar(area, count * 48.0f));
    ui_columns(inset(line, 12, 0), widths, 6, 20, cells);
    for (k = 0; k < 6; k++) {
        text_in(cells[k], FONT_BODY_MEDIUM, 12.5f, theme.soft, k == 2 || k == 5 ? ALIGN_RIGHT : ALIGN_LEFT, names[k]);
    }
    list = ui_scroll(area, count * 48.0f);
    for (i = 0; i < count; i++) {
        int season = count - 1 - i, team = past_winning_teams[season], driver_team = past_winning_driver_teams[season];

        line = row_of(list, i, 48, 0);
        ui_row(line, i, 0, 0);
        ui_columns(inset(line, 12, 0), widths, 6, 20, cells);
        number_in(cells[0], FONT_NARROW_BOLD, 20, theme.text, ALIGN_LEFT, form("%d", FIRST_YEAR + season));
        text_in(cells[1], FONT_BODY_BOLD, 15.5f, theme.text, ALIGN_LEFT, trimmed(team_names + team * 0x14));
        number_in(cells[2], FONT_BODY, 14.5f, theme.soft, ALIGN_RIGHT, form("%d", winning_team_points(season)));
        draw_icon_in(ICON_CROWN, cut_left(&cells[3], 24), 16, GOLD);
        text_in(cells[3], FONT_BODY_BOLD, 15.5f, theme.text, ALIGN_LEFT, old_driver(past_winning_drivers[season]));
        text_in(cells[4], FONT_BODY, 14.5f, theme.soft, ALIGN_LEFT, trimmed(team_names + driver_team * 0x14));
        number_in(cells[5], FONT_BODY, 14.5f, theme.soft, ALIGN_RIGHT, form("%d", winning_driver_points(season)));
    }
    ui_scroll_end();
}

static void best_seasons(struct area area)
{
    static const float widths[] = {40, 0, 0, 70, 80, 70, 70, 90};
    static const char *const names[] = {"", "Manager", "Team", "Season", "Position", "Points", "Wins", "Played"};
    int count = high_scores.count < 0 ? 0 : high_scores.count > 15 ? 15 : high_scores.count, i, k, is_event = page_context != 0;
    struct area foot = cut_bottom(&area, 44), line, cells[8];
    float height;

    cut_bottom(&area, 18);
    if (ui_button_if(count > 0, cut_left(&foot, 150), BUTTON_QUIET, ICON_TRASH_2, "Clear the list")) {
        stage_press(2);
    }
    if (ui_button(cut_right(&foot, is_event ? 220 : 130), is_event ? BUTTON_MAIN : BUTTON_PLAIN, is_event ? ICON_NONE : ICON_CHEVRON_LEFT,
                  is_event ? "Continue" : "Back") || (is_event && ui_key(KEY_RETURN))) {
        stage_press(1);
    }
    if (count == 0) {
        ui_empty(area, ICON_LIST_ORDERED, "No records yet", "The best seasons of all games are kept here.");
        return;
    }
    text_in(cut_top(&area, 24), FONT_BODY, 14.5f, theme.soft, ALIGN_LEFT, "The best seasons of all games played on this computer.");
    cut_top(&area, 12);
    if (area.h > count * 42.0f + 44) {
        area.h = count * 42.0f + 44;
    }
    fill_round(area, 10, theme.panel);
    area = inset(area, 14, 10);
    line = cut_top(&area, 24);
    ui_columns(inset(line, 12, 0), widths, 8, 14, cells);
    for (k = 1; k < 8; k++) {
        text_in(cells[k], FONT_BODY_MEDIUM, 12.5f, theme.soft, k == 5 || k == 6 || k == 7 ? ALIGN_RIGHT : ALIGN_LEFT, names[k]);
    }
    height = area.h / count;
    for (i = 0; i < count; i++) {
        const struct high_score *score = &high_scores.rows[i];

        line = row_of(area, i, height, 0);
        ui_row(line, i, 0, 0);
        ui_columns(inset(line, 12, 0), widths, 8, 14, cells);
        number_in(cells[0], FONT_NARROW_BOLD, 19, medal(i), ALIGN_CENTRE, form("%d", i + 1));
        text_in(cells[1], FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, trimmed(score->manager));
        text_in(cells[2], FONT_BODY, 14.5f, theme.soft, ALIGN_LEFT, trimmed(score->team));
        number_in(cells[3], FONT_BODY, 14.5f, theme.soft, ALIGN_LEFT, form("%d", score->year));
        text_in(cells[4], FONT_NARROW_BOLD, 18, medal(score->position), ALIGN_LEFT, ordinal(score->position + 1));
        number_in(cells[5], FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_RIGHT, form("%d", score->points));
        number_in(cells[6], FONT_BODY, 14.5f, theme.soft, ALIGN_RIGHT, form("%d", score->wins));
        number_in(cells[7], FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, trimmed(score->date));
    }
}

/* The end of a season --------------------------------------------------------------------------------------------------- */

static struct area hero(const char *photo, const char *label, const char *title, int control)
{
    struct area area = area_of(0, 0, ui.width, ui.height), head;

    fill(area, theme.back);
    draw_image(art_picture(photo), area, 0, 0.8f);
    fill(area, fade(theme.back, 0.5f));
    fill_gradient_across(area_of(0, 0, ui.width * 0.8f, ui.height), fade(theme.back, 0.92f), fade(theme.back, 0));
    area = inset(area, 64, 40);
    event_continue(&area, "Continue", control);
    head = cut_top(&area, 92);
    fill(area_of(head.x, head.y + 6, 4, 74), theme.accent);
    cut_left(&head, 22);
    ui_label(cut_top(&head, 22), label);
    text_in(cut_top(&head, 62), FONT_DISPLAY, 54, theme.text, ALIGN_LEFT, title);
    cut_top(&area, 22);
    return area;
}

static void season_end(struct area area)
{
    const struct team *own = &teams[player_team];
    int rise = own->last_position - own->position, seat;
    struct area line, card;

    area = hero("main5.pcx", team_text(player_team), form("The %d season is over", current_year), 1);
    area.w = area.w > 760 ? 760 : area.w;
    line = cut_top(&area, 110);
    text_in(cut_left(&line, 210), FONT_DISPLAY, 104, medal(own->position), ALIGN_LEFT, ordinal(own->position + 1));
    line = centred(line, line.w, 56);
    text_in(cut_top(&line, 30), FONT_NARROW_BOLD, 24, theme.text, ALIGN_LEFT, "in the constructors' championship");
    text_in(line, FONT_BODY, 16, rise > 0 ? theme.good : theme.soft, ALIGN_LEFT,
            rise > 0 ? form("%d place%s better than last year", rise, rise == 1 ? "" : "s")
            : rise == 0 ? "The same place as last year" : form("%d place%s lower than last year", -rise, rise == -1 ? "" : "s"));
    cut_top(&area, 18);
    line = cut_top(&area, 60);
    ui_stat(column(line, 0, 4, 12), "Points", grouped(own->points), NULL, 0);
    ui_stat(column(line, 1, 4, 12), "Wins", grouped(own->season_wins), NULL, 0);
    ui_stat(column(line, 2, 4, 12), "2nd places", grouped(own->season_seconds), NULL, 0);
    ui_stat(column(line, 3, 4, 12), "3rd places", grouped(own->season_thirds), NULL, 0);
    cut_top(&area, 18);
    for (seat = 0; seat < 2; seat++) {
        int driver = season_driver(player_team, seat);

        card = column(cut_top(&area, 0), seat, 2, 14);
        card.h = 92;
        if (driver < 0) {
            continue;
        }
        fill_round(card, 10, fade(theme.panel, 0.92f));
        card = inset(card, 12, 12);
        draw_portrait(driver, cut_left(&card, 68), 6);
        cut_left(&card, 14);
        number_in(cut_right(&card, 70), FONT_DISPLAY, 32, medal(drivers[driver].position), ALIGN_RIGHT, ordinal(drivers[driver].position + 1));
        card = centred(card, card.w, 46);
        text_in(cut_top(&card, 25), FONT_BODY_BOLD, 16.5f, theme.text, ALIGN_LEFT, driver_text(driver));
        text_in(card, FONT_BODY, 14, theme.soft, ALIGN_LEFT, form("%d point%s, %d win%s", drivers[driver].season_points,
             drivers[driver].season_points == 1 ? "" : "s",
                                                                  drivers[driver].season_wins, drivers[driver].season_wins == 1 ? "" : "s"));
    }
}

/* The champion large on the left, everybody else in the list. */
static void final_table(struct area area, const int *order, int count, int is_teams)
{
    struct area side = cut_left(&area, area.w * 0.4f), rows;
    int columns = count > 14 ? 2 : 1, per_column = (count + columns - 1) / columns, i, first = order[0];
    float height;

    ui_label(cut_top(&side, 24), is_teams ? "Constructors' champion" : "World champion");
    if (is_teams) {
        draw_logo(first, area_of(side.x, side.y + 8, 170, 170));
    } else {
        draw_portrait(first, area_of(side.x, side.y + 8, 170, 170), 12);
    }
    cut_top(&side, 196);
    text_in(cut_top(&side, 52), FONT_DISPLAY, 44, GOLD, ALIGN_LEFT, is_teams ? team_text(first) : driver_text(first));
    text_in(cut_top(&side, 28), FONT_BODY_MEDIUM, 17, theme.text, ALIGN_LEFT, is_teams ? manager_text(first) : driver_team_text(first));
    text_in(cut_top(&side, 26), FONT_BODY, 15.5f, theme.soft, ALIGN_LEFT,
            is_teams ? form("%d points, %d wins", teams[first].points, teams[first].season_wins)
                     : form("%d points, %d wins", drivers[first].season_points, drivers[first].season_wins));
    fill_round(area, 10, fade(theme.panel, 0.94f));
    area = inset(area, 14, 12);
    height = area.h / per_column;
    height = height > 44 ? 44 : height;
    for (i = 0; i < count; i++) {
        int who = order[i], team = is_teams ? who : drivers[who].team, place = is_teams ? teams[who].position : drivers[who].position,
            points = is_teams ? teams[who].points : drivers[who].season_points;

        rows = column(area, i / per_column, columns, 14);
        rows = row_of(rows, i % per_column, height, 0);
        ui_row(rows, i % per_column, team < PLAYED_TEAMS && is_player(team), 0);
        rows = inset(rows, 10, 0);
        number_in(cut_left(&rows, 30), FONT_NARROW_BOLD, 18, medal(place), ALIGN_CENTRE, form("%d", place + 1));
        cut_left(&rows, 10);
        number_in(cut_right(&rows, 36), FONT_NARROW_BOLD, 18, theme.text, ALIGN_RIGHT, form("%d", points));
        fill_round(centred(cut_left(&rows, 4), 4, height * 0.55f), 2, team < PLAYED_TEAMS ? team_colour(team) : theme.faint);
        cut_left(&rows, 10);
        text_in(rows, FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, is_teams ? team_text(who) : driver_text(who));
    }
}

static void drivers_final(struct area area)
{
    int order[78], count = drivers_by_position(order);

    area = hero("im0013_3.pcx", "Drivers' championship", form("Final standings %d", current_year), 1);
    if (count > 0) {
        final_table(area, order, count > 28 ? 28 : count, 0);
    }
}

static void teams_final(struct area area)
{
    int order[PLAYED_TEAMS], count = teams_by_position(order);

    area = hero("im0019_2.pcx", "Constructors' championship", form("Final standings %d", current_year), 1);
    if (count > 0) {
        final_table(area, order, count, 1);
    }
}

static void next_calendar(struct area area)
{
    int races = rules.races_in_season > 17 ? 17 : rules.races_in_season, half = (races + 1) / 2, i;
    float height;

    area = hero("main2.pcx", "The calendar", form("On to %d", current_year + 1), 1);
    text_in(cut_top(&area, 30), FONT_BODY, 16, theme.soft, ALIGN_LEFT, form("%d races, from %s to %s.", races,
                                                                                trimmed(tracks[rules.season_tracks[0]].name),
                                                                                trimmed(tracks[rules.season_tracks[races > 0 ? races - 1 : 0]].name)));
    cut_top(&area, 10);
    area.w = area.w > 900 ? 900 : area.w;
    height = area.h / (half > 0 ? half : 1);
    height = height > 56 ? 56 : height;
    for (i = 0; i < races; i++) {
        const struct track *track = &tracks[rules.season_tracks[i]];
        struct area line = inset(row_of(column(area, i / half, 2, 16), i % half, height, 0), 0, 3);

        fill_round(line, 8, fade(theme.panel, 0.92f));
        number_in(cut_left(&line, 48), FONT_NARROW_BOLD, 20, theme.soft, ALIGN_CENTRE, form("%d", i + 1));
        draw_flag_of(track->country, line.x, line.y + line.h / 2 - 9, 18);
        cut_left(&line, 42);
        text_in(cut_right(&line, 160), FONT_BODY, 14, theme.soft, ALIGN_LEFT, country_text(track->country));
        text_in(line, FONT_BODY_BOLD, 16, theme.text, ALIGN_LEFT, trimmed(track->name));
    }
}

/* The end of a career ---------------------------------------------------------------------------------------------------- */

static void career_end(struct area area)
{
    int id = page_choice_2 >= 0 && page_choice_2 < PLAYED_TEAMS ? page_choice_2 : player_team, why = page_choice_3, i;
    const struct team *team = &teams[id];
    int is_good = why == 0x16 || why == 0x39;
    const char *title = why == 0x16 ? "Mission accomplished" : why == 0x18 ? "Bankrupt" : why == 0x19 ? "Time to retire"
                        : why == 0x39 ? "You win the game" : "You are dismissed",
               *text = why == 0x16 ? "You reached the goal of your contract. The whole paddock talks about it."
                       : why == 0x18 ? "The money has run out, and the team has to close its doors."
                       : why == 0x19 ? "Ten seasons are enough for anybody. The team thanks you."
                       : why == 0x39 ? "No other manager is left in the race." : "The goal of your contract was not reached. The owners look for a new manager.";
    struct area line, card;

    area = hero(why == 0x16 ? "awinner2.pcx" : why == 0x18 ? "failure.pcx" : "main12.pcx",
                form("%s, %s", manager_text(id), team_text(id)), title, 1);
    area.w = area.w > 820 ? 820 : area.w;
    line = cut_top(&area, 34);
    draw_icon_in(is_good ? ICON_TROPHY : why == 0x19 ? ICON_FLAG : ICON_CIRCLE_X, cut_left(&line, 40), 26,
                 is_good ? GOLD : why == 0x19 ? theme.text : theme.bad);
    text_in(line, FONT_BODY, 18, theme.text, ALIGN_LEFT, text);
    cut_top(&area, 26);
    card = cut_top(&area, 220);
    fill_round(card, 10, fade(theme.panel, 0.94f));
    card = inset(card, 26, 22);
    ui_heading(cut_top(&card, 30), "Your career");
    cut_top(&card, 12);
    for (i = 0; i < 6; i++) {
        static const char *const labels[] = {"Seasons", "Championships", "Races", "Wins", "Pole positions", "Points"};
        const int values[] = {season_number, team->championships, team->races, team->wins, team->poles, (int)team->total_points};

        ui_stat(column(row_of(card, i / 3, 58, 8), i % 3, 3, 16), labels[i], grouped(values[i]), NULL, 0);
    }
}

const struct screen history_screens[] = {
    {draw_achievement_page, SCREEN_PAGE, career, "Career history", 17},
    {draw_achievement_graph_page, SCREEN_PAGE, career, "Career history", 17},
    {draw_past_winners_page, SCREEN_PAGE, past_winners, "Past winners", 19},
    {draw_high_scores_page, SCREEN_PAGE, best_seasons, "Best seasons", 19},
    {draw_season_end_page, SCREEN_WHOLE, season_end, "End of the season", 0},
    {draw_drivers_roll_page, SCREEN_WHOLE, drivers_final, "Final standings, drivers", 0},
    {draw_teams_roll_page, SCREEN_WHOLE, teams_final, "Final standings, teams", 0},
    {draw_calendar_roll_page, SCREEN_WHOLE, next_calendar, "Next calendar", 0},
    {draw_career_end_page, SCREEN_WHOLE, career_end, "End of the career", 0},
    {0}};
