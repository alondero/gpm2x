/* How a race ended and how the championships stand. */
#include <string.h>

#include "art.h"
#include "game.h"
#include "people.h"
#include "result.h"
#include "stage.h"

extern char car_incident[], driver_incidents[], raced_track;
void retirement_reason(int incident, char *text);
void draw_drivers_championship_page(), draw_constructors_championship_page(), draw_drivers_points_page(),
    draw_race_results_page(), draw_retirements_page(), draw_results_roll_page(), draw_drivers_podium_page(),
    draw_teams_podium_page();

#define GOLD 0xFFF2C14E
#define SILVER 0xFFC4CCD8
#define BRONZE 0xFFCF8A55

/* Shared -------------------------------------------------------------------------------------------------------------- */


static int is_before_first_race(struct area area)
{
    if (race_index > 0 || page_context == 10) {
        return 0;
    }
    ui_empty(area, ICON_FLAG, "The season has not started", "Standings appear after the first race.");
    return 1;
}

static colour medal(int place)
{
    return place == 0 ? GOLD : place == 1 ? SILVER : place == 2 ? BRONZE : theme.soft;
}

static void place_number(struct area area, int place, int is_shared)
{
    number_in(area, FONT_NARROW_BOLD, 19, medal(place), ALIGN_CENTRE, is_shared ? "=" : form("%d", place + 1));
}

static void team_cell(struct area cell, int team)
{
    if (team >= PLAYED_TEAMS) {
        text_in(cell, FONT_BODY, 14, theme.faint, ALIGN_LEFT, "Retired");
        return;
    }
    fill_round(centred(cut_left(&cell, 4), 4, 18), 2, team_colour(team));
    cut_left(&cell, 10);
    text_in(cell, FONT_BODY, 14, theme.soft, ALIGN_LEFT, team_text(team));
}

static void heads(struct area line, const float *widths, int count, float gap, const char *const *names, unsigned int right)
{
    struct area cells[24];
    int k;

    ui_columns(line, widths, count, gap, cells);
    for (k = 0; k < count; k++) {
        text_in(cells[k], FONT_BODY_MEDIUM, 12.5f, theme.soft, right & 1u << k ? ALIGN_RIGHT : ALIGN_LEFT, names[k]);
    }
}

/* Championships ------------------------------------------------------------------------------------------------------- */

static void drivers_table(struct area area)
{
    static const float widths[] = {30, 0, 100, 38, 40, 60, 46};
    static const char *const names[] = {"", "Driver", "Team", "Wins", "Poles", "", "Points"};
    struct area cells[7], line, list;
    int order[78], count = drivers_by_position(order), i, most;
    float height;

    most = count > 0 && drivers[order[0]].season_points > 0 ? drivers[order[0]].season_points : 1;
    fill_round(area, 10, theme.panel);
    area = inset(area, 14, 10);
    line = cut_top(&area, 24);
    height = area.h / (count > 0 ? count : 1);
    height = height < 30 ? 30 : height > 36 ? 36 : height;
    cut_right(&line, scroll_bar(area, count * height));
    heads(inset(line, 10, 0), widths, 7, 12, names, 0x58);
    list = ui_scroll(area, count * height);
    for (i = 0; i < count; i++) {
        const struct driver *driver = &drivers[order[i]];
        int is_own = is_player(driver->team);

        line = row_of(list, i, height, 0);
        if (!ui_in_sight(line)) {
            continue;
        }
        ui_row(line, i, is_own, 0);
        ui_columns(inset(line, 10, 0), widths, 7, 12, cells);
        place_number(cells[0], driver->position, i > 0 && drivers[order[i - 1]].position == driver->position);
        draw_flag_of(driver->country, cells[1].x, cells[1].y + cells[1].h / 2 - 7, 14);
        cut_left(&cells[1], 32);
        text_in(cells[1], FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, driver_text(order[i]));
        team_cell(cells[2], driver->team);
        number_in(cells[3], FONT_BODY, 14, driver->season_wins ? theme.text : theme.faint, ALIGN_RIGHT, form("%d", driver->season_wins));
        number_in(cells[4], FONT_BODY, 14, driver->season_poles ? theme.text : theme.faint, ALIGN_RIGHT, form("%d", driver->season_poles));
        ui_bar(centred(cells[5], cells[5].w, 6), (float)driver->season_points / most,
               driver->team < PLAYED_TEAMS ? team_colour(driver->team) : theme.faint);
        number_in(cells[6], FONT_NARROW_BOLD, 19, theme.text, ALIGN_RIGHT, form("%d", driver->season_points));
    }
    ui_scroll_end();
}

