/* A session on the track: who is where, on a map and in a list, and what the player's cars are told to do.
 *
 * The buttons of the original change with the car that is watched, and only a part of them is there at a time. Here both
 * cars have theirs all the time, so an order first watches its car and then presses the button (give_order).
 */
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "coverage.h"
#include "game.h"
#include "lap.h"
#include "race_parts.h"
#include "result.h"
#include "stage.h"
#include "trackmap.h"

#define CARS 39
#define CAR_LAPS 90
#define NO_TIME 9999
#define SLIDER_WIDE 48 /* of the original, for values from 0 to 45 */
#define NEUTRAL 23
#define ROAD 13.0f /* how wide the circuit is drawn */

/* Values of the buttons on the race page (race_page_action) */
enum { WATCH_NEXT_TEAM = 5, WATCH_NEXT_CAR = 6, SPEED = 7, LEAVE = 0x16, CALL_IN = 0x19, ORDERS = 0x1c, GO_OR_STOP = 0x1d,
       WEATHER = 0x1f, SEND_OUT = 0x21, PACE = 0x26, CAR_DATA = 0x2f, NEXT_BUTTONS = 0x46, STOP_LAP = 0x37, ADD_STOP = 0x50 };

extern struct track session_track;
extern char weather_now;
extern short race_team, cars_finished, laps_to_run, teams_run, teams_to_run_count;
extern unsigned char session_started, race_button_set;
extern unsigned char lap_positions[];
extern char race_message_texts[];
extern int race_is_fast, page_draw, pit_board_car;
extern unsigned char *component_names[];
int car_number(int car);
int car_is_running(int car);
struct lap_time gap_between_cars(int car, int other_car);
void set_race_buttons(int redraw);
extern unsigned char tv_report;
extern int shown_tv_event;
void draw_two_cars_page(), draw_race_page(), draw_tv_report_panel();

/* What is known of a car -------------------------------------------------------------------------------------------- */

static int is_test(void)
{
    return (race_flags & 8) != 0;
}

static int is_race(void)
{
    return session_type == 5 && !is_test();
}

static int takes_part(int car)
{
    return cars[car].driver >= 0 && cars[car].state != CAR_NOT_IN_SESSION && cars[car].state != 0
           && cars[car].status != STATUS_CANNOT_START;
}

static int is_in_pits(int car)
{
    return cars[car].state == CAR_IN_PIT_LANE || cars[car].state == CAR_IN_PIT || cars[car].state == CAR_IN_PITS_UNUSED;
}

static int is_on_map(int car)
{
    return takes_part(car) && !cars[car].hidden && cars[car].state != CAR_IN_GARAGE && cars[car].state != CAR_OUT
           && cars[car].state != CAR_FINISHED && cars[car].state != CAR_PLAYED_OUT;
}

static int thousandths(int minutes, int seconds, int fraction)
{
    return minutes >= NO_TIME ? 0 : (minutes * 60 + seconds) * 1000 + fraction;
}

static const char *time_text(int time)
{
    return time <= 0 ? "\x96" : lap_text(time / 60000, time / 1000 % 60, time % 1000);
}

static int best_time(int car)
{
    return thousandths(cars[car].best_minutes, cars[car].best_seconds, cars[car].best_fraction);
}

static int last_time(int car)
{
    return cars[car].lap < 2 ? 0 : thousandths(last_lap_times[car].time[MINUTES], last_lap_times[car].time[SECONDS],
                                               last_lap_times[car].time[FRACTION]);
}

static int fastest_car(void)
{
    int car, found = -1;

    for (car = 0; car < CARS; car++) {
        if (takes_part(car) && best_time(car) > 0 && (found < 0 || best_time(car) < best_time(found))) {
            found = car;
        }
    }
    return found;
}

/* Smaller is further ahead. */
static int rank_of(int car)
{
    const struct race_result *result = &race_times[car];

    if (!is_race()) {
        return best_time(car) > 0 ? best_time(car) : 100000000 + car;
    }
    if (cars[car].state == CAR_FINISHED) {
        return ((result->time[HOURS] * 60 + result->time[MINUTES]) * 60 + result->time[SECONDS]) * 100 + result->time[FRACTION] / 10
               + (100 - result->laps) * 1000000;
    }
    if (cars[car].state == CAR_OUT || cars[car].status >= STATUS_NOT_RUNNING) {
        return 1000000000 - cars[car].lap * 100 + car;
    }
    return 500000000 + cars[car].position;
}

static int order[CARS], in_order;

/* Not with qsort: see sort_names in ../files.c. */
static void find_order(void)
{
    int ranks[CARS], car, rank, k;

    for (car = 0, in_order = 0; car < CARS; car++) {
        if (takes_part(car)) {
            rank = rank_of(car);
            for (k = in_order++; k > 0 && ranks[k - 1] > rank; k--) {
                ranks[k] = ranks[k - 1];
                order[k] = order[k - 1];
            }
            ranks[k] = rank;
            order[k] = car;
        }
    }
}

