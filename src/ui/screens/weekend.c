/* The way to a race and back: what is played, who travels, the lights, the garage and the grid. */
#include <stdlib.h>

#include "art.h"
#include "event.h"
#include "game.h"
#include "race_parts.h"
#include "result.h"
#include "stage.h"
#include "trackmap.h"
#include "transport.h"

#define CARS 39
#define NO_TIME 9999
#define NO_STOP 0xff
#define VK_RETURN 0x0D
#define VK_ESCAPE 0x1B

extern struct track current_track, session_track;
extern char weather_now, session_started;
extern int page_choice_3, start_lights_lit, live_results_context, chosen_repair;
extern unsigned char damaged_components[];
extern int repair_times[];
extern unsigned char *component_names[];
extern unsigned char car_incident[];
extern int race_starts_itself; /* race.c */
extern unsigned char event_index;
extern unsigned char *component_names[], *research_line_names[];
unsigned char *part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
int cost_of_transport(int team);
int hospitality_cost(int team);
int car_number(int car);
int tyre_name_string(int compound);
int compound_for_weather(void);
int laps_to_next_stop(int car);
void retirement_reason(int incident, int text);
struct finisher slowest_allowed_time(void);

void draw_race_announcement_page(), draw_fia_notice_page(), draw_lap_times_page(), draw_banned_teams_page(), draw_transport_page(), draw_start_lights_page(),
    draw_live_results_page(), draw_race_list_page(), draw_session_times_page(), draw_qualifying_times_page(),
    draw_failed_to_qualify_page(), draw_pit_stops_page(), draw_pit_repair_panel(), draw_driver_orders_panel(),
    draw_weather_report_panel(), draw_scrutineering_page();

/* Parts these pages share ------------------------------------------------------------------------------------------- */

static struct area over_photo(const char *photo, float share)
{
    struct area area = area_of(0, 0, ui.width, ui.height);

    fill(area, theme.back);
    draw_image(art_mood(photo), area, 0, share);
    return inset(area, 56, 0);
}

static struct area page_head(struct area *area, int country, const char *title, const char *text)
{
    struct area head = cut_top(area, 116);

    draw_flag_of(country, head.x, 44, 40);
    text_at(head.x + 92, 34, FONT_DISPLAY, 40, theme.text, title);
    text_at(head.x + 92, 78, FONT_BODY, 16, theme.soft, text);
    return head;
}

/* The buttons at the end. back is 0 for a page that only goes on. */
static void page_foot(struct area *area, int back, const char *back_text, int next, const char *next_text)
{
    struct area foot = cut_bottom(area, 84);

    foot = area_of(foot.x, foot.y + 18, foot.w, 46);
    if (back > 0 && stage_can(back) && (ui_button(cut_left(&foot, 180), BUTTON_PLAIN, ICON_CHEVRON_LEFT, back_text) || ui_key(VK_ESCAPE))) {
        stage_press(back);
    }
    if (ui_button_if(stage_can(next), cut_right(&foot, 240), BUTTON_MAIN, ICON_NONE, next_text) || ui_key(VK_RETURN)) {
        stage_press(next);
    }
}

static const char *finisher_time(const struct finisher *row)
{
    return row->minutes >= NO_TIME ? "\x96" : lap_text(row->minutes, row->seconds, row->fraction);
}

static int in_thousandths(const struct finisher *row)
{
    return (row->minutes * 60 + row->seconds) * 1000 + row->fraction;
}

static const char *behind(int thousandths)
{
    return thousandths >= 60000 ? form("+%s", lap_text(thousandths / 60000, thousandths / 1000 % 60, thousandths % 1000))
                                : form("+%d.%03d", thousandths / 1000, thousandths % 1000);
}

static void team_mark(struct area *line, int team)
{
    fill(centred(cut_left(line, 14), 4, line->h - 14), team_colour(team));
    cut_left(line, 6);
}

static const char *stage_name(int stage)
{
    static const char *const names[] = {"Free practice", "Qualifying", "Warm-up", "Formation lap", "Race"};

    return names[stage];
}

/* The next race ----------------------------------------------------------------------------------------------------- */

static void record(struct area area, const char *label, const char *value, const char *note)
{
    ui_label(cut_top(&area, 18), label);
    text_in(cut_top(&area, 24), FONT_BODY_BOLD, 17, theme.text, ALIGN_LEFT, value);
    text_in(cut_top(&area, 20), FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, note);
}

