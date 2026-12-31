/* The calendar of the season, the rules, and which news come after a race. */
#include "../art.h"
#include "../desk.h"
#include "../game.h"
#include "../stage.h"
#include "../trackmap.h"

#define MOST_RACES 17
#define COMPONENTS 19
#define AIDS 9

extern unsigned char race_days[], race_months[], part_count[];
extern unsigned char *component_names[], *research_line_names[];

unsigned char *part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
int newest_part(int team, int component);
void draw_diary_page(), draw_rules_page(), draw_race_news_options_panel();

/* The season -------------------------------------------------------------------------------------------------------- */

static int track_of(int race)
{
    int track = race >= 0 && race < MOST_RACES ? rules.season_tracks[race] : 0;

    return track >= 0 && track < 20 ? track : 0;
}

static const char *date_of(int race)
{
    static const char *const months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

    race = race >= 0 && race < MOST_RACES ? race : 0;
    return form("%d %s", race_days[race], months[race_months[race] % 12]);
}

static const char *record_text(int minutes, int seconds, int thousandths, const char *who)
{
    return minutes == 9999 ? "Not set yet" : form("%s  %s", lap_text(minutes, seconds, thousandths), trimmed(who));
}

static int season_row(struct area line, int race, int is_chosen, const float *widths, int columns)
{
    const struct track *track = &tracks[track_of(race)];
    int is_over = race < race_index, is_next = race == race_index, clicked = ui_row(line, race, is_chosen, 1);
    struct area cell[5];

    ui_columns(inset(line, 12, 0), widths, columns, 14, cell);
    number_in(cell[0], FONT_NARROW_BOLD, 17, is_next ? theme.accent : theme.soft, ALIGN_RIGHT, grouped(race + 1));
    number_in(cell[1], FONT_BODY, 14, theme.soft, ALIGN_LEFT, date_of(race));
    draw_flag_of(track->country, cell[2].x, cell[2].y + (cell[2].h - 16) / 2, 16);
    cut_left(&cell[2], 36);
    text_in(cell[2], FONT_BODY_BOLD, 15, is_over ? theme.soft : theme.text, ALIGN_LEFT, trimmed(track->name));
    if (is_over) {
        text_in(cell[3], FONT_BODY_MEDIUM, 14, theme.text, ALIGN_LEFT, trimmed(track->last_winner));
        if (columns > 4) {
            text_in(cell[4], FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, trimmed(track->last_winning_team));
        }
    } else if (is_next) {
        ui_chip(cell[3].x, cell[3].y + (cell[3].h - 22) / 2, "Next race", theme.accent);
    }
    return clicked;
}