static int place_of_car(int car)
{
    int i;

    for (i = 0; i < in_order; i++) {
        if (order[i] == car) {
            return i;
        }
    }
    return -1;
}

/* The game knows a gap only where both cars passed the same split on the same lap. In between the last one stays. */
static const char *gap_text(int car, int to)
{
    static struct { int time, to, lap; } all[2][CARS], *known; /* behind the leader, and behind another */
    struct lap_time gap;
    int laps;

    if (to < 0 || to == car) {
        return "\x96";
    }
    known = all[to != order[0]];
    laps = cars[to].lap - cars[car].lap;
    if (laps > 1 || (laps == 1 && cars[to].track_position > cars[car].track_position)) {
        return form("+%d lap%s", laps, laps == 1 ? "" : "s");
    }
    gap = gap_between_cars(car, to);
    if (gap.lap == 0) {
        known[car].time = ((gap.hours * 60 + gap.minutes) * 60 + gap.seconds) * 1000 + gap.fraction;
        known[car].to = to;
        known[car].lap = cars[car].lap;
    }
    if (known[car].to != to || known[car].lap > cars[car].lap || known[car].lap < cars[car].lap - 1) {
        return "\x96";
    }
    return known[car].time < 60000 ? form("+%d.%03d", known[car].time / 1000, known[car].time % 1000)
                                   : form("+%s", time_text(known[car].time));
}

static const char *state_text(int car, colour *of)
{
    *of = theme.soft;
    switch (cars[car].state) {
    case CAR_OUT: *of = theme.bad; return "Retired";
    case CAR_FINISHED: *of = theme.good; return "Finished";
    case CAR_IN_GARAGE: return "In the garage";
    case CAR_IN_PIT_LANE: *of = theme.info; return "Pit lane";
    case CAR_IN_PIT: *of = theme.info; return "Pit stop";
    case CAR_SPINNING: *of = theme.bad; return "Spinning";
    case CAR_OFF_TRACK:
    case CAR_WRECKED: *of = theme.bad; return "Off the track";
    case CAR_STALLED: *of = theme.bad; return "Stalled";
    case CAR_ON_GRID:
    case CAR_STARTING: return "On the grid";
    }
    if (cars[car].pit_request == 1) {
        *of = theme.warn;
        return "Coming in";
    }
    if (cars[car].pit_request == 2) {
        *of = theme.warn;
        return "Told to retire";
    }
    *of = theme.good;
    return "On the track";
}

static const char *short_name(int car)
{
    const char *name = driver_text(cars[car].driver), *space = strrchr(name, ' ');

    return space != NULL && space[1] != 0 ? space + 1 : name;
}

/* Orders ------------------------------------------------------------------------------------------------------------ */

static struct {
    int car, value, at; /* at: value of a slider, or lap of a stop; -1 for the middle of a button */
} given;

static void watch(int car)
{
    int tries, control;

    for (tries = 0; tries < 6 && focus_car != car && page_draw == (int)draw_race_page; tries++) {
        control = stage_control(cars[car].team == race_team ? WATCH_NEXT_CAR : WATCH_NEXT_TEAM);
        if (!stage_can(control)) {
            break;
        }
        stage_press_now(control, page_controls[control].left, page_controls[control].top);
    }
}

static void do_order(int unused)
{
    int control, tries;
    char text[12];

    (void)unused;
    if (given.car >= 0) {
        watch(given.car);
        if (focus_car != given.car) {
            return;
        }
    }
    if (given.value == 0) {
        return; /* only to watch it */
    }
    control = stage_control(given.value);
    for (tries = 0; tries < 3 && control < 0; tries++) { /* the row of five has three sets */
        race_button_set = (unsigned char)((race_button_set + 1) % 3);
        set_race_buttons(0);
        control = stage_control(given.value);
    }
    if (control < 0) {
        return;
    }
    if (given.value >= STOP_LAP && given.value < STOP_LAP + 4) {
        strcpy(text, grouped(given.at));
        stage_type_now(control, text);
        return;
    }
    stage_press_now(control, given.at < 0 ? (page_controls[control].left + page_controls[control].right) / 2
                                          : page_controls[control].left + 2 + given.at,
                    (page_controls[control].top + page_controls[control].bottom) / 2);
}

static void give_order(int car, int value, int at)
{
    given.car = car;
    given.value = value;
    given.at = at;
    stage_call(do_order, 0);
}

static void turn_fast(int on)
{
    race_is_fast = on;
}

/* The bar at the top ------------------------------------------------------------------------------------------------ */

static const char *track_state(colour *of)
{
    static const unsigned char states[5][5] = {{0, 0, 1, 1, 1}, {0, 0, 1, 1, 1}, {3, 3, 2, 2, 2}, {3, 3, 2, 2, 2}, {3, 3, 2, 2, 2}};
    static const char *const names[] = {"Dry track", "Track is drying", "Wet track", "Rain sets in"};
    int state = states[target_weather % 5][weather_now % 5];

    *of = state == 0 ? theme.good : state == 1 ? theme.warn : theme.info;
    return names[state];
}