static void announcement(struct area area)
{
    static const char *const about[] = {"Try set-ups and tyres", "One session decides the grid", "A last check before the race",
                                        "Drive to the grid", "Watch it live"};
    struct track *track = &current_track;
    int shows_race = page_choice_1 == 0, i, is_known = track->qualifying_record_minutes > 0 && track->qualifying_record_minutes < 60;
    struct area side, card, map, line;

    area = over_photo("im0013_3.pcx", 0.22f);
    page_head(&area, track->country, form("%s Grand Prix", trimmed(track->name)),
              form("%s  \xB7  Race %d", country_text(track->country), race_index + 1));
    page_foot(&area, shows_race ? 2 : 0, "Not yet", 1, shows_race ? "Go to the race" : "Back");
    side = cut_right(&area, area.w * 0.4f);
    cut_right(&area, 20);
    card = ui_card(area, "The circuit");
    line = cut_bottom(&card, 66);
    cut_bottom(&card, 14);
    map = card;
    draw_circuit(page_choice_1 == 2 ? page_choice_2 : rules.season_tracks[race_index], inset(map, 30, 16), 12);
    record(column(line, 0, 3, 16), "Race lap record", is_known ? lap_text(track->lap_record_minutes, track->lap_record_seconds,
           track->lap_record_fraction) : "\x96", is_known ? trimmed(track->lap_record_driver) : "");
    record(column(line, 1, 3, 16), "Qualifying record", is_known ? lap_text(track->qualifying_record_minutes,
           track->qualifying_record_seconds, track->qualifying_record_fraction) : "\x96",
           is_known ? trimmed(track->qualifying_record_driver) : "");
    record(column(line, 2, 3, 16), "Last winner", trimmed(track->last_winner), trimmed(track->last_winning_team));

    if (shows_race) {
        card = ui_card(side, "What do you want to see yourself?");
        text_in(cut_top(&card, 24), FONT_BODY, 14, theme.soft, ALIGN_LEFT, "The rest is worked out without you.");
        cut_top(&card, 8);
        for (i = 0; i < 5; i++) {
            int is_on = settings.stages_to_play >> i & 1;

            line = cut_top(&card, 62);
            if (stage_can(3 + i)) {
                if (ui_switch(area_of(line.x, line.y + 4, line.w, 28), stage_name(i), is_on)) {
                    stage_press(3 + i);
                }
            } else {
                text_in(area_of(line.x, line.y + 4, line.w, 28), FONT_BODY_MEDIUM, 15, theme.soft, ALIGN_LEFT,
                        form("%s: %s", stage_name(i), is_on ? "on" : "off"));
            }
            text_at(line.x, line.y + 32, FONT_BODY, 13.5f, theme.faint, about[i]);
        }
    } else {
        card = ui_card(side, "Facts");
        ui_pair(cut_top(&card, 34), "Laps", grouped(track->laps));
        ui_pair(cut_top(&card, 34), "Country", country_text(track->country));
    }
}

static void banned(struct area area)
{
    struct area card;
    int team;

    area = over_photo("im0013_3.pcx", 0.22f);
    page_head(&area, current_track.country, "Teams left out", "These teams are banned from this race.");
    page_foot(&area, 0, NULL, 1, "Go on");
    card = ui_card(area, NULL);
    for (team = 0; team < PLAYED_TEAMS; team++) {
        if (teams[team].absent != 0) {
            struct area line = cut_top(&card, 44);

            team_mark(&line, team);
            text_in(line, FONT_BODY_BOLD, 17, theme.text, ALIGN_LEFT, team_text(team));
        }
    }
}

/* Who and what travels ---------------------------------------------------------------------------------------------- */

static void transport(struct area area)
{
    static const struct {
        const char *name, *text;
        enum ui_icon icon;
    } rows[] = {{"Designers", "Better set-up advice", ICON_PENCIL_RULER},
                {"Engineers", "Better set-up advice", ICON_COG},
                {"Mechanics", "Faster stops and repairs", ICON_WRENCH},
                {"Drivers", "The third is the test driver", ICON_USER},
                {"Cars", "A third car is the spare", ICON_CAR},
                {"Spare parts", "What broke can be replaced", ICON_PACKAGE},
                {"Hospitality", "Keeps your sponsors happy", ICON_HANDSHAKE}};
    struct transport *trip = &team_transport[page_choice_1];
    struct area card, side, line;
    int i, total = cost_of_transport(page_choice_1);

    area = over_photo("im0013_3.pcx", 0.22f);
    page_head(&area, current_track.country, "Travel plan", form("Who and what goes to %s", trimmed(current_track.name)));
    page_foot(&area, 0x17, "Not yet", 0x16, "Set off");
    side = cut_right(&area, 330);
    cut_right(&area, 20);
    card = ui_card(area, NULL);
    for (i = 0; i < 7; i++) {
        struct area row = row_of(card, i, (card.h - 6 * 6) / 7, 6), names, cost;
        int most = i == 6 ? 4 : trip->available[i], now = i == 6 ? trip->hospitality : trip->taken[i], clicked;
        int price = i == 6 ? hospitality_cost(page_choice_1) : now * (i < 4 ? trip->person_cost : i == 4 ? trip->car_cost : trip->parts_cost);
        float at = most > 0 ? (float)now / most : 0;

        if (i > 0) {
            fill(area_of(row.x, row.y - 3, row.w, 1), theme.line);
        }
        draw_icon_in(rows[i].icon, cut_left(&row, 40), 20, theme.soft);
        cut_left(&row, 8);
        names = cut_left(&row, 230);
        text_at(names.x, names.y + names.h / 2 - 19, FONT_BODY_BOLD, 16, theme.text, rows[i].name);
        text_at(names.x, names.y + names.h / 2 + 2, FONT_BODY, 13, theme.soft, rows[i].text);
        cost = cut_right(&row, 96);
        number_in(cost, FONT_BODY_MEDIUM, 15, theme.text, ALIGN_RIGHT, money(price));
        line = cut_right(&row, 170);
        clicked = ui_stepper(centred(line, 170, 34), i == 6 ? txt(600 + now) : i == 5 ? form("%d %%", now)
                             : form("%d of %d", now, most), stage_can(2 + 3 * i) && now > 0, stage_can(1 + 3 * i) && now < most);
        if (clicked != 0) {
            stage_press(clicked > 0 ? 1 + 3 * i : 2 + 3 * i);
        }
        cut_right(&row, 20);
        ui_bar(centred(row, row.w, 6), at, theme.accent);
    }
    card = ui_card(cut_top(&side, 190), "Cost of the trip");
    text_at(card.x, card.y, FONT_NARROW_BOLD, 34, theme.text, money(total));
    cut_top(&card, 50);
    ui_pair(cut_top(&card, 30), "In the bank", money(teams[page_choice_1].cash));
    ui_pair(cut_top(&card, 30), "Left after it", money(teams[page_choice_1].cash - total));
    cut_top(&side, 20);
    card = ui_card(cut_top(&side, 130), "Sponsors at this race");
    ui_pair(cut_top(&card, 30), "Your sponsors", grouped(trip->sponsors));
    ui_pair(cut_top(&card, 30), "One from this country", trip->home_sponsor ? "Yes" : "No");
}