static void leader_card(struct area area, int driver, int second)
{
    int ahead = drivers[driver].season_points - drivers[second].season_points;
    struct area inside, picture;

    fill_round(area, 10, theme.panel);
    fill_round(area_of(area.x, area.y, area.w, 5), 2.5f, drivers[driver].team < PLAYED_TEAMS ? team_colour(drivers[driver].team) : theme.line);
    inside = inset(area, 20, 20);
    picture = cut_left(&inside, 96);
    draw_portrait(driver, cut_top(&picture, 96), 8);
    cut_left(&inside, 16);
    ui_label(cut_top(&inside, 20), "Championship leader");
    text_in(cut_top(&inside, 32), FONT_NARROW_BOLD, 25, theme.text, ALIGN_LEFT, driver_text(driver));
    text_in(cut_top(&inside, 22), FONT_BODY, 14, theme.soft, ALIGN_LEFT, driver_team_text(driver));
    text_in(cut_top(&inside, 24), FONT_BODY_MEDIUM, 14, theme.text, ALIGN_LEFT,
            ahead > 0 ? form("%d point%s ahead", ahead, ahead == 1 ? "" : "s") : "Level on points");
}

/* What a driver scored in the races of this season, as small bars. */
static void form_bars(struct area area, const struct driver *driver)
{
    int races = rules.races_in_season > 0 && rules.races_in_season <= 17 ? rules.races_in_season : 16, i;

    for (i = 0; i < races; i++) {
        struct area bar = column(area, i, races, 3);
        float height = i < race_index ? 3 + driver->race_points[i] / 10.0f * (area.h - 3) : 3;

        fill_round(area_of(bar.x, bar.y + bar.h - height, bar.w, height), 1.5f,
                   i >= race_index ? theme.line : driver->race_points[i] > 0 ? theme.accent : theme.faint);
    }
}

static void own_driver(struct area area, int driver, int leader)
{
    const struct driver *record = &drivers[driver];
    struct area line;

    line = cut_top(&area, 56);
    draw_portrait(driver, cut_left(&line, 56), 6);
    cut_left(&line, 14);
    number_in(cut_right(&line, 70), FONT_NARROW_BOLD, 30, theme.text, ALIGN_RIGHT, ordinal(record->position + 1));
    line = centred(line, line.w, 44);
    text_in(cut_top(&line, 24), FONT_BODY_BOLD, 16, theme.text, ALIGN_LEFT, driver_text(driver));
    text_in(line, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT,
            driver == leader ? form("%d points", record->season_points)
                             : form("%d point%s, %d behind", record->season_points, record->season_points == 1 ? "" : "s",
                                    drivers[leader].season_points - record->season_points));
    cut_top(&area, 12);
    form_bars(cut_top(&area, 34), record);
}

static void drivers_standings(struct area area)
{
    int order[78], count = drivers_by_position(order), i;
    struct area side, inside;

    if (page_context == 10) {
        event_continue(&area, "Continue", 1);
    }
    if (count < 2 || is_before_first_race(area)) {
        return;
    }
    side = cut_right(&area, 310);
    cut_right(&area, 20);
    drivers_table(area);
    leader_card(cut_top(&side, 140), order[0], order[1]);
    cut_top(&side, 16);
    inside = ui_card(cut_top(&side, side.h > 320 ? 320 : side.h), "Your drivers");
    for (i = 0; i < 2; i++) {
        int driver = season_driver(player_team, i);

        if (driver >= 0) {
            own_driver(cut_top(&inside, 108), driver, order[0]);
            cut_top(&inside, 14);
        }
    }
}