static void top_bar(struct area area)
{
    struct area part;
    colour of;
    const char *state;
    int is_going = (race_flags & 0x100) != 0;
    float speed;

    fill(area, theme.panel);
    fill(area_of(area.x, area.y + area.h - 1, area.w, 1), theme.line);
    area = inset(area, 20, 0);
    draw_flag_of(session_track.country, area.x, area.y + 21, 22);
    cut_left(&area, 58);
    part = cut_left(&area, 210);
    text_at(part.x, 10, FONT_DISPLAY, 23, theme.text, trimmed(session_track.name));
    text_at(part.x, 37, FONT_BODY, 13, theme.soft, is_test() ? "Test" : txt(0x261 + session_type));

    part = cut_left(&area, 150);
    if (is_race()) {
        int lap = leader_lap < 1 ? 1 : leader_lap > laps_to_run ? laps_to_run : leader_lap;
        float wide;

        ui_label(area_of(part.x, 8, 60, 14), "Lap");
        wide = text_at(part.x, 21, FONT_NARROW_BOLD, 28, theme.text, session_started ? grouped(lap) : "0");
        text_at(part.x + wide + 6, 31, FONT_NARROW, 17, theme.soft, form("/ %d", laps_to_run));
    } else if (session_type == 2) {
        ui_label(area_of(part.x, 8, 140, 14), "Teams that have run");
        ui_bar(area_of(part.x, 34, 130, 8), teams_to_run_count ? (float)teams_run / teams_to_run_count : 0, theme.accent);
    }

    part = cut_left(&area, 190);
    if (ui_press(inset(part, 0, 10))) {
        give_order(-1, WEATHER, -1);
    }
    if (ui_is_hot()) {
        fill_round(inset(part, 0, 10), 8, theme.raised);
    }
    ui_tip("Weather report");
    draw_icon_in(weather_icon(weather_now), cut_left(&part, 44), 22, theme.text);
    state = track_state(&of);
    text_at(part.x, 13, FONT_BODY_BOLD, 14, theme.text, weather_text(weather_now));
    text_at(part.x, 34, FONT_BODY, 13, of, state);

    part = cut_right(&area, 120);
    if (ui_button(centred(part, 120, 38), BUTTON_PLAIN, ICON_LOG_OUT, is_race() ? "End race" : "End session")) {
        give_order(-1, LEAVE, -1);
    }
    cut_right(&area, 18);
    part = cut_right(&area, 44);
    if (ui_icon_button(centred(part, 40, 38), ICON_FAST_FORWARD, race_is_fast ? "Back to normal speed (F)" : "Fast forward (F)")) {
        stage_call(turn_fast, !race_is_fast);
    }
    if (race_is_fast) {
        frame_round(centred(part, 40, 38), 8, 2, theme.accent);
    }
    cut_right(&area, 10);
    part = cut_right(&area, 120);
    ui_label(area_of(part.x, 10, 120, 14), "Speed");
    speed = (race_speed - 5) / 51.0f;
    if (ui_slider(area_of(part.x, 27, part.w, 24), &speed)) {
        give_order(-1, SPEED, (int)(speed * 51 + 0.5f) + 1); /* race_page_action adds 2, and this 2 as well */
    }
    cut_right(&area, 16);
    part = cut_right(&area, 128);
    if (ui_button(centred(part, 128, 38), BUTTON_MAIN, is_going ? ICON_PAUSE : ICON_PLAY,
                  is_going ? "Pause" : session_started ? "Go on" : "Start")) {
        give_order(-1, GO_OR_STOP, -1);
    }
}

/* The pit board of the watched car, while the race goes on */
static void pit_board(struct area area)
{
    static int shown = -1;
    static unsigned int since;
    int place, ahead, after;
    struct area card;

    if (pit_board_car >= 0) {
        shown = pit_board_car;
        since = ui.now;
        pit_board_car = -1;
    }
    if (shown < 0 || ui.now - since > 6000 || ui.now < since || !takes_part(shown)) {
        shown = -1;
        return;
    }
    place = place_of_car(shown);
    ahead = is_race() && place > 0 ? order[place - 1] : -1;
    after = is_race() && place + 1 < in_order && is_on_map(order[place + 1]) ? order[place + 1] : -1;
    card = area_of(area.x + area.w - 228, area.y + area.h - (is_race() ? 140 : 90), 212, is_race() ? 124 : 74);
    shadow(card, 8, 14, 0.5f);
    fill_round(card, 8, 0xFF050607);
    frame_round(card, 8, 2, theme.warn);
    card = inset(card, 14, 10);
    text_in(cut_top(&card, 28), FONT_NARROW_BOLD, 22, theme.warn, ALIGN_LEFT,
            is_race() ? form("P%d   %s", place + 1, short_name(shown)) : short_name(shown));
    number_in(cut_top(&card, 26), FONT_NARROW_BOLD, 20, theme.text, ALIGN_LEFT, time_text(last_time(shown)));
    if (ahead >= 0) {
        ui_pair(cut_top(&card, 22), short_name(ahead), gap_text(shown, ahead));
    }
    if (after >= 0) {
        ui_pair(cut_top(&card, 22), short_name(after), gap_text(after, shown));
    }
}