/* The lights -------------------------------------------------------------------------------------------------------- */

static void lights(struct area area)
{
    int is_race = session_type == 5, is_test = (race_flags & 8) != 0, i;
    float size = 92, gap = 26, wide = 5 * size + 4 * gap, x, y;

    fill(area, 0xFF07080A);
    draw_image(art_mood("strtlite.pcx"), area, 0, 0.18f);
    x = area.x + (area.w - wide) / 2;
    y = area.h * 0.17f;
    fill(area_of(x - 60, y - 32, wide + 120, 8), 0xFF20242C);
    for (i = 0; i < 5; i++) {
        struct area box = area_of(x + i * (size + gap), y - 24, size, size * 2 + 26);
        int is_lit = is_race && start_lights_lit > i && start_lights_lit <= 5, lamp;

        fill_round(box, 12, 0xFF15181E);
        for (lamp = 0; lamp < 2; lamp++) {
            float cx = box.x + size / 2, cy = box.y + 14 + size * 0.42f + lamp * (size * 0.84f + 12);

            if (is_lit) {
                fill_circle(cx, cy, size * 0.48f, 0x30FF2020);
            }
            fill_circle(cx, cy, size * 0.38f, is_lit ? 0xFFFF2A2A : 0xFF2A1214);
        }
    }
    y += size * 2 + 60;
    text_in(area_of(area.x, y, area.w, 70), FONT_DISPLAY, 60, theme.text, ALIGN_CENTRE,
            is_test ? "Test" : stage_name((session_type + 4) % 5));
    text_in(area_of(area.x, y + 74, area.w, 28), FONT_BODY, 19, theme.soft, ALIGN_CENTRE,
            form("%s  \xB7  %s", trimmed(session_track.name), weather_text(weather_now)));
    if (is_race) {
        ui.wants_frame = 1;
        race_starts_itself = start_lights_lit > 5;
        text_in(area_of(area.x, y + 108, area.w, 26), FONT_BODY_MEDIUM, 16, start_lights_lit > 5 ? theme.good : theme.faint, ALIGN_CENTRE,
                start_lights_lit > 5 ? "Lights out!" : "");
    }
    if (stage_can(1) && (ui_button(area_of(area.x + area.w / 2 - 130, area.h - 116, 260, 54), BUTTON_MAIN, ICON_FLAG,
                                   is_race ? "Start the race" : "Begin") || ui_key(VK_RETURN))) {
        stage_press(1);
    }
}

/* Lists of cars ----------------------------------------------------------------------------------------------------- */

static void finisher_line(struct area line, int place, int driver, int team, const char *value, const char *note, colour ink)
{
    ui_row(line, place, is_player(team), 0);
    line = inset(line, 10, 0);
    number_in(cut_left(&line, 34), FONT_NARROW_BOLD, 17, theme.text, ALIGN_CENTRE, place > 0 ? form("%d", place) : "\x96");
    team_mark(&line, team);
    number_in(cut_right(&line, 92), FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, note);
    number_in(cut_right(&line, 96), FONT_BODY_BOLD, 14.5f, ink, ALIGN_RIGHT, value);
    text_in(cut_left(&line, line.w * 0.56f), FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, driver_text(driver));
    text_in(line, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, team_text(team));
}

/* Two columns, filled one after the other */
static struct area place_in_columns(struct area area, int index, int count)
{
    int rows = (count + 1) / 2 < 11 ? 11 : (count + 1) / 2;
    struct area half = column(area, index / rows, 2, 28);

    return row_of(half, index % rows, (half.h - (rows - 1) * 4) / rows, 4);
}

static void session_times(struct area area)
{
    int i, car, shown = 0, count = qualifying_times.count, without = 0, limit = 0;

    area = over_photo("im0013_3.pcx", 0.16f);
    page_head(&area, session_track.country, "Qualifying", form("%s  \xB7  %s", trimmed(session_track.name), weather_text(weather_now)));
    page_foot(&area, 0, NULL, 1, stage_can(1) ? "Go on" : "Please wait");
    if (count > 0) {
        struct finisher slowest = slowest_allowed_time();

        limit = in_thousandths(&slowest);
        text_in(cut_bottom(&area, 28), FONT_BODY, 14, theme.soft, ALIGN_LEFT, form("To start, a car needs %s or better.", finisher_time(&slowest)));
    }
    for (car = 0; car < CARS; car++) {
        without += cars[car].driver >= 0 && (cars[car].status == STATUS_QUALIFYING || cars[car].status == STATUS_OUT_OF_QUALIFYING)
                   && cars[car].qualifying_minutes == NO_TIME;
    }
    for (i = 0; i < count; i++, shown++) {
        const struct finisher *row = &qualifying_times.rows[i];
        int is_slow = limit > 0 && in_thousandths(row) > limit;

        finisher_line(place_in_columns(area, shown, count + without), i + 1, row->driver, row->team, finisher_time(row),
                      i == 0 ? "Pole" : behind(in_thousandths(row) - in_thousandths(&qualifying_times.rows[0])),
                      is_slow ? theme.bad : i == 0 ? theme.best : theme.text);
    }
    for (car = 0; car < CARS; car++) {
        if (cars[car].driver >= 0 && (cars[car].status == STATUS_QUALIFYING || cars[car].status == STATUS_OUT_OF_QUALIFYING)
            && cars[car].qualifying_minutes == NO_TIME) {
            finisher_line(place_in_columns(area, shown++, count + without), 0, cars[car].driver, cars[car].team,
                          cars[car].best_lap_is_new == 1 ? txt(0x1c87) : "No time", "", theme.faint);
        }
    }
}