static void teams_table(struct area area)
{
    float widths[] = {34, 0, 200, 50, 150, 44};
    static const char *const names[] = {"", "Team", "Drivers", "Wins", "", "Points"};
    struct area cells[6], line;
    int order[PLAYED_TEAMS], count = teams_by_position(order), i, most;
    float height;

    most = count > 0 && teams[order[0]].points > 0 ? teams[order[0]].points : 1;
    widths[4] = area.w < 700 ? 70.0f : 150.0f;
    fill_round(area, 10, theme.panel);
    area = inset(area, 14, 10);
    heads(inset(cut_top(&area, 24), 10, 0), widths, 6, 12, names, 0x28);
    height = area.h / (count > 0 ? count : 1);
    height = height > 46 ? 46 : height;
    for (i = 0; i < count; i++) {
        const struct team *team = &teams[order[i]];
        int k;

        line = row_of(area, i, height, 0);
        ui_row(line, i, is_player(order[i]), 0);
        ui_columns(inset(line, 10, 0), widths, 6, 12, cells);
        place_number(cells[0], team->position, i > 0 && teams[order[i - 1]].position == team->position);
        draw_logo(order[i], centred(cut_left(&cells[1], 30), 28, 28));
        cut_left(&cells[1], 12);
        text_in(cells[1], FONT_BODY_BOLD, 15.5f, theme.text, ALIGN_LEFT, team_text(order[i]));
        cells[2] = centred(cells[2], cells[2].w, 34);
        for (k = 0; k < 2; k++) {
            int driver = season_driver(order[i], k);
            struct area half = cut_top(&cells[2], 17);

            if (driver >= 0) {
                number_in(cut_right(&half, 26), FONT_BODY, 12.5f, theme.soft, ALIGN_RIGHT, form("%d", drivers[driver].season_points));
                text_in(half, FONT_BODY, 12.5f, theme.soft, ALIGN_LEFT, driver_text(driver));
            }
        }
        number_in(cells[3], FONT_BODY, 14, team->season_wins ? theme.text : theme.faint, ALIGN_RIGHT, form("%d", team->season_wins));
        ui_bar(centred(cells[4], cells[4].w, 6), (float)team->points / most, team_colour(order[i]));
        number_in(cells[5], FONT_NARROW_BOLD, 20, theme.text, ALIGN_RIGHT, form("%d", team->points));
    }
}

static void gap_to(struct area line, const char *label, const char *team, int points)
{
    number_in(cut_right(&line, 50), FONT_BODY_BOLD, 14, theme.text, ALIGN_RIGHT, form("%d", points));
    cut_left(&line, text_in(line, FONT_BODY, 14, theme.soft, ALIGN_LEFT, label) + 4);
    text_in(line, FONT_BODY, 14, theme.soft, ALIGN_LEFT, team);
}

static void teams_standings(struct area area)
{
    int order[PLAYED_TEAMS], count = teams_by_position(order), i, place = 0;
    const struct team *own = &teams[player_team];
    struct area side, inside, line;

    if (page_context == 10) {
        event_continue(&area, "Continue", 1);
    }
    if (count < 2 || is_before_first_race(area)) {
        return;
    }
    side = cut_right(&area, 300);
    cut_right(&area, 20);
    area.h = area.h > 13 * 46 + 44 ? 13 * 46 + 44 : area.h;
    teams_table(area);
    for (i = 0; i < count; i++) {
        place = order[i] == player_team ? i : place;
    }
    side = cut_top(&side, 372);
    fill_round(side, 10, theme.panel);
    fill_round(area_of(side.x, side.y, side.w, 5), 2.5f, team_colour(player_team));
    inside = inset(side, 20, 20);
    line = cut_top(&inside, 56);
    draw_logo(player_team, cut_left(&line, 56));
    cut_left(&line, 14);
    text_in(cut_top(&line, 32), FONT_NARROW_BOLD, 24, theme.text, ALIGN_LEFT, team_text(player_team));
    text_in(line, FONT_BODY, 14, theme.soft, ALIGN_LEFT, form("%s last year", ordinal(own->last_position + 1)));
    cut_top(&inside, 16);
    line = cut_top(&inside, 56);
    ui_stat(column(line, 0, 2, 10), "Position", ordinal(own->position + 1), NULL, 0);
    ui_stat(column(line, 1, 2, 10), "Points", grouped(own->points), NULL, 0);
    line = cut_top(&inside, 56);
    ui_stat(column(line, 0, 3, 10), "Wins", grouped(own->season_wins), NULL, 0);
    ui_stat(column(line, 1, 3, 10), "2nd", grouped(own->season_seconds), NULL, 0);
    ui_stat(column(line, 2, 3, 10), "3rd", grouped(own->season_thirds), NULL, 0);
    cut_top(&inside, 6);
    fill(cut_top(&inside, 1), theme.line);
    cut_top(&inside, 12);
    if (place > 0) {
        int ahead = order[place - 1];

        gap_to(cut_top(&inside, 26), "Behind", team_text(ahead), teams[ahead].points - own->points);
    }
    if (place + 1 < count) {
        int behind = order[place + 1];

        gap_to(cut_top(&inside, 26), "Ahead of", team_text(behind), own->points - teams[behind].points);
    }
    ui_pair(cut_top(&inside, 26), "Races to go", form("%d", rules.races_in_season - race_index));
}