int race_starts_itself; /* the lights went out: nobody has to say so once more */

/* The timing tower -------------------------------------------------------------------------------------------------- */

static int looked_at = -1; /* a car of anyone, chosen in the list or on the map */

static void tower(struct area area)
{
    static const char *const race_columns[] = {"Leader", "Ahead", "Last lap", "Stops"};
    static const char *const other_columns[] = {"Best lap", "Behind", "Laps"};
    static int race_column, other_column;
    int *column_now = is_race() ? &race_column : &other_column;
    int clicked, i, fastest = fastest_car();
    float height;
    struct area list;

    fill(area, theme.panel);
    fill(area_of(area.x + area.w - 1, area.y, 1, area.h), theme.line);
    area = inset(area, 10, 10);
    clicked = ui_segments(cut_top(&area, 30), is_race() ? race_columns : other_columns, is_race() ? 4 : 3, *column_now);
    if (clicked >= 0) {
        *column_now = clicked;
    }
    cut_top(&area, 8);
    if (in_order == 0) {
        ui_empty(area, ICON_TIMER, "Nobody is out yet", "Cars appear when they leave the garage.");
        return;
    }
    height = area.h / in_order;
    height = height > 32 ? 32 : height < 21 ? 21 : height;
    list = ui_scroll(area, height * in_order);
    for (i = 0; i < in_order; i++) {
        int car = order[i], is_own = is_player(cars[car].team);
        int is_out = cars[car].state == CAR_OUT || cars[car].status >= STATUS_NOT_RUNNING;
        struct area line = area_of(list.x, list.y + i * height, list.w, height - 2);
        colour ink = is_out ? theme.faint : theme.text;
        const char *text;

        if (ui_press(line)) {
            looked_at = looked_at == car ? -1 : car;
            if (is_own && !is_out) {
                give_order(car, 0, -1);
            }
        }
        if (is_own || ui_is_hot() || looked_at == car) {
            fill_round(line, 4, is_own ? blend(theme.panel, theme.accent, ui_is_hot() ? 0.34f : 0.24f) : theme.hover);
        }
        number_in(cut_left(&line, 28), FONT_NARROW_BOLD, 15, is_out ? theme.faint : theme.text, ALIGN_CENTRE, grouped(i + 1));
        fill(centred(cut_left(&line, 8), 4, line.h - 6), is_out ? fade(team_colour(cars[car].team), 0.4f) : team_colour(cars[car].team));
        cut_right(&line, 6);
        text = is_out ? "Out" : is_in_pits(car) ? "In pit" : NULL;
        if (text == NULL && is_race()) {
            text = race_column == 2 ? time_text(last_time(car))
                   : race_column == 3 ? (cars[car].laps_since_pit == cars[car].lap || cars[car].lap == 0
                                             ? "No stop" : form("%d laps ago", cars[car].laps_since_pit > 0 ? cars[car].laps_since_pit : 0))
                   : cars[car].state == CAR_FINISHED ? "Finished"
                   : i == 0 ? (race_column == 0 ? "Leader" : "\x96")
                            : gap_text(car, race_column == 0 ? order[0] : order[i - 1]);
        } else if (!is_race()) {
            int best = best_time(car), first = best_time(order[0]);

            text = other_column == 2 ? grouped(cars[car].lap)
                   : best == 0 ? (text ? text : "No time")
                   : other_column == 0 || i == 0 ? time_text(best)
                                                 : form("+%d.%03d", (best - first) / 1000, (best - first) % 1000);
        }
        number_in(cut_right(&line, 88), FONT_BODY_MEDIUM, 13, is_out ? theme.faint : car == fastest && (race_column == 2 || !is_race())
                  ? theme.best : theme.soft, ALIGN_RIGHT, text);
        cut_left(&line, 6);
        text_in(line, is_own ? FONT_BODY_BOLD : FONT_BODY_MEDIUM, 14, ink, ALIGN_LEFT, short_name(car));
    }
    ui_scroll_end();
}

/* The map ----------------------------------------------------------------------------------------------------------- */

static void car_note(int car, float x, float y)
{
    struct area card;
    colour of;
    const char *name = driver_text(cars[car].driver), *state = state_text(car, &of);
    float wide = text_wide(FONT_BODY_BOLD, 14, name) + 28;

    if (wide < 180) {
        wide = 180;
    }
    x = x + wide + 20 > ui.width ? x - wide - 14 : x + 14;
    card = area_of(x, y - 30, wide, 62);
    shadow(card, 8, 14, 0.5f);
    fill_round(card, 8, theme.raised);
    fill_round(area_of(card.x, card.y, 4, card.h), 2, team_colour(cars[car].team));
    text_at(card.x + 14, card.y + 8, FONT_BODY_BOLD, 14, theme.text, name);
    text_at(card.x + 14, card.y + 26, FONT_BODY, 12.5f, theme.soft, team_text(cars[car].team));
    text_at(card.x + 14, card.y + 42, FONT_BODY, 12.5f, of, state);
}