static void failed(struct area area)
{
    int i, count = qualifying_times.count, shown = 0;
    struct finisher slowest = {0};
    struct area card;

    area = over_photo("im0013_3.pcx", 0.16f);
    if (count > 0) {
        slowest = slowest_allowed_time();
    }
    page_head(&area, session_track.country, "Too slow for the race", form("The limit was %s", finisher_time(&slowest)));
    page_foot(&area, 0, NULL, 1, "Go on");
    card = ui_card(area, NULL);
    for (i = 0; i < count; i++) {
        const struct finisher *row = &qualifying_times.rows[i];

        if (in_thousandths(row) > in_thousandths(&slowest)) {
            finisher_line(row_of(card, shown++, 38, 4), i + 1, row->driver, row->team, finisher_time(row),
                          behind(in_thousandths(row) - in_thousandths(&slowest)), theme.bad);
        }
    }
    if (shown == 0) {
        ui_empty(card, ICON_CHECK, "Everybody qualified", "All cars start the race.");
    }
}

static void starting_grid(struct area area)
{
    int count = qualifying_times.count > 26 ? 26 : qualifying_times.count, i, rows = (count + 1) / 2;
    float height;

    area = over_photo("strtlite.pcx", 0.12f);
    page_head(&area, session_track.country, live_results_context == 12 ? "Starting grid" : "Times", trimmed(session_track.name));
    page_foot(&area, 0, NULL, 1, live_results_context == 12 ? "To the garage" : "Back");
    height = rows > 0 ? area.h / (rows + 0.5f) : 40;
    height = height > 62 ? 62 : height;
    for (i = 0; i < count; i++) {
        const struct finisher *row = &qualifying_times.rows[i];
        struct area slot = column(area, i % 2, 2, 40), line;

        slot = area_of(slot.x, area.y + (i / 2) * height + (i % 2) * height * 0.5f, slot.w, height - 5);
        fill_round(slot, 6, is_player(row->team) ? blend(theme.panel, theme.accent, 0.3f) : fade(theme.panel, 0.92f));
        fill(area_of(slot.x, slot.y, slot.w, 2), i == 0 ? theme.best : theme.soft); /* the painted box */
        fill(area_of(slot.x, slot.y, 2, slot.h * 0.5f), i == 0 ? theme.best : theme.soft);
        line = inset(slot, 10, 0);
        text_in(cut_left(&line, 44), FONT_DISPLAY, height > 44 ? 26.0f : 20.0f, theme.text, ALIGN_CENTRE, form("%d", i + 1));
        team_mark(&line, row->team);
        number_in(cut_right(&line, 90), FONT_BODY_MEDIUM, 14, i == 0 ? theme.best : theme.soft, ALIGN_RIGHT, finisher_time(row));
        text_in(cut_left(&line, line.w * 0.55f), FONT_BODY_BOLD, 15.5f, theme.text, ALIGN_LEFT, driver_text(row->driver));
        text_in(line, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, team_text(row->team));
    }
}

/* A page of a list, during the race and after it. */
static int race_rank(int car)
{
    const struct race_result *time = &race_times[car];

    return (200 - time->laps) * 1000000 + ((time->time[HOURS] * 60 + time->time[MINUTES]) * 60 + time->time[SECONDS]) * 100
           + time->time[FRACTION] / 10;
}

static void car_page(struct area area, int car, void (*show)(struct area area, int car))
{
    area = over_photo("im0013_3.pcx", 0.16f);
    page_head(&area, session_track.country, form("%d  %s", car_number(car), driver_text(cars[car].driver)), trimmed(session_track.name));
    page_foot(&area, 0, NULL, 1, "Back");
    show(area, car);
}

static void lap_times_page(struct area area)
{
    car_page(area, page_choice_1, lap_times_of);
}

static void race_list(struct area area)
{
    int order[CARS], count = 0, car, i, k;
    const char *title = page_choice_1 == 9 ? "Fastest pit stops" : page_choice_1 == 1 ? "Who is still running" : "Race order";

    if (page_choice_1 == 6 && focus_car >= 0) {
        car_page(area, focus_car, condition_of);
        return;
    }
    if (page_choice_1 != 0 && page_choice_1 != 1 && page_choice_1 != 9) {
        fill(area, theme.back);
        stage_game_picture(area, area_of(0, 0, 640, 460));
        page_foot(&area, 0, NULL, 1, "Back");
        return;
    }
    area = over_photo("im0013_3.pcx", 0.16f);
    page_head(&area, session_track.country, page_context == 10 && page_choice_1 == 1 ? "Retirements" : title, trimmed(session_track.name));
    page_foot(&area, 0, NULL, 1, "Back");
    if (page_choice_1 == 9) {
        for (i = 0; i < fastest_pit_times.count; i++) {
            const struct finisher *row = &fastest_pit_times.rows[i];

            finisher_line(place_in_columns(area, i, fastest_pit_times.count), i + 1, row->driver, row->team,
                          form("%d.%d s", row->seconds, row->fraction), form("Lap %d", row->laps), theme.text);
        }
        if (fastest_pit_times.count == 0) {
            ui_empty(area, ICON_TIMER, "No stops yet", NULL);
        }
        return;
    }
    for (car = 0; car < CARS; car++) {
        if (cars[car].driver >= 0 && (cars[car].status == STATUS_RACE || cars[car].status == STATUS_OUT_OF_RACE)) {
            for (k = count++; k > 0 && race_rank(order[k - 1]) > race_rank(car); k--) {
                order[k] = order[k - 1];
            }
            order[k] = car;
        }
    }
    for (i = 0; i < count; i++) {
        char reason[160];
        int is_out = cars[order[i]].state == CAR_OUT;

        if (is_out) {
            retirement_reason((signed char)car_incident[order[i]], (int)reason);
        }
        finisher_line(place_in_columns(area, i, count), i + 1, cars[order[i]].driver, cars[order[i]].team,
                      is_out ? reason : "Running", form("Lap %d", cars[order[i]].lap), is_out ? theme.bad : theme.good);
    }
}

