/* The desk: what the season looks like today and what needs a decision. */
#include "art.h"
#include "game.h"
#include "stage.h"
#include "trackmap.h"

void draw_main_page();

static void open_place(int icon)
{
    icon_bar_choice(icon);
}

static int card_link(struct area corner, const char *label)
{
    float width = text_wide(FONT_BODY_BOLD, 13, label) + 24;
    struct area area = cut_right(&corner, width);

    if (ui_press(area)) {
        return 1;
    }
    text_in(area, FONT_BODY_BOLD, 13, ui_is_hot() ? theme.text : theme.soft, ALIGN_LEFT, label);
    draw_icon_in(ICON_CHEVRON_RIGHT, cut_right(&area, 18), 14, ui_is_hot() ? theme.text : theme.soft);
    return 0;
}

/* The next race ----------------------------------------------------------------------------------------------------- */

static int race_track(void)
{
    return rules.season_tracks[race_index < 17 ? race_index : 16];
}

static void next_race(struct area area)
{
    struct area inside, map;
    const struct track *track = &current_track;

    fill_round(area, 10, theme.panel);
    clip_push(area);
    draw_image(art_picture("main10.pcx"), area, 10, 0.34f);
    fill_gradient_across(area_of(area.x + 10, area.y, area.w * 0.75f, area.h), theme.panel, fade(theme.panel, 0));
    fill_round(area_of(area.x, area.y, 20, area.h), 10, theme.panel);
    clip_pop();
    inside = inset(area, 24, 20);
    map = cut_right(&inside, inside.w * 0.42f);
    draw_circuit(race_track(), inset(map, 4, 2), 9);
    ui_label(cut_top(&inside, 18), form("Next race \xB7 Round %d of %d", race_index + 1, rules.races_in_season));
    cut_top(&inside, 6);
    text_in(cut_top(&inside, 46), FONT_DISPLAY, 42, theme.text, ALIGN_LEFT, trimmed(track->name));
    cut_top(&inside, 4);
    map = cut_top(&inside, 24);
    draw_flag_of(track->country, map.x, map.y + 3, 18);
    cut_left(&map, 36);
    text_in(map, FONT_BODY_MEDIUM, 15, theme.soft, ALIGN_LEFT, form("%s \xB7 %d laps", country_text(track->country), track->laps));
    inside = cut_bottom(&inside, 46);
    ui_label(cut_top(&inside, 18), "Lap record");
    text_in(inside, FONT_NARROW_BOLD, 19, theme.text, ALIGN_LEFT,
            track->lap_record_minutes == 9999 ? "Not set yet" : form("%s  %s", lap_text(track->lap_record_minutes, track->lap_record_seconds, track->lap_record_fraction),
                 trimmed(track->lap_record_driver)));
}

/* What to do -------------------------------------------------------------------------------------------------------- */

struct task {
    enum ui_icon icon;
    colour of;
    const char *title, *text;
    int page;
};

static void add_task(struct task *tasks, int *count, enum ui_icon icon, colour of, const char *title, const char *text, int page)
{
    if (*count < 12) {
        struct task *task = &tasks[(*count)++];

        task->icon = icon;
        task->of = of;
        task->title = title;
        task->text = text;
        task->page = page;
    }
}