static void map(struct area area)
{
    int track = track_number - 1, i, noted = -1;
    const struct track_map *lines = track_map(track);
    struct area room = inset(area, 34, 28);
    float note_x = 0, note_y = 0;

    fill(area, theme.back);
    if (lines == NULL || lines->count == 0) {
        stage_game_picture(area, area_of(0, 0, 640, 400)); /* a circuit without a file: the original's own picture */
        return;
    }
    draw_circuit(track, room, ROAD);
    for (i = in_order - 1; i >= 0; i--) { /* the leader on top */
        int car = order[i], is_own = is_player(cars[car].team);
        float x, y, radius = is_own ? 11.0f : 8.0f;
        colour of = team_colour(cars[car].team);

        if (!is_on_map(car)) {
            continue;
        }
        map_place(lines, inset(room, ROAD, ROAD), cars[car].x + 4.0f, cars[car].y + 4.0f, &x, &y); /* the picture of a car is 8 wide */
        if (ui_press(area_of(x - radius, y - radius, radius * 2, radius * 2))) {
            looked_at = car;
            if (is_own) {
                give_order(car, 0, -1);
            }
        }
        if (ui_is_hot() || looked_at == car) {
            noted = car;
            note_x = x;
            note_y = y;
        }
        if (is_own || looked_at == car) {
            fill_circle(x, y, radius + 3, theme.text);
        }
        fill_circle(x, y, radius + (is_own ? 0 : 1.5f), is_own ? of : theme.back);
        fill_circle(x, y, radius, of);
        text_in(area_of(x - 14, y - 10, 28, 20), FONT_NARROW_BOLD, is_own ? 14.0f : 11.5f, is_light(of) ? 0xFF101216 : 0xFFFFFFFF,
                ALIGN_CENTRE, form("%d", car_number(car)));
    }
    if (noted >= 0) {
        car_note(noted, note_x, note_y);
    }
}

/* Below the map ----------------------------------------------------------------------------------------------------- */

static void messages(struct area area)
{
    int i, shown = 0;

    for (i = 9; i >= 0 && area.h >= 24; i--) {
        const char *text = &race_message_texts[i * 151];

        if (text[0] != 0) {
            struct area line = cut_top(&area, 25);

            fill_circle(line.x + 5, line.y + 12, 3, shown == 0 ? theme.accent : theme.faint);
            text_in(area_of(line.x + 18, line.y, line.w - 18, line.h), shown == 0 ? FONT_BODY_MEDIUM : FONT_BODY, 14,
                    shown == 0 ? theme.text : theme.soft, ALIGN_LEFT, text);
            shown++;
        }
    }
    if (shown == 0) {
        ui_empty(area, ICON_RADIO, "Quiet so far", "What happens on the track is reported here.");
    }
}

static void lap_chart(struct area area)
{
    int laps = laps_to_run > 1 ? laps_to_run : 1, places = in_order > 1 ? in_order : 2, i, lap;
    static float points[CAR_LAPS * 2];
    struct area names;

    if (!is_race() || leader_lap < 2) {
        ui_empty(area, ICON_CHART_LINE, "No laps to show yet", "The places of all cars, lap by lap, in the race.");
        return;
    }
    names = cut_right(&area, 60);
    cut_left(&area, 6);
    for (i = in_order - 1; i >= 0; i--) {
        int car = order[i], count = 0, is_own = is_player(cars[car].team), end = -1;

        for (lap = 1; lap < CAR_LAPS && lap < cars[car].lap; lap++) {
            int place = lap_positions[car * CAR_LAPS + lap];

            if (place >= places) {
                break;
            }
            points[count * 2] = area.x + (lap - 1) * area.w / (laps > 1 ? laps - 1 : 1);
            points[count * 2 + 1] = area.y + 6 + place * (area.h - 12) / (places - 1);
            count++;
            end = place;
        }
        if (count > 1) {
            draw_path(points, count, 0, is_own ? 3.0f : 1.6f, is_own || looked_at == car ? team_colour(cars[car].team)
                                                                                         : fade(team_colour(cars[car].team), 0.5f));
        }
        if (is_own && end >= 0) {
            text_in(area_of(names.x + 8, points[count * 2 - 1] - 9, names.w - 8, 18), FONT_NARROW_BOLD, 13,
                    team_colour(cars[car].team), ALIGN_LEFT, form("%d", car_number(car)));
        }
    }
}