/* The garage: fuel, tyres and stops of a car ------------------------------------------------------------------------ */

enum { OTHER_CAR = 2, FUEL = 3, MORE_FUEL, LESS_FUEL, FIRST_SET, FIRST_STOP = 0xe, CANCEL = 0x16, REPAIR, TO_INTERNALS, TO_EXTERNALS,
       TO_DRIVER_AIDS, TO_SET_UP, TO_ORDERS };

static const char *advice(int car, colour *of)
{
    struct chassis *chassis_of = &chassis[page_choice_1][page_choice_2];
    int compound = cars[car].tyres[cars[car].tyre_set & 7].compound;

    *of = theme.warn;
    if (chassis_of->set_up_faults & 0x800) {
        return txt(0x3acb);
    }
    if (chosen_repair != -1) {
        return form(txt(0x1c9e), component_names[damaged_components[chosen_repair]]);
    }
    if (compound == 0) {
        return "Choose a set of tyres.";
    }
    if (compound_for_weather() != compound) {
        return compound == 6 ? txt(0x3b68) : txt(0x3b69);
    }
    *of = theme.good;
    return weather_now == 0 ? txt(0x21ca) : txt(0x21ca + target_weather);
}

static void tyre_list(struct area card, int car)
{
    int i;

    for (i = 0; i < 8; i++) {
        struct tyre_set *set = &cars[car].tyres[i];
        struct area line = row_of(card, i, (card.h - 7 * 5) / 8, 5), dot;
        int is_fitted = (cars[car].tyre_set & 7) == i && set->compound != 0;
        colour of = i == 7 ? theme.info : theme.text;

        if (stage_can(FIRST_SET + i) && ui_press(line)) {
            stage_press(FIRST_SET + i);
        }
        fill_round(line, 7, is_fitted ? blend(theme.panel, theme.accent, 0.3f) : ui_is_hot() ? theme.hover : theme.raised);
        if (is_fitted) {
            frame_round(line, 7, 1.5f, theme.accent);
        }
        dot = cut_left(&line, 44);
        draw_ring(dot.x + 24, dot.y + dot.h / 2, 10, 4, 0, 1, set->compound == 0 && i != 7 ? theme.faint : of);
        cut_left(&line, 8);
        text_in(cut_left(&line, 90), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, i == 7 ? "Wet" : form("Set %d", i + 1));
        cut_right(&line, 14);
        if (set->compound == 0) {
            text_in(line, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, i == 7 ? "For rain" : "New tyres, not used yet");
            continue;
        }
        number_in(cut_right(&line, 48), FONT_BODY_BOLD, 14, set->condition < 30 ? theme.bad : theme.text, ALIGN_RIGHT, form("%d%%", set->condition));
        cut_right(&line, 10);
        ui_bar(centred(cut_right(&line, 90), 90, 5), set->condition / 100.0f, set->condition < 30 ? theme.bad : set->condition < 55 ? theme.warn : theme.good);
        cut_right(&line, 12);
        number_in(cut_right(&line, 64), FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, form("%d lap%s", set->laps, set->laps == 1 ? "" : "s"));
        text_in(line, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, i == 7 ? txt(0x1ca7) : txt(tyre_name_string(set->compound)));
    }
}