static int find_tasks(struct task *tasks)
{
    const struct team *team = &teams[player_team];
    static const struct {
        int page;
        const char *what;
    } staff[] = {{8, "chief designer"}, {9, "chief engineer"}, {10, "chief mechanic"}, {11, "commercial manager"}};
    int chief[4], count = 0, i, time = 0;

    if (team->engine_seasons == 4) {
        add_task(tasks, &count, ICON_TRIANGLE_ALERT, theme.bad, "No engine contract", "You cannot race without one", 37);
    }
    if (team->tyre_supplier == 5) {
        add_task(tasks, &count, ICON_TRIANGLE_ALERT, theme.bad, "No tyre contract", "You cannot race without one", 38);
    }
    if (team->parts_supplier == 5) {
        add_task(tasks, &count, ICON_TRIANGLE_ALERT, theme.bad, "No spare parts contract", "You cannot race without one", 39);
    }
    if (team->fuel_supplier == 5) {
        add_task(tasks, &count, ICON_TRIANGLE_ALERT, theme.bad, "No fuel contract", "You cannot race without one", 40);
    }
    for (i = 0; i < 2; i++) {
        int driver = season_driver(player_team, i);

        if (driver < 0) {
            add_task(tasks, &count, ICON_USER_PLUS, theme.bad, form("Seat %d is empty", i + 1), "Sign a race driver", 12);
        } else if (drivers[driver].absence_races != 0) {
            add_task(tasks, &count, ICON_HEART_PULSE, theme.warn, form("%s cannot race", driver_text(driver)),
                     "Injured or ill", 13);
        }
    }
    for (i = 0; i < 4; i++) {
        chief[i] = chief_of(i, player_team);
        if (chief[i] < 0) {
            add_task(tasks, &count, ICON_USER_PLUS, theme.warn, form("No %s", staff[i].what), "The department has no head",
                     staff[i].page);
        }
    }
    for (i = 0; i < 26; i++) {
        time += team->sponsor_time[i][0];
    }
    if (chief[3] >= 0 && time + team->merchandising_time < 100) {
        add_task(tasks, &count, ICON_HANDSHAKE, theme.info, "Sponsor hunt is idle",
                 form("%d%% of the time is unused", 100 - time - team->merchandising_time), 23);
    }
    if (mail_count[player_team] > 0) {
        add_task(tasks, &count, ICON_MAIL, theme.info,
                 form("%d message%s", mail_count[player_team], mail_count[player_team] == 1 ? "" : "s"), "In your inbox", 36);
    }
    if (team->tests_today == 0) {
        add_task(tasks, &count, ICON_TIMER, theme.soft, "Testing is possible", "Up to two tests before the race", 28);
    }
    return count;
}

static void to_do(struct area area)
{
    struct task tasks[12];
    int count = find_tasks(tasks), i;
    struct area inside = ui_card(area, "To do"), list;

    if (count == 0) {
        ui_empty(inside, ICON_CIRCLE_CHECK, "All done", "Nothing is waiting for you.");
        return;
    }
    list = ui_scroll(inside, count * 58.0f);
    for (i = 0; i < count; i++) {
        struct area line = row_of(list, i, 52, 6);

        if (ui_press(line)) {
            stage_call(open_place, tasks[i].page);
        }
        fill_round(line, 8, ui_is_hot() ? theme.hover : theme.raised);
        draw_icon_in(tasks[i].icon, cut_left(&line, 48), 20, tasks[i].of);
        draw_icon_in(ICON_CHEVRON_RIGHT, cut_right(&line, 34), 16, theme.faint);
        line = inset(line, 0, 7);
        text_in(cut_top(&line, 20), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, tasks[i].title);
        text_in(line, FONT_BODY, 13, theme.soft, ALIGN_LEFT, tasks[i].text);
    }
    ui_scroll_end();
}

/* Tables ------------------------------------------------------------------------------------------------------------ */

static void standings(struct area area)
{
    static const char *const which[] = {"Constructors", "Drivers"};
    static int shown;
    struct area corner, inside = ui_card_with(area, "Championship", &corner);
    int order[78], count, i, rows = (int)(inside.h / 30), first = 0, clicked;

    clicked = ui_segments(centred(cut_right(&corner, 206), 206, 30), which, 2, shown);
    if (clicked >= 0) {
        shown = clicked;
    }
    count = shown == 0 ? teams_by_position(order) : drivers_by_position(order);
    for (i = 0; i < count; i++) { /* the player's own line is always there */
        if ((shown == 0 ? order[i] : drivers[order[i]].team) == player_team && i >= rows && first == 0) {
            first = i - rows + 1;
        }
    }
    for (i = 0; i < rows && i < count; i++) {
        int place = first > 0 && i >= rows / 2 ? first + i : i, of = order[place];
        int team = shown == 0 ? of : drivers[of].team;
        struct area line = area_of(inside.x, inside.y + i * 30, inside.w, 28);

        ui_row(line, i, team == player_team, 0);
        number_in(cut_left(&line, 34), FONT_BODY_BOLD, 14, theme.soft, ALIGN_CENTRE, grouped(place + 1));
        fill_round(centred(cut_left(&line, 12), 4, 16), 2, team_colour(team));
        number_in(cut_right(&line, 48), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_CENTRE,
                  grouped(shown == 0 ? teams[of].points : drivers[of].season_points));
        text_in(line, FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT, shown == 0 ? team_text(of) : driver_text(of));
    }
    if (count == 0) {
        ui_empty(inside, ICON_TROPHY, "No results yet", NULL);
    }
}