static void speed_trace(struct area area)
{
    int car = looked_at >= 0 ? looked_at : focus_car, i, line;
    static float points[280 * 2];
    int count = car >= 0 ? cars[car].sample_count : 0;
    struct area legend = cut_top(&area, 22);
    float x = legend.x;

    if (car < 0 || count < 2) {
        ui_empty(area, ICON_GAUGE, "No speeds yet", "The speed of a car round the lap.");
        return;
    }
    count = count > 280 ? 280 : count;
    x += text_at(x, legend.y, FONT_BODY_BOLD, 13.5f, theme.text, driver_text(cars[car].driver)) + 18;
    fill(area_of(x, legend.y + 8, 14, 3), theme.accent);
    x += 20 + text_at(x + 20, legend.y, FONT_BODY, 13, theme.soft, "This lap") + 14;
    fill(area_of(x, legend.y + 8, 14, 3), theme.best);
    text_at(x + 20, legend.y, FONT_BODY, 13, theme.soft, "Best lap");
    for (line = 0; line < 2; line++) {
        const unsigned char *speeds = line == 0 ? cars[car].best_speed : cars[car].lap_speed;
        int shown = 0, highest = 1;

        for (i = 0; i < 280; i++) {
            highest = cars[car].best_speed[i] > highest ? cars[car].best_speed[i] : highest;
            highest = cars[car].lap_speed[i] > highest ? cars[car].lap_speed[i] : highest;
        }
        for (i = 0; i < 280; i++) {
            if (speeds[i] != 0) {
                points[shown * 2] = area.x + i * area.w / 280;
                points[shown * 2 + 1] = area.y + area.h - 4 - speeds[i] * (area.h - 8) / highest;
                shown++;
            }
        }
        if (shown > 1) {
            draw_path(points, shown, 0, line == 0 ? 1.6f : 2.4f, line == 0 ? theme.best : theme.accent);
        }
    }
}

/* A tab about one car: the one looked at, or the player's when it has to be one of theirs. */
static int tab_car(struct area *head, int only_own)
{
    int car = looked_at >= 0 && (!only_own || is_player(cars[looked_at].team)) ? looked_at : focus_car;

    if (car >= 0 && car < CARS && cars[car].driver >= 0) {
        text_in(cut_right(head, 230), FONT_BODY_BOLD, 14, theme.text, ALIGN_RIGHT, driver_text(cars[car].driver));
        return car;
    }
    return -1;
}

static int shown; /* a tab below the map */

static void below_map(struct area area)
{
    static const char *const names[] = {"Messages", "Lap chart", "Speed", "Lap times", "Condition"};
    struct area head;
    int car;
    int clicked;

    fill(area, theme.panel);
    fill(area_of(area.x, area.y, area.w, 1), theme.line);
    area = inset(area, 18, 8);
    head = cut_top(&area, 34);
    car = shown >= 3 ? tab_car(&head, shown == 4) : -1;
    clicked = ui_tabs(head, names, 5, shown);
    if (clicked >= 0) {
        shown = clicked;
    }
    cut_top(&area, 8);
    if (shown == 0) {
        messages(area);
    } else if (shown == 1) {
        lap_chart(area);
    } else if (shown == 2) {
        speed_trace(area);
    } else if (car < 0) {
        ui_empty(area, ICON_TIMER, "No car chosen", "Click one in the list or on the map.");
    } else if (shown == 3) {
        lap_times_of(area, car);
    } else {
        condition_of(area, car);
    }
}

/* The player's cars ------------------------------------------------------------------------------------------------- */

static void strategy_slider(struct area area, int car, int which, const char *name, const char *low, const char *high)
{
    int now = (&cars[car].pace)[which];
    float value = now / 45.0f;

    ui_label(cut_left(&area, 70), name);
    if (car_is_running(car)) {
        if (ui_slider(area_of(area.x, area.y, area.w - 66, area.h), &value)) {
            give_order(car, PACE + which, (int)(value * 45 + 0.5f));
        }
        ui_tip(form("%s \x96 %s", low, high));
        fill(area_of(area.x + (area.w - 66) * NEUTRAL / 45, area.y + area.h - 4, 2, 4), theme.faint);
    }
    text_in(cut_right(&area, 58), FONT_BODY_MEDIUM, 12.5f, now > NEUTRAL + 4 ? theme.warn : theme.soft, ALIGN_RIGHT,
            now < NEUTRAL - 4 ? low : now > NEUTRAL + 4 ? high : "Normal");
}

static void stops(struct area area, int car)
{
    int i, is_next = 1;

    ui_label(cut_left(&area, 70), "Stops");
    for (i = 0; i < 4; i++) {
        struct area slot = column(area, i, 4, 6);
        int lap = cars[car].pit_lap[i];

        if (lap != 0xff) {
            float half = slot.w / 2;

            fill_round(slot, 6, theme.raised);
            if (ui_repeat(area_of(slot.x, slot.y, half, slot.h)) && lap > cars[car].lap + 1) {
                give_order(car, STOP_LAP + i, lap - 1);
            }
            ui_tip(form("Stop %d is on lap %d. Click left for earlier, right for later.", i + 1, lap));
            if (ui_repeat(area_of(slot.x + half, slot.y, half, slot.h)) && lap < cars[car].lap_target) {
                give_order(car, STOP_LAP + i, lap + 1);
            }
            ui_tip(form("Stop %d is on lap %d. Click left for earlier, right for later.", i + 1, lap));
            draw_icon(ICON_MINUS, slot.x + 3, slot.y + slot.h / 2 - 6, 12, theme.soft);
            draw_icon(ICON_PLUS, slot.x + slot.w - 15, slot.y + slot.h / 2 - 6, 12, theme.soft);
            number_in(slot, FONT_NARROW_BOLD, 15, theme.text, ALIGN_CENTRE, form("%d", lap));
        } else if (is_next && car_is_running(car)) {
            is_next = 0;
            if (ui_icon_button(slot, ICON_PLUS, "Plan another stop")) {
                give_order(car, ADD_STOP + i, -1);
            }
        }
    }
}