/* Points by race ------------------------------------------------------------------------------------------------------ */

static void points_by_race(struct area area)
{
    static const char *const ways[] = {"Points", "Finishing position"};
    int order[78], count = drivers_by_position(order), races = rules.races_in_season > 17 ? 17 : rules.races_in_season, i, r,
        shows_places = page_choice_1 != 0, clicked;
    struct area line, cells[21], list;
    float widths[21], height;

    if (page_context == 10) {
        event_continue(&area, "Continue", 1);
    }
    if (is_before_first_race(area)) {
        return;
    }
    line = cut_top(&area, 36);
    clicked = ui_segments(cut_left(&line, 300), ways, 2, shows_places);
    if (clicked >= 0 && clicked != shows_places) {
        stage_press(2);
    }
    text_in(line, FONT_BODY, 13, theme.soft, ALIGN_RIGHT, "R: did not finish");
    cut_top(&area, 14);
    fill_round(area, 10, theme.panel);
    area = inset(area, 14, 10);
    widths[0] = 34;
    widths[1] = 0;
    for (r = 0; r < races; r++) {
        widths[2 + r] = 36;
    }
    widths[2 + races] = 48;
    line = cut_top(&area, 44);
    height = area.h / (count > 0 ? count : 1);
    height = height < 30 ? 30 : height > 36 ? 36 : height;
    cut_right(&line, scroll_bar(area, count * height));
    ui_columns(inset(line, 10, 0), widths, races + 3, 4, cells);
    text_in(cells[1], FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_LEFT, "Driver");
    for (r = 0; r < races; r++) {
        const struct track *track = &tracks[rules.season_tracks[r]];

        ui_press(cells[2 + r]);
        ui_tip(form("%s, %s", trimmed(track->name), country_text(track->country)));
        draw_flag_of(track->country, cells[2 + r].x + 7, cells[2 + r].y + 5, 14);
        number_in(cut_bottom(&cells[2 + r], 20), FONT_BODY_MEDIUM, 12, r == race_index - 1 ? theme.text : theme.faint, ALIGN_CENTRE,
                  form("%d", r + 1));
    }
    text_in(cells[2 + races], FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_RIGHT, "Points");
    list = ui_scroll(area, count * height);
    for (i = 0; i < count; i++) {
        const struct driver *driver = &drivers[order[i]];

        line = row_of(list, i, height, 0);
        if (!ui_in_sight(line)) {
            continue;
        }
        ui_row(line, i, is_player(driver->team), 0);
        ui_columns(inset(line, 10, 0), widths, races + 3, 4, cells);
        place_number(cells[0], driver->position, i > 0 && drivers[order[i - 1]].position == driver->position);
        text_in(cells[1], FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, driver_text(order[i]));
        for (r = 0; r < races && r < race_index; r++) {
            int place = driver->result[r], points = driver->race_points[r], is_out = place == 0xff;
            struct area box = inset(cells[2 + r], 2, 3);
            colour of = points > 0 ? place < 3 ? medal(place) : theme.accent : 0;

            if (of != 0 && !is_out) {
                fill_round(box, 4, fade(of, place < 3 ? 0.9f : 0.35f));
            }
            number_in(box, points > 0 ? FONT_BODY_BOLD : FONT_BODY, 13.5f,
                      is_out ? fade(theme.bad, 0.8f) : points > 0 ? place < 3 ? 0xFF1A1B1F : theme.text : theme.faint, ALIGN_CENTRE,
                      is_out ? "R" : form("%d", shows_places ? place + 1 : points));
        }
        number_in(cells[2 + races], FONT_NARROW_BOLD, 19, theme.text, ALIGN_RIGHT, form("%d", driver->season_points));
    }
    ui_scroll_end();
}