static void diary(struct area area)
{
    static int chosen = -1, chosen_at = -1;
    const float widths[] = {26, 62, 0, area.w > 1000 ? 170.0f : 150.0f, 130};
    static const char *const heads[] = {"", "Date", "Circuit", "Winner", "Team"};
    int races = rules.races_in_season < MOST_RACES ? rules.races_in_season : MOST_RACES, columns = area.w > 1000 ? 5 : 4, i, race;
    struct area left = cut_left(&area, area.w * 0.6f), inside, head, cell[5], map;
    const struct track *track;
    float high;

    if (chosen_at != race_index || chosen >= races) { /* a new race, a new look at the season */
        chosen = -1;
        chosen_at = race_index;
    }
    race = chosen >= 0 ? chosen : race_index < races ? race_index : races > 0 ? races - 1 : 0;
    track = &tracks[track_of(race)];

    inside = left;
    fill_round(inside, 10, theme.panel);
    inside = inset(inside, 14, 14);
    high = (inside.h - 26) / (races > 0 ? races : 1);
    high = high > 44 ? 44 : high < 32 ? 32 : high;
    head = inset(cut_top(&inside, 24), 12, 0);
    if (inside.h - 2 < high * races - 0.5f) {
        cut_right(&head, 18);
    }
    ui_columns(head, widths, columns, 14, cell);
    desk_head(cell, heads, columns, "rllll");
    cut_top(&inside, 2);
    inside = ui_scroll(inside, high * races - 0.5f);
    for (i = 0; i < races; i++) {
        if (season_row(row_of(inside, i, high, 0), i, i == race, widths, columns)) {
            chosen = i;
        }
    }
    ui_scroll_end();

    cut_left(&area, 18);
    fill_round(area, 10, theme.panel);
    inside = inset(area, 24, 22);
    ui_label(cut_top(&inside, 18), form("Round %d \xB7 %s", race + 1, date_of(race)));
    text_in(cut_top(&inside, 42), FONT_DISPLAY, 36, theme.text, ALIGN_LEFT, trimmed(track->name));
    head = cut_top(&inside, 24);
    draw_flag_of(track->country, head.x, head.y + 4, 16);
    cut_left(&head, 34);
    text_in(head, FONT_BODY_MEDIUM, 14.5f, theme.soft, ALIGN_LEFT, form("%s \xB7 %d laps", country_text(track->country), track->laps));
    if (ui_button_if(stage_can(race + 2), cut_bottom(&inside, 42), BUTTON_PLAIN, ICON_INFO, "About the circuit")) {
        stage_press(race + 2);
    }
    cut_bottom(&inside, 14);
    head = cut_bottom(&inside, 4 * 27);
    ui_pair(cut_top(&head, 27), "Lap record", record_text(track->lap_record_minutes, track->lap_record_seconds, track->lap_record_fraction, track->lap_record_driver));
    ui_pair(cut_top(&head, 27), "Pole record", record_text(track->qualifying_record_minutes, track->qualifying_record_seconds,
                                                               track->qualifying_record_fraction, track->qualifying_record_driver));
    ui_pair(cut_top(&head, 27), race < race_index ? "Winner" : "Last winner", trimmed(track->last_winner)[0] && !text_is(trimmed(track->last_winner), "N /A") ? trimmed(track->last_winner) : "\x97");
    ui_pair(cut_top(&head, 27), "Rain", track->rain_likely ? "Likely" : "Unlikely");
    map = inset(inside, 6, 14);
    draw_circuit(track_of(race), map, 8);
}

/* The rules --------------------------------------------------------------------------------------------------------- */

static void rule_line(struct area line, int number, const char *name, const char *status, colour of, int is_new, int is_broken)
{
    ui_row(line, number, 0, 0);
    line = inset(line, 12, 0);
    draw_icon_in(is_broken ? ICON_TRIANGLE_ALERT : ICON_CIRCLE_CHECK, cut_left(&line, 20), 17, is_broken ? theme.bad : fade(theme.good, 0.8f));
    ui_press(area_of(line.x - 20, line.y, 20, line.h));
    ui_tip(is_broken ? "Your car breaks this rule" : "Your car keeps to this rule");
    cut_left(&line, 10);
    text_in(cut_right(&line, line.w * 0.44f), is_new ? FONT_BODY_BOLD : FONT_BODY_MEDIUM, 14, of, ALIGN_RIGHT, status);
    if (is_new) {
        float width = text_wide(FONT_BODY_MEDIUM, 14.5f, name);

        ui_chip(line.x + width + 10, line.y + (line.h - 22) / 2, "New", theme.warn);
    }
    text_in(line, FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT, name);
}

/* As draw_rules_page judges it: a part above the newest legal one, where "best owned" stands for the newest. */
static int breaks_part_rule(int component)
{
    unsigned int part = 0;

    part_name(player_team, 0, component, 0, &part);
    if ((int)part == part_count[component] - 1) {
        part = (unsigned int)newest_part(player_team, component);
    }
    return rules.newest_legal_part[component] < (int)part;
}