static void garage(struct area area)
{
    static const struct {
        int control;
        enum ui_icon icon;
        const char *name;
    } links[] = {{TO_SET_UP, ICON_SLIDERS_HORIZONTAL, "Set-up"}, {TO_INTERNALS, ICON_COG, "Internals"},
                 {TO_EXTERNALS, ICON_WIND, "Externals"}, {TO_DRIVER_AIDS, ICON_LAPTOP, "Driver aids"}};
    int car = page_choice_3, is_out = cars[car].status >= STATUS_NOT_RUNNING, i, fuel, clicked, is_race = session_type == 5;
    int is_stop = is_race && session_started != 0;
    struct area left, middle, right, card, line;
    colour of;

    area = over_photo("pit_scr.pcx", 0.16f);
    line = cut_top(&area, 116);
    draw_portrait(cars[car].driver, area_of(line.x, 28, 58, 72), 8);
    text_at(line.x + 76, 32, FONT_DISPLAY, 38, theme.text, form("%d  %s", car_number(car), driver_text(cars[car].driver)));
    text_at(line.x + 76, 76, FONT_BODY, 16, theme.soft, form("%s  \xB7  %s", is_stop ? "Pit stop" : "Garage", team_text(page_choice_1)));
    if (stage_can(OTHER_CAR) && ui_button(area_of(line.x + line.w - 170, 44, 170, 40), BUTTON_PLAIN, ICON_CHEVRON_RIGHT, "Other car")) {
        stage_press(OTHER_CAR);
    }
    page_foot(&area, CANCEL, is_stop ? "Leave as it is" : "Cancel", 1, is_stop ? "Go, go, go!" : "Done");
    if (is_out) {
        ui_empty(area, ICON_FLAG, "This car is out", txt(0x2407));
        return;
    }
    left = cut_left(&area, 330);
    right = cut_right(&area, 330);
    middle = inset(area, 20, 0);

    card = ui_card(cut_top(&left, 214), "Fuel");
    fuel = atoi(stage_field(FUEL));
    text_at(card.x, card.y - 4, FONT_NARROW_BOLD, 40, theme.text, form("%d", fuel));
    text_at(card.x + text_wide(FONT_NARROW_BOLD, 40, form("%d", fuel)) + 10, card.y + 16, FONT_BODY, 16, theme.soft,
            form("laps in the tank of %d", cars[car].fuel_capacity));
    ui_bar(area_of(card.x, card.y + 54, card.w, 6), cars[car].fuel_capacity > 0 ? (float)fuel / cars[car].fuel_capacity : 0, theme.accent);
    line = area_of(card.x, card.y + 76, card.w, 38);
    clicked = ui_stepper(cut_left(&line, 130), form("%d", fuel), stage_can(LESS_FUEL), stage_can(MORE_FUEL) && fuel < cars[car].fuel_capacity);
    if (clicked != 0) {
        stage_press(clicked > 0 ? MORE_FUEL : LESS_FUEL);
    }
    cut_left(&line, 10);
    i = laps_to_next_stop(car);
    if (i > 0 && ui_button(line, BUTTON_PLAIN, ICON_NONE, form("%s: %d", "To next stop", i))) {
        stage_text(FUEL, form("%d", i));
    }
    ui_tip("Fill as many laps as are left to the next stop or the end");
    cut_top(&left, 18);
    card = ui_card(left, is_race ? "Planned stops" : "Planned stops for the race");
    for (i = 0; i < 4; i++) {
        int lap = cars[car].pit_lap[i], toggle = FIRST_STOP + i * 2, is_first_free = lap == NO_STOP && (i == 0 || cars[car].pit_lap[i - 1] != NO_STOP);

        line = row_of(card, i, 40, 8);
        if (lap != NO_STOP) {
            text_in(cut_left(&line, 64), FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT, form("Stop %d", i + 1));
            if ((i == 3 || cars[car].pit_lap[i + 1] == NO_STOP) && stage_can(toggle)) {
                if (ui_icon_button(cut_right(&line, 38), ICON_X, "Remove this stop")) {
                    stage_press(toggle);
                }
            } else {
                cut_right(&line, 38);
            }
            cut_right(&line, 8);
            if (is_stop && lap <= cars[car].lap) {
                text_in(line, FONT_BODY, 14.5f, theme.faint, ALIGN_LEFT, form("Lap %d, done", lap));
                continue;
            }
            clicked = ui_stepper(line, form("Lap %d", lap), lap > 1, lap < cars[car].lap_target || cars[car].lap_target == 0);
            if (clicked != 0) {
                stage_text(toggle + 1, form("%d", lap + clicked));
            }
        } else if (is_first_free && stage_can(toggle)) {
            if (ui_button(line, BUTTON_PLAIN, ICON_PLUS, "Add a stop")) {
                stage_press(toggle);
            }
        }
    }

    tyre_list(ui_card(middle, "Tyres"), car);

    {
        const char *says = advice(car, &of);

        card = ui_card(cut_top(&right, 150), "The driver says");
        fill(area_of(card.x, card.y, 3, 56), of);
        text_wrapped(area_of(card.x + 14, card.y, card.w - 14, 80), FONT_BODY_MEDIUM, 15.5f, 21, theme.text, says);
    }
    cut_top(&right, 18);
    card = ui_card(right, "Work on the car");
    for (i = 0; i < 4; i++) {
        if (ui_button_if(stage_can(links[i].control), cut_top(&card, 42), BUTTON_PLAIN, links[i].icon, links[i].name)) {
            stage_press(links[i].control);
        }
        cut_top(&card, 8);
    }
    if (stage_can(REPAIR) || stage_can(TO_ORDERS)) {
        if (stage_can(REPAIR)) {
            if (ui_button(cut_top(&card, 42), BUTTON_DANGER, ICON_WRENCH, "Repair the damage")) {
                stage_press(REPAIR);
            }
            cut_top(&card, 8);
        }
        if (stage_can(TO_ORDERS) && ui_button(cut_top(&card, 42), BUTTON_PLAIN, ICON_RADIO, "Orders for the driver")) {
            stage_press(TO_ORDERS);
        }
    }
}

static void repair(struct area area)
{
    int mechanic = chief_of(2, page_choice_1), seconds;
    struct area foot;

    area = ui_modal(460, 250, "Repair");
    if (chosen_repair >= 0) {
        seconds = (repair_times[chosen_repair] + (9 - (mechanic < 0 ? 0 : mechanics[mechanic].ability)) * 1000) / 1000;
        text_wrapped(cut_top(&area, 50), FONT_BODY_BOLD, 17, 23, theme.text, form(txt(0x1cb9), component_names[damaged_components[chosen_repair]]));
        text_in(cut_top(&area, 26), FONT_BODY, 15, theme.soft, ALIGN_LEFT, form("It takes about %d seconds more.", (seconds + 2) / 5 * 5));
    }
    foot = cut_bottom(&area, 42);
    if (ui_button(cut_right(&foot, 150), BUTTON_MAIN, ICON_WRENCH, "Repair it") || ui_key(VK_RETURN)) {
        stage_press(0);
    }
    cut_right(&foot, 10);
    if (ui_button(cut_right(&foot, 110), BUTTON_PLAIN, ICON_NONE, "Leave it") || ui_key(VK_ESCAPE)) {
        stage_press(1);
    }
}