/* The last race -------------------------------------------------------------------------------------------------------- */

static int last_track(void)
{
    int track = race_index > 0 && race_index <= 17 ? rules.season_tracks[race_index - 1] : raced_track;

    return track >= 0 && track < 20 ? track : 0;
}

static int count_results(void)
{
    int count = 0;

    while (count < 26 && race_results[count].team >= 0 && race_results[count].team < PLAYED_TEAMS && race_results[count].driver >= 0
           && race_results[count].driver < 78) {
        count++;
    }
    return count > 0 && race_results[0].laps > 0 ? count : 0;
}

static long time_of(int row)
{
    const short *time = race_results[row].time;

    return ((time[HOURS] * 60L + time[MINUTES]) * 60 + time[SECONDS]) * 1000 + time[FRACTION];
}

static const char *race_time(int row)
{
    const short *time = race_results[row].time;

    return form("%d:%02d:%02d.%03d", time[HOURS], time[MINUTES], time[SECONDS], time[FRACTION]);
}

/* The reason is known only on the evening of the race, while the game still has its cars. */
static const char *why_out(int row)
{
    int i;

    if (cars != NULL && page_context == 10) {
        for (i = 0; i < 39; i++) {
            if (cars[i].driver == race_results[row].driver && (cars[i].state == CAR_OUT || car_incident[i] != 0)) {
                char text[200] = "";

                if (car_incident[i] == 0x11) {
                    return "Set-up"; /* a whole sentence in the original */
                }
                retirement_reason(car_incident[i], text);
                return trimmed(text);
            }
        }
    }
    return NULL;
}

static const char *gap_text(int row)
{
    int laps = race_results[0].laps - race_results[row].laps;
    long gap;

    if (row == 0) {
        return race_time(0);
    }
    if (laps > 0) {
        return form("%d lap%s behind", laps, laps == 1 ? "" : "s");
    }
    if (driver_incidents[row] != 0) {
        return "Retired";
    }
    gap = time_of(row) - time_of(0);
    return gap >= 60000 ? form("+%ld:%02ld.%03ld", gap / 60000, gap / 1000 % 60, gap % 1000) : form("+%ld.%03ld", gap / 1000, gap % 1000);
}

static void result_row(struct area line, int row)
{
    static const float widths[] = {30, 0, 88, 102, 32, 28};
    const struct race_result *result = &race_results[row];
    const struct driver *driver = &drivers[result->driver];
    const char *reason = why_out(row);
    struct area cells[6];

    ui_row(line, row, is_player(result->team), 0);
    ui_columns(inset(line, 10, 0), widths, 6, 9, cells);
    place_number(cells[0], row, 0);
    draw_flag_of(driver->country, cells[1].x, cells[1].y + cells[1].h / 2 - 7, 14);
    cut_left(&cells[1], 30);
    text_in(cells[1], FONT_BODY_BOLD, 14.5f, reason != NULL ? theme.soft : theme.text, ALIGN_LEFT, driver_text(result->driver));
    team_cell(cells[2], result->team);
    number_in(cells[3], FONT_BODY_MEDIUM, 14, reason != NULL ? theme.warn : theme.text, ALIGN_RIGHT, reason != NULL ? reason : gap_text(row));
    number_in(cells[4], FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, form("%d", result->laps));
    if (driver->latest_points > 0 && driver->latest_position == row) {
        number_in(cells[5], FONT_BODY_BOLD, 14, theme.good, ALIGN_RIGHT, form("+%d", driver->latest_points));
    }
}