static void own_car(struct area area, int car)
{
    struct car *is = &cars[car];
    struct tyre_set *tyres = &is->tyres[is->tyre_set & 7];
    int place = place_of_car(car), fuel = is->fuel_laps < 0 ? 0 : is->fuel_laps, is_out;
    int condition = tyres->condition > 100 ? 100 : tyres->condition < 0 ? 0 : tyres->condition;
    struct area line, face;
    colour of;
    const char *state = state_text(car, &of);

    is_out = is->state == CAR_OUT || is->state == CAR_FINISHED || is->status >= STATUS_NOT_RUNNING;
    fill_round(area, 10, theme.panel);
    if (focus_car == car) {
        frame_round(area, 10, 1.5f, fade(theme.accent, 0.8f));
    }
    area = inset(area, 14, 12);
    line = cut_top(&area, 56);
    face = cut_left(&line, 46);
    draw_portrait(is->driver, face, 6);
    cut_left(&line, 12);
    if (place >= 0 && (is_race() || best_time(car) > 0)) {
        text_in(cut_right(&line, 64), FONT_DISPLAY, 34, theme.text, ALIGN_RIGHT, form("P%d", place + 1));
    }
    text_in(cut_top(&line, 28), FONT_NARROW_BOLD, 19, theme.text, ALIGN_LEFT, form("%d  %s", car_number(car), driver_text(is->driver)));
    text_in(line, FONT_BODY_MEDIUM, 13.5f, of, ALIGN_LEFT, state);
    cut_top(&area, 10);

    line = cut_top(&area, 40);
    face = column(line, 0, 3, 14);
    ui_label(cut_top(&face, 16), "Fuel");
    text_in(cut_top(&face, 18), FONT_BODY_BOLD, 13.5f, fuel <= 3 && is_race() ? theme.bad : theme.text, ALIGN_LEFT,
            form("%d lap%s", fuel, fuel == 1 ? "" : "s"));
    ui_bar(area_of(face.x, face.y + 1, face.w, 4), is->fuel_capacity > 0 ? (float)fuel / is->fuel_capacity : 0,
           fuel <= 3 && is_race() ? theme.bad : theme.accent);
    face = column(line, 1, 3, 14);
    ui_label(cut_top(&face, 16), "Tyres");
    text_in(cut_top(&face, 18), FONT_BODY_BOLD, 13.5f, condition < 30 ? theme.bad : theme.text, ALIGN_LEFT, form("%d%%", condition));
    ui_bar(area_of(face.x, face.y + 1, face.w, 4), condition / 100.0f,
           condition < 30 ? theme.bad : condition < 55 ? theme.warn : theme.good);
    face = column(line, 2, 3, 14);
    ui_label(cut_top(&face, 16), is_race() ? "Last lap" : "Best lap");
    number_in(cut_top(&face, 18), FONT_BODY_BOLD, 13.5f, car == fastest_car() ? theme.best : theme.text, ALIGN_LEFT,
              time_text(is_race() ? last_time(car) : best_time(car)));
    cut_top(&area, 10);

    line = cut_bottom(&area, 36);
    if (!is_out) {
        int in_garage = is->state == CAR_IN_GARAGE;

        if (in_garage) {
            if (ui_button(column(line, 0, 2, 8), BUTTON_MAIN, ICON_FLAG_TRIANGLE_RIGHT, "Send out")) {
                give_order(car, SEND_OUT, -1);
            }
            if (ui_button(column(line, 1, 2, 8), BUTTON_PLAIN, ICON_WRENCH, "Garage")) {
                give_order(car, CALL_IN, -1);
            }
            ui_tip("Tyres, fuel, repairs and set-up");
        } else {
            if (ui_button(column(line, 0, 2, 8), is->pit_request == 1 ? BUTTON_MAIN : BUTTON_PLAIN, ICON_WRENCH,
                          is->pit_request == 1 ? "Stay out" : "Call in")) {
                give_order(car, CALL_IN, -1);
            }
            ui_tip(is->pit_request == 1 ? "Take back the call to the pits" : "Come to the pits at the end of this lap");
            if (ui_button(column(line, 1, 2, 8), BUTTON_PLAIN, ICON_RADIO, is->orders > 0 && is->orders < 9 ? txt(0x2134 + is->orders) : "Orders")) {
                give_order(car, ORDERS, -1);
            }
        }
        if (area.h >= 84 && !in_garage) {
            strategy_slider(cut_top(&area, 26), car, 0, "Pace", "Careful", "Attack");
            strategy_slider(cut_top(&area, 26), car, 1, "Engine", "Save fuel", "Rich");
            strategy_slider(cut_top(&area, 26), car, 2, "Tyres", "Save", "Push");
        }
        if (is_race() && !is_test() && area.h >= 30) {
            cut_top(&area, 4);
            stops(cut_top(&area, 28), car);
        }
    } else {
        text_in(line, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, form("%d of %d laps driven", is->lap > 0 ? is->lap - 1 : 0, is->lap_target));
    }
}