static void line_up(struct area area)
{
    struct area corner, inside = ui_card_with(area, "Drivers", &corner);
    int i;

    if (card_link(corner, "All drivers")) {
        stage_call(open_place, 12);
    }
    for (i = 0; i < 2; i++) {
        struct area seat = column(inside, i, 2, 14), face;
        int driver = season_driver(player_team, i);

        fill_round(seat, 8, theme.raised);
        if (driver < 0) {
            if (ui_button(centred(seat, 150, 40), BUTTON_PLAIN, ICON_USER_PLUS, "Sign a driver")) {
                stage_call(open_place, 12);
            }
            continue;
        }
        face = cut_left(&seat, seat.h * 0.76f);
        draw_portrait(driver, face, 8);
        seat = inset(seat, 14, 12);
        draw_flag_of(drivers[driver].country, seat.x, seat.y, 14);
        text_in(area_of(seat.x + 28, seat.y, seat.w - 28, 14), FONT_NARROW_BOLD, 15, theme.accent, ALIGN_RIGHT,
                form("#%d", teams[player_team].car_number[i]));
        cut_top(&seat, 20);
        text_in(cut_top(&seat, 24), FONT_NARROW_BOLD, 19, theme.text, ALIGN_LEFT, driver_text(driver));
        cut_top(&seat, 4);
        ui_pair(cut_top(&seat, 21), "Championship", race_index == 0 ? "-" : ordinal(drivers[driver].position + 1));
        ui_pair(cut_top(&seat, 21), "Points", grouped(drivers[driver].season_points));
        ui_label(cut_left(&seat, seat.w * 0.45f), "Morale");
        ui_rating(centred(seat, seat.w, 8), drivers[driver].morale + 1, 5);
    }
}

static void money_card(struct area area)
{
    const struct team *team = &teams[player_team];
    struct area corner, inside = ui_card_with(area, "Money", &corner), line, left;
    int change = (int)team->cash - team->cash_last_race;

    if (card_link(corner, "Accounts")) {
        stage_call(open_place, 30);
    }
    left = cut_left(&inside, inside.w * 0.5f);
    text_in(cut_top(&left, 38), FONT_NARROW_BOLD, 32, (int)team->cash < 0 ? theme.bad : theme.text, ALIGN_LEFT,
            money((int)team->cash));
    if (change != 0) {
        line = cut_top(&left, 22);
        draw_icon_in(change < 0 ? ICON_TRENDING_DOWN : ICON_TRENDING_UP, cut_left(&line, 22), 16,
                     change < 0 ? theme.bad : theme.good);
        text_in(line, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, form("%s since the last race", short_money(change)));
    } else {
        text_in(cut_top(&left, 22), FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, "Unchanged since the last race");
    }
    cut_left(&inside, 16);
    ui_pair(cut_top(&inside, 28), "Sponsors signed", short_money(team->sponsor_income));
    ui_pair(cut_top(&inside, 28), "Bank loan", team->loan ? short_money(team->loan_remaining) : "None");
}

static void home(struct area area)
{
    struct area left = cut_left(&area, area.w * 0.62f), top, right = area;
    float tall;

    cut_left(&right, 20);
    tall = left.h - 196 - 132 - 40;
    top = cut_top(&left, tall < 230 ? 230 : tall > 460 ? 460 : tall);
    next_race(top);
    cut_top(&left, 20);
    line_up(cut_top(&left, 196 < left.h ? 196 : left.h));
    cut_top(&left, 20);
    if (left.h > 90) {
        money_card(cut_top(&left, left.h > 160 ? 160 : left.h));
    }
    to_do(cut_top(&right, right.h * 0.45f));
    cut_top(&right, 20);
    standings(right);
}

const struct screen home_screens[] = {{draw_main_page, SCREEN_PAGE, home, "Headquarters", -1}, {0}};