static void race_results_page(struct area area)
{
    static const float widths[] = {30, 0, 88, 102, 32, 28};
    static const char *const names[] = {"", "Driver", "Team", "Time", "Laps", "Pts"};
    const struct track *track = &tracks[last_track()];
    int count = count_results(), half = (count + 1) / 2, side, i;
    struct area line;

    if (page_context == 10) {
        event_continue(&area, "Continue", 1);
    }
    if (count == 0) {
        ui_empty(area, ICON_FLAG, "No race yet", "The result of the last Grand Prix is shown here.");
        return;
    }
    line = cut_top(&area, 40);
    draw_flag_of(track->country, line.x, line.y + 9, 22);
    cut_left(&line, 48);
    cut_left(&line, text_in(line, FONT_NARROW_BOLD, 26, theme.text, ALIGN_LEFT, trimmed(track->name)) + 14);
    text_in(line, FONT_BODY, 14.5f, theme.soft, ALIGN_LEFT,
            form("%s, %d laps. %s wins in %s.", country_text(track->country), race_results[0].laps, driver_text(race_results[0].driver),
                 race_time(0)));
    cut_top(&area, 12);
    area.h = area.h > half * 40.0f + 44 ? half * 40.0f + 44 : area.h;
    for (side = 0; side < 2; side++) {
        struct area card = column(area, side, 2, 16);
        float height;

        fill_round(card, 10, theme.panel);
        card = inset(card, 12, 10);
        heads(inset(cut_top(&card, 24), 10, 0), widths, 6, 9, names, 0x38);
        height = card.h / half;
        for (i = side * half; i < (side + 1) * half && i < count; i++) {
            result_row(row_of(card, i - side * half, height, 0), i);
        }
    }
}

/* The evening after a race ------------------------------------------------------------------------------------------------ */

static void photo_behind(const char *name)
{
    struct area whole = area_of(0, 0, ui.width, ui.height);

    draw_image(art_picture(name), whole, 0, 1);
    fill(whole, fade(theme.back, 0.45f));
    fill_gradient_across(area_of(0, 0, ui.width * 0.75f, ui.height), fade(theme.back, 0.9f), fade(theme.back, 0));
    fill_gradient(area_of(0, ui.height * 0.45f, ui.width, ui.height * 0.55f), fade(theme.back, 0), theme.back);
}

static struct area evening(const char *photo, const char *label, const char *title, int control)
{
    struct area area = area_of(0, 0, ui.width, ui.height), head;

    fill(area, theme.back);
    photo_behind(photo);
    area = inset(area, 64, 40);
    event_continue(&area, "Continue", control);
    head = cut_top(&area, 92);
    fill(area_of(head.x, head.y + 6, 4, 74), theme.accent);
    cut_left(&head, 22);
    ui_label(cut_top(&head, 22), label);
    text_in(cut_top(&head, 62), FONT_DISPLAY, 54, theme.text, ALIGN_LEFT, title);
    return area;
}

static void result_first(struct area area)
{
    const struct track *track = &tracks[last_track()];
    int count = count_results(), i, shown = 0;
    struct area line, list;

    (void)area;
    area = evening("im0012_2.pcx", form("%s, %d", trimmed(track->name), current_year), "Chequered flag", 1);
    if (count == 0) {
        return;
    }
    cut_top(&area, 24);
    line = cut_top(&area, 150);
    draw_portrait(race_results[0].driver, cut_left(&line, 150), 10);
    cut_left(&line, 26);
    ui_label(cut_top(&line, 26), "The winner");
    text_in(cut_top(&line, 58), FONT_DISPLAY, 50, GOLD, ALIGN_LEFT, driver_text(race_results[0].driver));
    text_in(cut_top(&line, 30), FONT_BODY_MEDIUM, 19, theme.text, ALIGN_LEFT, team_text(race_results[0].team));
    text_in(cut_top(&line, 26), FONT_BODY, 15.5f, theme.soft, ALIGN_LEFT,
            count > 1 && race_results[1].laps == race_results[0].laps
                ? form("%s, %s ahead of %s", race_time(0), gap_text(1) + 1, driver_text(race_results[1].driver)) : race_time(0));
    cut_top(&area, 34);
    ui_label(cut_top(&area, 26), "Your drivers");
    list = area;
    list.w = list.w > 640 ? 640 : list.w;
    for (i = 0; i < count; i++) {
        struct area card;
        const char *reason;

        if (race_results[i].team != player_team || shown == 3) {
            continue;
        }
        card = row_of(list, shown++, 78, 10);
        fill_round(card, 10, fade(theme.panel, 0.92f));
        card = inset(card, 11, 11);
        draw_portrait(race_results[i].driver, cut_left(&card, 56), 6);
        cut_left(&card, 16);
        number_in(cut_right(&card, 96), FONT_DISPLAY, 36, medal(i), ALIGN_RIGHT, ordinal(i + 1));
        card = centred(card, card.w, 46);
        text_in(cut_top(&card, 25), FONT_BODY_BOLD, 17, theme.text, ALIGN_LEFT, driver_text(race_results[i].driver));
        reason = why_out(i);
        text_in(card, FONT_BODY, 14, reason != NULL ? theme.warn : theme.soft, ALIGN_LEFT,
                reason != NULL ? form("Out after %d laps: %s", race_results[i].laps, reason) : i == 0 ? "Won the race" : gap_text(i));
    }
    if (shown == 0) {
        text_in(cut_top(&list, 26), FONT_BODY, 16, theme.soft, ALIGN_LEFT, "None of your cars took part.");
    }
}