/* Cards on the race page -------------------------------------------------------------------------------------------- */

static void orders(struct area area)
{
    struct area foot;
    int i, now = cars[focus_car].orders;

    area = ui_modal(620, 470, form("Orders for %s", driver_text(cars[focus_car].driver)));
    foot = cut_bottom(&area, 42);
    cut_bottom(&area, 16);
    if (stage_can(1) && ui_switch(cut_bottom(&area, 34), "Show the pit board each lap", !(cars[focus_car].flags & 0x200))) {
        stage_press(1);
    }
    cut_bottom(&area, 12);
    for (i = 0; i <= 8; i++) {
        struct area slot = row_of(column(area, i / 5, 2, 12), i % 5, (area.h - 4 * 8) / 5, 8);

        if (stage_can(2 + i) && ui_press(slot)) {
            stage_press(2 + i);
        }
        fill_round(slot, 7, i == now ? blend(theme.panel, theme.accent, 0.4f) : ui_is_hot() ? theme.hover : theme.raised);
        if (i == now) {
            frame_round(slot, 7, 1.5f, theme.accent);
        }
        text_in(inset(slot, 16, 0), FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, i == 0 ? "No orders" : trimmed(txt(0x2134 + i)));
    }
    if (stage_can(11) && ui_button(cut_left(&foot, 170), BUTTON_DANGER, ICON_FLAG, "Retire the car")) {
        stage_press(11);
    }
    if (ui_button(cut_right(&foot, 130), BUTTON_MAIN, ICON_NONE, "Done") || ui_key(VK_RETURN) || ui_key(VK_ESCAPE)) {
        stage_press(0);
    }
}

static void weather(struct area area)
{
    static const unsigned char states[5][5] = {{0, 0, 1, 1, 1}, {0, 0, 1, 1, 1}, {3, 3, 2, 2, 2}, {3, 3, 2, 2, 2}, {3, 3, 2, 2, 2}};
    struct area now, next;

    area = ui_modal(520, 330, "Weather report");
    now = cut_top(&area, 170);
    next = column(now, 1, 2, 20);
    now = column(now, 0, 2, 20);
    fill_round(now, 10, theme.raised);
    fill_round(next, 10, theme.raised);
    ui_label(area_of(now.x + 16, now.y + 14, 120, 16), "Now");
    ui_label(area_of(next.x + 16, next.y + 14, 120, 16), "Expected");
    draw_icon_in(weather_icon(weather_now), area_of(now.x, now.y + 30, now.w, 80), 56, theme.text);
    draw_icon_in(weather_icon(target_weather), area_of(next.x, next.y + 30, next.w, 80), 56, theme.text);
    text_in(area_of(now.x, now.y + 118, now.w, 30), FONT_BODY_BOLD, 17, theme.text, ALIGN_CENTRE, weather_text(weather_now));
    text_in(area_of(next.x, next.y + 118, next.w, 30), FONT_BODY_BOLD, 17, theme.text, ALIGN_CENTRE, weather_text(target_weather));
    text_in(cut_left(&area, area.w - 120), FONT_BODY, 15, theme.soft, ALIGN_LEFT, trimmed(txt(0x26b6 + states[target_weather % 5][weather_now % 5])));
    if (ui_button(centred(area, 120, 42), BUTTON_MAIN, ICON_NONE, "Close") || ui_key(VK_RETURN) || ui_key(VK_ESCAPE)) {
        stage_press(0);
    }
}

/* After the race ---------------------------------------------------------------------------------------------------- */

/* A letter of the FIA: new rules, other circuits, or a penalty for the car. */

static void changed_rule(struct area *list, enum ui_icon icon, colour of, const char *text)
{
    struct area line = cut_top(list, 38);

    draw_icon_in(icon, cut_left(&line, 40), 18, of);
    text_in(line, FONT_BODY_MEDIUM, 16, theme.text, ALIGN_LEFT, text);
}

static void circuits(struct area area, const char *title, int first, int second)
{
    int i;

    area = ui_card(area, title);
    for (i = 0; i < 2; i++) {
        int track = i == 0 ? first : second;
        struct area line = cut_top(&area, 58);

        if (track >= 0 && track < 20) {
            draw_flag_of(tracks[track].country, line.x, line.y + 18, 24);
            text_in(inset(line, 52, 0), FONT_NARROW_BOLD, 24, theme.text, ALIGN_LEFT, trimmed(tracks[track].name));
        }
    }
}