static void rule_book(struct area area)
{
    static const unsigned char listed[] = {0, 1, 2, 3, 4, 5, 6, 7, 11, 12, 13, 14, 15, 17};
    int parts = sizeof(listed), i, seat, is_light = 0, broken = 0;
    struct area top, inside, left;
    float high;

    for (seat = 0; seat < 3; seat++) {
        is_light |= chassis[player_team][seat].weight < rules.minimum_weight;
    }
    for (i = 0; i < parts; i++) {
        broken += breaks_part_rule(listed[i]);
    }
    for (i = 0; i < AIDS; i++) {
        broken += (chassis[player_team][0].driver_aids & rules.banned_driver_aids & 1 << i) != 0;
    }
    broken += is_light;
    top = cut_top(&area, 104);
    fill_round(top, 10, theme.panel);
    inside = inset(top, 22, 18);
    ui_stat(column(inside, 0, 3, 14), "Engine size", form("%d.%d litres", rules.engine_capacity / 10, rules.engine_capacity % 10),
            rules.changed_rules & 0x20000000 ? form("New: it was %d.%d", rules.last_engine_capacity / 10, rules.last_engine_capacity % 10) : "As before",
            0);
    ui_stat(column(inside, 1, 3, 14), "Minimum weight", form("%d kg", rules.minimum_weight),
            is_light ? "One of your cars is too light" : rules.changed_rules & 0x10000000 ? "New this year" : "Your cars are heavy enough",
            is_light ? theme.bad : 0);
    ui_stat(column(inside, 2, 3, 14), "Your car", broken == 0 ? "Legal" : form("%d rule%s broken", broken, broken == 1 ? "" : "s"),
            broken == 0 ? form("By the rules of %d", current_year) : "The FIA can fine or ban you", broken == 0 ? theme.good : theme.bad);
    cut_top(&area, 18);

    if (teams[0].scenario >= 1 && teams[0].scenario <= 5) {
        const char *text = "";

        for (i = 0; i < 7; i++) {
            const char *part = trimmed(txt((teams[0].scenario - 1) * 7 + 7 + i));

            text = part[0] ? form("%s%s%s", text, text[0] ? " " : "", part) : text;
        }
        desk_note(area, ICON_TARGET, theme.info, text);
        cut_top(&area, desk_note_height(area.w, text) + 18);
    }
    high = (area.h - 68) / parts;
    high = high > 40 ? 40 : high < 28 ? 28 : high;
    area.h = area.h > parts * high + 68 ? parts * high + 68 : area.h;
    left = cut_left(&area, area.w * 0.55f);
    cut_left(&area, 18);
    inside = ui_card(left, "Newest parts allowed");
    inside = ui_scroll(inside, parts * high - 0.5f);
    for (i = 0; i < parts; i++) {
        int part = listed[i], limit = rules.newest_legal_part[part], is_banned = limit == 0 && (part == 15 || part == 17);
        unsigned int unused;
        const char *status = is_banned ? "Banned" : part_count[part] - 1 == limit ? "Any"
                                       : trimmed((const char *)part_name(0, 0, part, limit, &unused));

        rule_line(row_of(inside, i, high, 0), i, trimmed((const char *)component_names[part]), status,
                  is_banned ? theme.bad : part_count[part] - 1 == limit ? theme.soft : theme.text,
                  (rules.changed_rules & 1 << (part + 9)) != 0, breaks_part_rule(part));
    }
    ui_scroll_end();
    area.h = area.h > AIDS * high + 68 ? AIDS * high + 68 : area.h;
    inside = ui_card(area, "Driver aids");
    inside = ui_scroll(inside, AIDS * high - 0.5f);
    for (i = 0; i < AIDS; i++) {
        int is_banned = (rules.banned_driver_aids & 1 << i) != 0;

        rule_line(row_of(inside, i, high, 0), i, trimmed((const char *)research_line_names[i]), is_banned ? "Banned" : "Allowed",
                  is_banned ? theme.soft : theme.good, (rules.changed_rules & 1 << i) != 0,
                  is_banned && (chassis[player_team][0].driver_aids & 1 << i) != 0);
    }
    ui_scroll_end();
}

/* After a race ------------------------------------------------------------------------------------------------------ */

static void news_choice(struct area area)
{
    static const char *const names[] = {"News", "Letters", "Drivers' championship", "Constructors' championship"};
    struct area inside = ui_modal(460, 348, "After each race, show");
    int i;

    (void)area;
    desk_foot(&inside, 0, "Done", -1, ICON_NONE, NULL);
    for (i = 0; i < 4; i++) {
        if (ui_switch(row_of(inside, i, 44, 0), names[i], (settings.game_options >> (i + 4) & 1) != 0)) {
            stage_press(i + 1);
        }
    }
}

const struct screen office_screens[] = {
    {draw_diary_page, SCREEN_EITHER, diary, "Season", 35},
    {draw_rules_page, SCREEN_EITHER, rule_book, "Rules", 34},
    {draw_race_news_options_panel, SCREEN_PANEL, news_choice},
    {0},
};