/* Three steps; the middle one belongs to the winner. */
static void podium(const char *photo, const char *title, int shows_teams)
{
    static const int order[] = {1, 0, 2};
    static const float heights[] = {168, 220, 128};
    struct area area = evening(photo, form("%s, %d", trimmed(tracks[last_track()].name), current_year), title, 1);
    int i, count = count_results();
    float width = 270, x = area.x + area.w / 2 - 1.5f * width;

    for (i = 0; i < 3; i++) {
        int row = order[i], team, driver;
        struct area step = area_of(x + i * width, area.y + area.h - heights[i], width - 6, heights[i]), top;

        if (row >= count) {
            continue;
        }
        team = race_results[row].team;
        driver = race_results[row].driver;
        fill_gradient(step, fade(is_player(team) ? blend(theme.panel, theme.accent, 0.55f) : theme.raised, 0.97f), fade(theme.panel, 0.9f));
        fill(area_of(step.x, step.y, step.w, 4), medal(row));
        top = area_of(step.x + step.w / 2 - 60, step.y - 132, 120, 120);
        if (shows_teams) {
            draw_logo(team, top);
        } else {
            draw_portrait(driver, top, 10);
        }
        cut_top(&step, 14);
        text_in(cut_top(&step, 30), FONT_NARROW_BOLD, 25, theme.text, ALIGN_CENTRE, shows_teams ? team_text(team) : driver_text(driver));
        text_in(cut_top(&step, 22), FONT_BODY, 14.5f, theme.soft, ALIGN_CENTRE, shows_teams ? driver_text(driver) : team_text(team));
        text_in(cut_bottom(&step, 62), FONT_DISPLAY, 46, medal(row), ALIGN_CENTRE, ordinal(row + 1));
    }
}

static void drivers_podium(struct area area)
{
    (void)area;
    podium("awinner2.pcx", "The podium", 0);
}

static void teams_podium(struct area area)
{
    (void)area;
    podium("awinner.pcx", "The winning teams", 1);
}

const struct screen result_screens[] = {
    {draw_drivers_championship_page, SCREEN_PAGE, drivers_standings, "Drivers' championship", 14},
    {draw_constructors_championship_page, SCREEN_PAGE, teams_standings, "Constructors' championship", 15},
    {draw_drivers_points_page, SCREEN_PAGE, points_by_race, "Points by race", 16},
    {draw_race_results_page, SCREEN_PAGE, race_results_page, "Race result", 18},
    {draw_retirements_page, SCREEN_EVENT, race_results_page, "Race result", 0},
    {draw_results_roll_page, SCREEN_WHOLE, result_first, "Chequered flag", 0},
    {draw_drivers_podium_page, SCREEN_WHOLE, drivers_podium, "Drivers on the podium", 0},
    {draw_teams_podium_page, SCREEN_WHOLE, teams_podium, "Teams on the podium", 0},
    {0}};