static void fia_notice(struct area area)
{
    const int *values = events[event_index].values;
    int kind = values[0], changes = values[1], lines = 0, i;
    const char *story;

    area = over_photo("im0013_3.pcx", 0.16f);
    cut_top(&area, 40);
    text_in(cut_top(&area, 22), FONT_BODY, 15, theme.soft, ALIGN_LEFT, "A letter from the FIA");
    text_in(cut_top(&area, 54), FONT_DISPLAY, 44, theme.text, ALIGN_LEFT, kind == 2 ? "Your car breaks the rules" : kind == 4 ? "Other circuits" : "New rules");
    cut_top(&area, 18);
    page_foot(&area, kind == 2 ? 2 : 0, "Appeal", 1, kind == 2 ? "Accept" : "Continue");
    if (kind == 4) {
        area.h = area.h > 220 ? 220 : area.h;
        circuits(column(area, 0, 2, 24), "Not used next season", values[2], values[4]);
        circuits(column(area, 1, 2, 24), "In their place", values[1], values[3]);
        return;
    }
    area.w = area.w > 860 ? 860 : area.w;
    if (kind == 2) {
        area = ui_card(cut_top(&area, 190), "The penalty");
        story = values[4] != 0 && values[5] != 0 && values[3] != 0 ? form("Last place in this race, a ban from the next two and a fine of %s.", money(values[3]))
                : values[5] != 0 && values[3] != 0                 ? form("Disqualified from this race, and a fine of %s.", money(values[3]))
                : values[4] != 0                                   ? "Banned from the next race."
                                                                   : "Disqualified from this race.";
        text_wrapped(cut_top(&area, 62), FONT_BODY_MEDIUM, 19, 27, theme.text, story);
        text_wrapped(area, FONT_BODY, 15, 21, theme.soft, "The inspectors found parts that the rules do not allow. An appeal can clear you, or make it dearer.");
        return;
    }
    text_in(cut_top(&area, 30), FONT_BODY, 16, theme.soft, ALIGN_LEFT, kind == 3 ? "They apply at once." : "The rule book has the details.");
    for (i = 0; i < 30; i++) {
        lines += (changes >> i) & 1;
    }
    area = ui_scroll(area, 38.0f * lines);
    if ((changes & 0x20000000) != 0) {
        changed_rule(&area, ICON_GAUGE, theme.info, rules.last_engine_capacity > rules.engine_capacity ? "Engines get smaller" : "Engines get larger");
    }
    if ((changes & 0x10000000) != 0) {
        changed_rule(&area, ICON_PACKAGE, theme.info, form("A car weighs at least %d kg", rules.minimum_weight));
    }
    for (i = 0; i < 28; i++) {
        if ((changes & 1 << i) == 0 || i == 0x14 || i == 0x19) {
            continue;
        }
        if (i < 9) {
            int is_banned = (rules.banned_driver_aids & 1 << i) != 0;

            changed_rule(&area, is_banned ? ICON_X : ICON_CHECK, is_banned ? theme.bad : theme.good,
                         form("%s %s", trimmed((const char *)research_line_names[i]), is_banned ? "is banned" : "is allowed"));
        } else {
            int newest = rules.next_legal_part[i - 9]; /* as the page of 1996 */
            unsigned int level;
            const char *component = trimmed((const char *)component_names[i - 9]);

            changed_rule(&area, newest == 0 ? ICON_X : newest == 15 ? ICON_CHECK : ICON_TRIANGLE_ALERT,
                         newest == 0 ? theme.bad : newest == 15 ? theme.good : theme.warn,
                         newest == 0    ? form("%s: no longer allowed", component)
                         : newest == 15 ? form("%s: any level is allowed", component)
                                        : form("%s: up to %s", component, trimmed((const char *)part_name(0, 0, i - 9, newest, &level))));
        }
    }
    ui_scroll_end();
}

static void scrutineering(struct area area)
{
    int i;

    area = over_photo("im0013_3.pcx", 0.3f);
    page_head(&area, session_track.country, "Scrutineering", "The stewards look at the first three cars. The result is not official yet.");
    page_foot(&area, 0, NULL, 1, "Go on");
    area = centred(area, area.w > 1000 ? 1000 : area.w, 330);
    for (i = 0; i < 3; i++) {
        int car = race_finishers.rows[i].car;
        struct area part = column(area, i, 3, 20);

        if (car < 0 || car >= CARS || cars[car].driver < 0) {
            continue;
        }
        fill_round(part, 12, theme.panel);
        fill_round(area_of(part.x, part.y, part.w, 6), 3, team_colour(cars[car].team));
        draw_portrait(cars[car].driver, area_of(part.x + part.w / 2 - 60, part.y + 34, 120, 150), 10);
        text_in(area_of(part.x, part.y + 200, part.w, 40), FONT_DISPLAY, 34, theme.text, ALIGN_CENTRE, ordinal(i + 1));
        text_in(area_of(part.x + 8, part.y + 244, part.w - 16, 28), FONT_BODY_BOLD, 18, theme.text, ALIGN_CENTRE, driver_text(cars[car].driver));
        text_in(area_of(part.x + 8, part.y + 272, part.w - 16, 24), FONT_BODY, 15, theme.soft, ALIGN_CENTRE, team_text(cars[car].team));
    }
}

const struct screen weekend_screens[] = {
    {draw_race_announcement_page, SCREEN_WHOLE, announcement},
    {draw_banned_teams_page, SCREEN_WHOLE, banned},
    {draw_transport_page, SCREEN_WHOLE, transport},
    {draw_start_lights_page, SCREEN_WHOLE, lights},
    {draw_live_results_page, SCREEN_WHOLE, starting_grid},
    {draw_race_list_page, SCREEN_WHOLE, race_list},
    {draw_lap_times_page, SCREEN_WHOLE, lap_times_page},
    {draw_session_times_page, SCREEN_WHOLE, session_times},
    {draw_qualifying_times_page, SCREEN_WHOLE, session_times},
    {draw_failed_to_qualify_page, SCREEN_WHOLE, failed},
    {draw_pit_stops_page, SCREEN_WHOLE, garage},
    {draw_pit_repair_panel, SCREEN_PANEL, repair},
    {draw_driver_orders_panel, SCREEN_PANEL, orders},
    {draw_weather_report_panel, SCREEN_PANEL, weather},
    {draw_fia_notice_page, SCREEN_WHOLE, fia_notice},
    {draw_scrutineering_page, SCREEN_WHOLE, scrutineering},
    {0}};