static void own_cars(struct area area)
{
    int team = race_team >= 0 && race_team < PLAYED_TEAMS ? race_team : player_team, seat, count = 0, shown[3];
    float height;

    fill(area_of(area.x, area.y, 1, area.h), theme.line);
    area = inset(area, 12, 12);
    for (seat = 0; seat < 3; seat++) {
        if (takes_part(team * 3 + seat) && (seat < 2 || is_test() || cars[team * 3 + seat].state != CAR_IN_GARAGE)) {
            shown[count++] = team * 3 + seat;
        }
    }
    if (count == 0) {
        ui_empty(area, ICON_CAR, "None of your cars takes part", NULL);
        return;
    }
    height = (area.h - (count - 1) * 12) / count;
    height = height > 312 ? 312 : height;
    for (seat = 0; seat < count; seat++) {
        own_car(area_of(area.x, area.y + seat * (height + 12), area.w, height), shown[seat]);
    }
}

static void race(struct area area)
{
    struct area middle, low;

    if (race_starts_itself && (session_started || !is_race())) {
        race_starts_itself = 0;
    } else if (race_starts_itself && stage_can_value(GO_OR_STOP)) {
        give_order(-1, GO_OR_STOP, -1);
    }

    find_order();
    if (looked_at >= 0 && place_of_car(looked_at) < 0) {
        looked_at = -1;
    }
    top_bar(cut_top(&area, 64));
    tower(cut_left(&area, 304));
    own_cars(cut_right(&area, 356));
    middle = area;
    low = cut_bottom(&middle, middle.h * 0.3f < 196 ? 196 : middle.h * 0.3f);
    below_map(low);
    map(middle);
    if (shown == 0) { /* where the messages leave room */
        pit_board(low);
    }
}

/* A film from the track, or the weather when it turns. The race waits, and goes on when it ends or at a click. */
static void report(struct area area)
{
    static const unsigned char texts[] = {0, 0, 1, 0, 1, 1, 2, 3, 4, 5, 6}; /* from 0x241e; choose_tv_event */
    int kind = tv_report, at = shown_tv_event > 0 ? shown_tv_event - 1 : 0, car = tv_events[at].car, other = tv_events[at].other_car;
    struct area card, line;

    if (ui_press(area_of(0, 0, ui.width, ui.height)) || ui_key(0x0D) || ui_key(0x1B) || ui_key(0x20)) {
        stage_press(0);
    }
    if (kind == 0x14) {
        colour of;
        const char *state = track_state(&of);

        card = centred(area_of(0, 0, ui.width, ui.height), 420, 230);
        shadow(card, 12, 30, 0.6f);
        fill_round(card, 12, theme.panel);
        draw_icon_in(weather_icon(target_weather), area_of(card.x, card.y + 24, card.w, 80), 64, theme.text);
        text_in(area_of(card.x, card.y + 116, card.w, 34), FONT_NARROW_BOLD, 26, theme.text, ALIGN_CENTRE,
                form("%s ahead", weather_text(target_weather)));
        text_in(area_of(card.x, card.y + 154, card.w, 26), FONT_BODY_MEDIUM, 16, of, ALIGN_CENTRE, state);
        return;
    }
    card = centred(area_of(0, 0, ui.width, ui.height), 640, 456);
    shadow(card, 12, 30, 0.6f);
    fill_round(card, 12, theme.panel);
    line = cut_bottom(&card, 56);
    stage_game_picture(card, area_of(0x9b, 0x53, 320, 200));
    if (kind < 1 || kind > 10 || car < 0 || car >= CARS) {
        return;
    }
    line = inset(line, 18, 0);
    if (kind == 1 || kind == 3) {
        car = other >= 0 && other < CARS ? other : car;
    }
    fill(centred(cut_left(&line, 6), 6, 28), team_colour(cars[car].team));
    cut_left(&line, 14);
    text_in(line, FONT_NARROW_BOLD, 22, theme.text, ALIGN_LEFT,
            kind == 6 && other >= 0 && other < CARS ? form(txt(0x241e + texts[kind]), driver_text(cars[car].driver), driver_text(cars[other].driver))
                                                    : form(txt(0x241e + texts[kind]), driver_text(cars[car].driver), ""));
    text_in(line, FONT_BODY, 13.5f, theme.faint, ALIGN_RIGHT, "Click to go on");
}

/* The page for both cars of a team: the race above has them side by side. */
static void two_cars(struct area area)
{
    fill(area, theme.back);
    stage_press_value(1); /* back to the race */
}

const struct screen race_screens[] = {{draw_two_cars_page, SCREEN_WHOLE, two_cars}, {draw_race_page, SCREEN_WHOLE, race}, {draw_tv_report_panel, SCREEN_PANEL, report}, {0}};
