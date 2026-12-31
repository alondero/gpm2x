/* Test sessions: the circuit, the runs, and what the driver and the chief mechanic think of the car. Between races the pages
 * about the car open the two reports as well. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../trackmap.h"
#include "art.h"
#include "garage.h"
#include "testing.h"

#define TESTING 7
#define TRACKS 20

extern unsigned char chosen_circuit, cheats_on;
extern char weather_now;
extern int page_draw, testing_car, test_seat, test_team, testing_costs[][21];
void draw_choose_circuit_page(), draw_testing_page(), draw_test_report_page(), draw_post_test_report_page(),
    draw_drivers_report_page(), draw_mechanics_report_page();
int can_test_at_circuit(int team, unsigned int track);
unsigned int cost_of_testing(int team, unsigned int track);
void test_tyres_chosen(char compound);
void training_area_chosen(char area);
int driver_can_report(unsigned int team, int seat);
unsigned int wing_angle_for_weather(void);
unsigned int wing_reference_angle(void);
int top_gear_is_wrong(int team, int seat);
int gear_ratio_error(int team, int seat);
int chassis_is_too_heavy(int team, int seat);
unsigned int centre_of_gravity_error(int team, int seat);
unsigned int brake_balance_error(int team, int seat);
unsigned int tyre_pressure_error(int team, int seat);
int ideal_suspension(int setting, int quickness, int wheel);
int is_setup_known(int team, int seat, int item);
int gearbox_is_strong_enough(int team, int seat, int horsepower);
int cooling_is_good_enough(int team, int seat);
int driver_aids_are_outdated(int team, int seat);

/* Choosing the circuit --------------------------------------------------------------------------------------------------- */

static void record(struct area *area, const char *label, int minutes, int seconds, int fraction, const char *driver)
{
    int is_set = strncmp(driver, txt(0x384), 10) != 0 && minutes != 9999;

    ui_pair(cut_top(area, 26), label, is_set ? lap_text(minutes, seconds, fraction) : "Not set yet");
    if (is_set) {
        text_in(cut_top(area, 20), FONT_BODY, 13, theme.soft, ALIGN_RIGHT, trimmed(driver));
    }
}

static void choose_circuit(struct area area)
{
    int chosen = chosen_circuit < TRACKS ? chosen_circuit : 0, is_test = page_context == TESTING, i, cost = 0, can;
    const struct track *track = &tracks[chosen];
    struct area foot = foot_of(&area), side = cut_right(&area, area.w < 1200 ? 280 : 330), inside, line;

    can = !is_test || can_test_at_circuit(player_team, chosen);
    if (is_test) {
        cost = (int)cost_of_testing(player_team, chosen);
    } else {
        for (i = 0; i < 16; i++) {
            if (track->country >= 0 && rules.season_tracks[i] < TRACKS) {
                cost += testing_costs[track->country][rules.season_tracks[i]];
            }
        }
    }
    if (ui_button_if(can, cut_right(&foot, 240), BUTTON_MAIN, is_test ? ICON_TIMER : ICON_CHECK, is_test ? "Test here" : "Choose this circuit")) {
        stage_press(1);
    }
    cut_right(&foot, 12);
    if (ui_button(cut_right(&foot, 120), BUTTON_QUIET, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_press(2);
    }
    text_in(foot, FONT_BODY, 14, theme.soft, ALIGN_LEFT, is_test
            ? "Testing at home is far cheaper. Circuits still to come this season are closed for tests."
            : "The home circuit decides what travelling costs the team.");
    cut_right(&area, 20);
    for (i = 0; i < TRACKS; i++) {
        struct area tile = column(area_of(area.x, area.y + (i / 5) * ((area.h - 36) / 4 + 12), area.w, (area.h - 36) / 4), i % 5, 5, area.w < 850 ? 8 : 12), name;
        int is_open = !is_test || can_test_at_circuit(player_team, i);

        if (ui_press(tile) && is_open) {
            stage_press(3 + i);
        }
        fill_round(tile, 8, i == chosen ? blend(theme.panel, theme.accent, 0.22f) : ui_is_hot() && is_open ? theme.hover : theme.panel);
        if (i == chosen || ui_has_focus()) {
            frame_round(tile, 8, 2, i == chosen ? theme.accent : theme.text);
        }
        if (!is_open) {
            ui_tip("Closed for tests until its race is over");
        }
        inside = inset(tile, 8, 8);
        name = cut_bottom(&inside, 22);
        draw_track_line(i, inset(inside, 6, 4), 2.5f, !is_open ? theme.hover : i == chosen ? theme.text : theme.soft);
        draw_flag_of(tracks[i].country, name.x, name.y + 6, 11);
        cut_left(&name, 22);
        text_in(name, FONT_BODY_MEDIUM, 13, is_open ? theme.text : theme.faint, ALIGN_LEFT, trimmed(tracks[i].name));
        if (!is_open) {
            draw_icon(ICON_LOCK, tile.x + tile.w - 24, tile.y + 10, 14, theme.faint);
        } else if (is_test && teams[player_team].home_circuit == i) {
            draw_icon(ICON_HOUSE, tile.x + tile.w - 26, tile.y + 10, 16, theme.accent);
        }
    }
    fill_round(side, 10, theme.panel);
    inside = inset(side, 20, 20);
    text_in(cut_top(&inside, 40), FONT_DISPLAY, 32, theme.text, ALIGN_LEFT, trimmed(track->name));
    line = cut_top(&inside, 24);
    draw_flag_of(track->country, line.x, line.y + 4, 15);
    cut_left(&line, 32);
    text_in(line, FONT_BODY_MEDIUM, 14.5f, theme.soft, ALIGN_LEFT, form("%s \xB7 %d laps", country_text(track->country), track->laps));
    line = cut_bottom(&inside, 64);
    ui_stat(line, is_test ? "Costs" : "Travelling in a season", money(cost), is_test ? form("and %s for every lap", money(2000)) : NULL,
            is_test && cost > (int)teams[player_team].cash ? theme.bad : 0);
    cut_bottom(&inside, 14);
    line = cut_bottom(&inside, 126);
    record(&line, "Qualifying record", track->qualifying_record_minutes, track->qualifying_record_seconds,
           track->qualifying_record_fraction, track->qualifying_record_driver);
    record(&line, "Lap record", track->lap_record_minutes, track->lap_record_seconds, track->lap_record_fraction, track->lap_record_driver);
    ui_pair(cut_top(&line, 26), "Last winner", trimmed(track->last_winner)[0] != 0 ? trimmed(track->last_winner) : "-");
    draw_circuit(chosen, inset(inside, 6, 16), 8);
}

/* Between the runs ----------------------------------------------------------------------------------------------------- */

static const char *run_time(const struct test_run *run)
{
    return *(const unsigned short *)&run->was_completed == 0 || run->time.minutes == 9999 ? "No time"
           : lap_text(run->time.minutes, run->time.seconds, run->time.fraction);
}

static int run_count(void)
{
    int count = teams[player_team].test_count;

    return count < 0 ? 0 : count > 12 ? 12 : count;
}

/* The fastest one, or -1. */
static int best_run(void)
{
    int i, best = -1, best_time = 0;

    for (i = 0; i < run_count(); i++) {
        const struct test_run *run = &teams[player_team].tests[i];
        int time = (run->time.minutes * 60 + run->time.seconds) * 1000 + run->time.fraction;

        if (run->was_completed != 0 && run->time.minutes != 9999 && (best < 0 || time < best_time)) {
            best = i;
            best_time = time;
        }
    }
    return best;
}

static const char *remark_text(const struct test_remark *remark)
{
    return trimmed(form(txt(remark->text), component_text(remark->component)));
}

/* The runs of this session. shown: how many remarks of the last one. */
static void run_list(struct area area, int shown)
{
    const float widths[] = {28, area.w < 700 ? 140 : 170, area.w < 700 ? 74 : 100, area.w < 700 ? 74 : 110, 0};
    static const char *const heads[] = {"No.", "Driver", "Best lap", "Set-up", "What he says"};
    struct area cells[5], list;
    int i, k, count = run_count(), best = best_run();
    float tall = 0, y;

    ui_columns(inset(cut_top(&area, 24), 12, 0), widths, 5, 14, cells);
    for (i = 0; i < 5; i++) {
        text_in(cells[i], FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_LEFT, heads[i]);
    }
    for (i = 0; i < count; i++) {
        k = teams[player_team].tests[i].remark_count;
        k = i < count - 1 || k < 1 ? 1 : k > shown ? shown : k;
        tall += 36 + (k - 1) * 22;
    }
    list = ui_scroll(area, tall);
    y = list.y;
    for (i = count - 1; i >= 0; i--) { /* the last one first */
        const struct test_run *run = &teams[player_team].tests[i];
        int lines = i < count - 1 || run->remark_count < 1 ? 1 : run->remark_count > shown ? shown : run->remark_count;
        struct area row = area_of(list.x, y, list.w, 34 + (lines - 1) * 22.0f);

        y += row.h + 2;
        ui_row(row, i, i == count - 1, 0);
        ui_columns(area_of(row.x + 12, row.y, row.w - 24, 34), widths, 5, 14, cells);
        number_in(cells[0], FONT_BODY, 14, theme.soft, ALIGN_LEFT, form("%d", i + 1));
        text_in(cells[1], FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, run->driver >= 0 && run->driver < 78 ? driver_text(run->driver) : "-");
        number_in(cells[2], FONT_BODY_BOLD, 14.5f, i == best ? theme.best : theme.text, ALIGN_LEFT, run_time(run));
        text_in(cells[3], FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, run->setup_name[0] == '?' ? "Not saved" : form("%.10s", run->setup_name));
        if (run->was_completed == 0) {
            text_in(cells[4], FONT_BODY, 13.5f, theme.bad, ALIGN_LEFT, "The run was not finished");
            continue;
        }
        for (k = 0; k < lines && k < run->remark_count && k < 4; k++) {
            text_in(area_of(cells[4].x, cells[4].y + k * 22, cells[4].w, 34), FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT,
                    remark_text(&run->remarks[k]));
        }
    }
    ui_scroll_end();
    if (count == 0) {
        ui_empty(area, ICON_TIMER, "No runs yet", "Choose laps, tyres and what to work on, then send the car out.");
    }
}

static void leave_testing_page(int unused)
{
    (void)unused;
    use_control(5);
    use_control(1);
}

static void choose_tyres(int choice)
{
    test_tyres_chosen((char)choice);
}

static void choose_focus(int choice)
{
    training_area_chosen((char)choice);
}

static void testing(struct area area)
{
    static const char *const compounds[] = {"Dry", "Wet"};
    static const struct {
        enum ui_icon icon;
        const char *text;
    } aims[] = {{ICON_MINUS, "Nothing special"}, {ICON_CAR, "The car's performance"}, {ICON_USER, "The driver's skill"},
                {ICON_WRENCH, "Pit stops"}, {ICON_FLAG, "A full race distance"}, {ICON_PACKAGE, "New parts and aids"}};
    const struct team *team = &teams[player_team];
    struct area foot = foot_of(&area), left, inside, line, corner;
    int laps = atoi(stage_field(9)), change, i, driver = -1, wanted, cost;
    int car = testing_car >= 0 && testing_car < 39 ? testing_car : 0;
    float value;

    if (foot_button(&foot, BUTTON_MAIN, ICON_FLAG, "Start the run")) {
        stage_press(7);
    }
    if (foot_button(&foot, BUTTON_PLAIN, ICON_SLIDERS_HORIZONTAL, "Set-up")) {
        stage_press(4);
    }
    if (foot_button(&foot, BUTTON_PLAIN, ICON_STETHOSCOPE, "Reports on the car")) {
        stage_press(5);
    }
    if (ui_button(cut_left(&foot, 160), BUTTON_QUIET, ICON_LOG_OUT, "Leave testing")) {
        stage_call(leave_testing_page, 0);
    }
    if (test_seat >= 0 && test_seat < 3) {
        driver = season_driver(player_team, test_seat);
    }
    left = cut_left(&area, area.w < 1200 ? 340 : 420);
    cut_left(&area, 20);
    inside = ui_card_with(left, "The next run", &corner);
    if (text_link(cut_right(&corner, 90), "Next driver")) {
        stage_press(8);
    }
    line = cut_top(&inside, 78);
    if (driver >= 0) {
        draw_portrait(driver, cut_left(&line, 66), 8);
        cut_left(&line, 16);
        line = centred(line, line.w, 48);
        text_in(cut_top(&line, 26), FONT_NARROW_BOLD, 21, theme.text, ALIGN_LEFT, driver_text(driver));
        text_in(line, FONT_BODY, 14, theme.soft, ALIGN_LEFT, seat_text(test_seat));
    }
    cut_top(&inside, 16);
    line = cut_top(&inside, 34);
    text_in(cut_left(&line, 100), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, "Laps");
    change = ui_stepper(cut_right(&line, 130), form("%d", laps), laps > 1, laps < 100);
    if (change != 0) {
        stage_press(change > 0 ? 10 : 11);
    }
    value = laps / 100.0f;
    if (ui_set_slider(cut_top(&inside, 30), &value)) {
        wanted = (int)(value * 100 + 0.5f);
        wanted = wanted < 3 ? 3 : wanted;
        if (wanted != laps) {
            stage_text(9, form("%d", wanted));
        }
    }
    cost = (int)(value * 100 + 0.5f);
    text_in(cut_top(&inside, 20), FONT_BODY, 13, theme.soft, ALIGN_LEFT, form("%d %s cost %s", cost, cost == 1 ? "lap" : "laps", money(cost * 2000)));
    cut_top(&inside, 12);
    line = cut_top(&inside, 38);
    text_in(cut_left(&line, 100), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, "Tyres");
    i = cars[car].tyres[0].compound == 6;
    change = ui_segments(cut_right(&line, 200), compounds, 2, i);
    if (change >= 0 && change != i) {
        stage_call(choose_tyres, change);
    }
    cut_top(&inside, 14);
    text_in(cut_top(&inside, 24), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, "Work on");
    cut_top(&inside, 4);
    inside = ui_scroll(inside, 6 * 36.0f);
    for (i = 0; i < 6; i++) {
        line = area_of(inside.x, inside.y + i * 36, inside.w, 34);
        if (ui_row(line, 0, team->training_area == i, 1) && team->training_area != i) {
            stage_call(choose_focus, i);
        }
        draw_icon_in(aims[i].icon, cut_left(&line, 44), 17, team->training_area == i ? theme.accent : theme.soft);
        text_in(line, FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT, aims[i].text);
    }
    ui_scroll_end();

    left = cut_top(&area, 150);
    cut_top(&area, 20);
    fill_round(left, 10, theme.panel);
    inside = inset(left, 24, 18);
    draw_circuit(track_number >= 0 && track_number < TRACKS ? track_number : 0, cut_right(&inside, 200), 6);
    text_in(cut_top(&inside, 44), FONT_DISPLAY, 36, theme.text, ALIGN_LEFT, trimmed(session_track.name));
    line = cut_top(&inside, 24);
    draw_icon_in(weather_icon(weather_now), cut_left(&line, 24), 18, theme.info);
    cut_left(&line, 8);
    text_in(line, FONT_BODY_MEDIUM, 14.5f, theme.soft, ALIGN_LEFT, weather_text(weather_now));
    i = best_run();
    text_in(cut_bottom(&inside, 24), FONT_BODY, 14, theme.soft, ALIGN_LEFT, i < 0 ? form("Time for %d runs", 12 - run_count())
            : form("Fastest: %s in %s \xB7 time for %d more", driver_text(team->tests[i].driver), run_time(&team->tests[i]), 12 - run_count()));
    inside = ui_card_with(area, "Runs today", &corner);
    if (run_count() > 0 && text_link(cut_right(&corner, 100), "Full report")) {
        stage_press(6);
    }
    run_list(inset(inside, -8, 0), 3);
}

static void test_report(struct area area)
{
    struct area foot = foot_of(&area);

    if (foot_button(&foot, BUTTON_MAIN, ICON_CHECK, "Done")) {
        stage_press(1);
    }
    run_list(ui_card(area, "All runs of this session"), 4);
}

/* After the last run: what it was good for, and what the others did. */
static void after_testing(struct area area)
{
    static const char *const gains[] = {"The car's performance", "The drivers' skill", "Pit stop times", "Knowledge of the circuit",
                                        "Endurance of driver and car", "All car improvements were checked"};
    struct area foot = foot_of(&area), left = cut_left(&area, area.w * 0.42f), inside, line;
    int i, count = 0, has_failed = teams[player_team].test_went_wrong != 0, programme = test_results[player_team].programme;

    if (foot_button(&foot, BUTTON_MAIN, ICON_CHECK, "Done")) {
        stage_press(1);
    }
    cut_left(&area, 20);
    inside = ui_card(left, has_failed ? "The session did not work out" : "What the session was good for");
    for (i = 0; i < 6; i++) {
        if ((programme & 1 << i) != 0) {
            line = row_of(inside, count++, 40, 6);
            draw_icon_in(has_failed ? ICON_CIRCLE_X : ICON_CIRCLE_CHECK, cut_left(&line, 34), 20, has_failed ? theme.bad : theme.good);
            text_in(line, FONT_BODY_MEDIUM, 15, theme.text, ALIGN_LEFT, gains[i]);
        }
    }
    if (count == 0) {
        ui_empty(inside, ICON_CHART_LINE, "Only data", "The team did not work on anything special.");
    }
    inside = ui_card(area, "Fastest laps");
    for (i = 0; i < 4; i++) {
        const struct test_result *result = &test_results[i];

        line = row_of(inside, i, 52, 8);
        if (result->team >= PLAYED_TEAMS) {
            continue;
        }
        ui_row(line, i, i == 0, 0);
        cut_left(&line, 16);
        fill_round(centred(cut_left(&line, 6), 4, 28), 2, team_colour(result->team));
        cut_left(&line, 14);
        number_in(cut_right(&line, 130), FONT_NARROW_BOLD, 21, theme.text, ALIGN_CENTRE,
                  result->minutes == 9999 ? "No time" : lap_text(result->minutes, result->seconds, result->fraction));
        line = centred(line, line.w, 42);
        text_in(cut_top(&line, 22), FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, result->driver < 78 ? driver_text(result->driver) : "-");
        text_in(line, FONT_BODY, 13, theme.soft, ALIGN_LEFT, team_text(result->team));
    }
}

/* The two reports on the car ------------------------------------------------------------------------------------------- */

enum verdict { UNKNOWN, FINE, NEARLY, WRONG };

/* The texts of the game end every line with this sign. */
static const char *plain(const char *text)
{
    char kept[300];
    int i;

    snprintf(kept, sizeof(kept), "%s", text);
    for (i = 0; kept[i] != 0; i++) {
        if (kept[i] == '~') {
            kept[i] = ' ';
        }
    }
    return trimmed(form("%s", kept));
}

/* 1 too low, 2 too high, 3 not far off, 0 right. */
static int wing_error(int angle, int best, int can_tell)
{
    int most = can_tell ? 0 : 5;

    return angle == best ? 0 : angle < best - most ? 1 : angle > best + most ? 2 : 3;
}

static enum verdict drivers_opinion(int team, int seat, int item, const char **text)
{
    const struct chassis *car = &chassis[team][seat];
    int can_tell = driver_can_report(team, seat), driver = season_driver(team, seat), front, rear, error, i;
    const char *hard[4], *soft[4];
    int too_hard = 0, too_soft = 0;

    *text = plain(txt(0x3ab6));
    if (cheats_on == 0 && !is_setup_known(team, seat, item)) {
        *text = "Has to be tested before I can say";
        return UNKNOWN;
    }
    switch (item) {
    case 0:
        front = wing_error(car->front_wing, wing_angle_for_weather(), can_tell);
        rear = wing_error(car->rear_wing, wing_reference_angle(), can_tell);
        if (rear == 1 || rear == 2) {
            *text = plain(txt(rear == 1 ? 0x2426 : 0x23bb));
            return WRONG;
        }
        if (front == 1 || front == 2) {
            *text = plain(txt(front == 1 ? 0x2427 : 0x23ba));
            return WRONG;
        }
        if (front == 3 || rear == 3) {
            *text = plain(txt(0x3b94));
            return NEARLY;
        }
        return FINE;
    case 1:
        if (top_gear_is_wrong(team, seat) <= 0) {
            return FINE;
        }
        error = can_tell ? gear_ratio_error(team, seat) : 0;
        *text = plain(txt(error == 1 ? 0x3b5a : error == 2 ? 0x3b59 : error == 3 ? 0x3b5b : 0x242e));
        return WRONG;
    case 2:
        if (chassis_is_too_heavy(team, seat) == 1) {
            *text = plain(txt(0x23b5));
            return WRONG;
        }
        error = centre_of_gravity_error(team, seat);
        if (error != 1 && error != 2) {
            return FINE;
        }
        *text = plain(txt(!can_tell ? 0x3b8b : error == 1 ? 0x23b8 : 0x23b9));
        return WRONG;
    case 3:
        error = brake_balance_error(team, seat);
        if (error != 1 && error != 2) {
            return FINE;
        }
        *text = plain(txt(!can_tell ? 0x3b8c : error == 1 ? 0x23b6 : 0x23b7));
        return WRONG;
    case 4:
        error = tyre_pressure_error(team, seat);
        if (error != 1 && error != 2) {
            return FINE;
        }
        *text = plain(txt(!can_tell ? 0x3b8d : error == 1 ? 0x2435 : 0x2434));
        return WRONG;
    default:
        if (driver < 0) {
            *text = plain(txt(0x3acd));
            return UNKNOWN;
        }
        for (i = 0; i < 4; i++) {
            int best = ideal_suspension(current_track.suspension, drivers[driver].quickness, i);

            if (car->suspension[i] > best) {
                hard[too_hard++] = txt(0x3ac4 + i);
            } else if (car->suspension[i] < best) {
                soft[too_soft++] = txt(0x3ac4 + i);
            }
        }
        for (i = too_hard; i < 4; i++) {
            hard[i] = "";
        }
        for (i = too_soft; i < 4; i++) {
            soft[i] = "";
        }
        if (too_hard + too_soft == 0) {
            return FINE;
        }
        *text = plain(form("%s %s", too_hard > 0 ? form(txt(0x3ba0 + too_hard), hard[0], hard[1], hard[2], hard[3]) : "",
                           too_soft > 0 ? form(txt(too_soft == 4 ? 0x3ba0 : 0x3b9c + too_soft), soft[0], soft[1], soft[2], soft[3]) : ""));
        return WRONG;
    }
}

static void in_the_middle(struct area row, colour of, const char *text)
{
    text_wrapped(centred(row, row.w, text_wide(FONT_BODY, 15, text) < row.w ? 21 : 42), FONT_BODY, 15, 21, of, text);
}

/* The title of both, and what can be done after reading. Returns the room below. */
static struct area report_frame(struct area area, int is_driver)
{
    static const char *const names[] = {"The driver says", "The chief mechanic says"};
    struct area foot = foot_of(&area), bar = cut_top(&area, 56);
    int team = looked_at_team(), seat = looked_at_seat(), person = is_driver ? season_driver(team, seat) : chief_of(2, team), clicked;

    cut_top(&area, 16);
    if (page_context == TESTING) {
        if (foot_button(&foot, BUTTON_MAIN, ICON_TIMER, "To the track")) {
            stage_press(2);
        }
        if (foot_button(&foot, BUTTON_PLAIN, ICON_SLIDERS_HORIZONTAL, "Set-up")) {
            stage_press(4);
        }
        if (foot_button(&foot, BUTTON_PLAIN, ICON_COG, "Internals")) {
            stage_press(7);
        }
        if (foot_button(&foot, BUTTON_PLAIN, ICON_CAR, "Bodywork")) {
            stage_press(6);
        }
        if (foot_button(&foot, BUTTON_PLAIN, ICON_GAUGE, "Driver aids")) {
            stage_press(5);
        }
        if (ui_button(cut_left(&foot, 160), BUTTON_QUIET, ICON_LOG_OUT, "Leave testing")) {
            stage_press(1);
        }
        clicked = ui_segments(centred(cut_right(&bar, 390), 390, 40), names, 2, !is_driver);
        if (clicked >= 0 && clicked != !is_driver) {
            stage_press(3);
        }
        cut_right(&bar, 14);
        if (ui_button(centred(cut_right(&bar, 130), 130, 40), BUTTON_PLAIN, ICON_REFRESH_CW, "Next car")) {
            stage_press(8);
        }
    } else if (foot_button(&foot, BUTTON_MAIN, ICON_CHECK, "Done")) {
        stage_press(1);
    }
    if (is_driver && person >= 0) {
        draw_portrait(person, cut_left(&bar, 48), 8);
        cut_left(&bar, 14);
    }
    bar = centred(bar, bar.w, 46);
    text_in(cut_top(&bar, 26), FONT_NARROW_BOLD, 21, theme.text, ALIGN_LEFT,
            is_driver ? (person >= 0 ? driver_text(person) : "No driver") : person >= 0 ? trimmed(mechanic_names + person * 20) : "Chief mechanic");
    text_in(bar, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, form("%s at %s", seat_text(seat), trimmed(current_track.name)));
    return area;
}

static void drivers_report(struct area area)
{
    static const char *const topics[] = {"Wings", "Gears", "Centre of gravity", "Brake balance", "Tyre pressure", "Suspension"};
    static const char *const words[] = {"Unknown", "Perfect", "Nearly", "Wrong"};
    int team = looked_at_team(), seat = looked_at_seat(), i;
    struct area notes;
    float tall;

    area = report_frame(area, 1);
    if (weather_now >= 2) {
        notes = cut_bottom(&area, 34);
        draw_icon_in(ICON_CLOUD_RAIN, cut_left(&notes, 40), 18, theme.info);
        text_in(notes, FONT_BODY_MEDIUM, 14, theme.info, ALIGN_LEFT, plain(txt(0x3b69)));
    }
    tall = (area.h + 10) / 6;
    tall = tall > 92 ? 92 : tall;
    for (i = 0; i < 6; i++) {
        struct area row = area_of(area.x, area.y + i * tall, area.w, tall - 10), topic;
        const char *text;
        enum verdict verdict = drivers_opinion(team, seat, i, &text);
        colour of = verdict == FINE ? theme.good : verdict == NEARLY ? theme.info : verdict == WRONG ? theme.warn : theme.faint;

        fill_round(row, 10, theme.panel);
        fill_round(area_of(row.x, row.y + 10, 3, row.h - 20), 1.5f, of);
        cut_left(&row, 20);
        draw_icon_in(verdict == FINE ? ICON_CIRCLE_CHECK : verdict == NEARLY ? ICON_TARGET : verdict == WRONG ? ICON_CIRCLE_ALERT
                     : ICON_CIRCLE_QUESTION_MARK, cut_left(&row, 28), 22, of);
        cut_left(&row, 14);
        topic = centred(cut_left(&row, 200), 200, 42);
        text_in(cut_top(&topic, 24), FONT_NARROW_BOLD, 19, theme.text, ALIGN_LEFT, topics[i]);
        text_in(topic, FONT_BODY_MEDIUM, 13, of, ALIGN_LEFT, words[verdict]);
        cut_left(&row, 16);
        cut_right(&row, 20);
        in_the_middle(row, verdict == UNKNOWN ? theme.soft : theme.text, text);
    }
}

/* What all cars reach, as the original's report compares it. */
struct range {
    int least, most;
};

static void widen(struct range *range, int value)
{
    range->least = value < range->least ? value : range->least;
    range->most = value > range->most ? value : range->most;
}

enum { SPEED, ACCELERATION, AIR, CORNERS, HORSEPOWER, RANGES };

static struct range ranges[RANGES], part_range[COMPONENTS], aid_range[9];

static void compare_all_cars(void)
{
    int team, seat, i;
    static const struct range none = {0x7fff, 0};

    for (i = 0; i < RANGES; i++) {
        ranges[i] = none;
    }
    for (i = 0; i < COMPONENTS; i++) {
        part_range[i] = none;
    }
    for (i = 0; i < 9; i++) {
        aid_range[i] = none;
    }
    for (team = 0; team < PLAYED_TEAMS; team++) {
        if (teams[team].control == 2) {
            continue;
        }
        widen(&ranges[HORSEPOWER], engines[teams[team].engine].horsepower);
        for (i = 0; i < 9; i++) {
            widen(&aid_range[i], teams[team].line_progress[i]);
        }
        for (seat = 0; seat < 3; seat++) {
            const struct chassis *car = &chassis[team][seat];

            widen(&ranges[SPEED], car->top_speed);
            widen(&ranges[ACCELERATION], car->acceleration);
            widen(&ranges[AIR], car->air_penalty);
            widen(&ranges[CORNERS], car->corner_penalty);
            for (i = 0; i < COMPONENTS; i++) {
                widen(&part_range[i], fitted_number(team, seat, i));
            }
        }
    }
}

struct reasons {
    const char *names[24];
    int count;
};

static void add_part(struct reasons *reasons, int team, int seat, int component)
{
    if (fitted_number(team, seat, component) != part_range[component].most) {
        reasons->names[reasons->count++] = component_text(component);
    }
}

static void add_aid(struct reasons *reasons, int team, int aid)
{
    if ((rules.banned_driver_aids & 1 << aid) == 0 && teams[team].line_progress[aid] != aid_range[aid].most) {
        reasons->names[reasons->count++] = component_text(COMPONENTS + aid);
    }
}

/* "We need to improve our ..., or the praise when there is no reason. */
static const char *advice(const struct reasons *reasons, int praise)
{
    int count = reasons->count > 3 ? 3 : reasons->count;

    return count == 0 ? plain(txt(praise))
           : plain(form(txt(0x264f + count), reasons->names[0], count > 1 ? reasons->names[1] : "", count > 2 ? reasons->names[2] : ""));
}

static float share_of(const struct range *range, int value, int from_zero, int is_reversed)
{
    int least = from_zero ? 0 : range->least;

    if (range->most <= least) {
        return 1;
    }
    return is_reversed ? (float)(range->most - value) / (range->most - least) : (float)(value - least) / (range->most - least);
}

static void opinion_row(struct area area, int number, const char *topic, float share, const char *value, const char *text, colour of)
{
    float tall = (area.h + 10) / 6;
    struct area row, name;

    tall = tall > 92 ? 92 : tall;
    row = area_of(area.x, area.y + number * tall, area.w, tall - 10);
    fill_round(row, 10, theme.panel);
    row = inset(row, 20, 0);
    name = centred(cut_left(&row, 250), 250, 42);
    text_in(area_of(name.x, name.y, name.w, 26), FONT_NARROW_BOLD, 19, theme.text, ALIGN_LEFT, topic);
    number_in(area_of(name.x, name.y, name.w, 26), FONT_BODY_BOLD, 15, of, ALIGN_RIGHT, value);
    ui_bar(area_of(name.x, name.y + 32, name.w, 6), share < 0 ? 0 : share > 1 ? 1 : share, of);
    cut_left(&row, 30);
    in_the_middle(row, theme.text, text);
}

static colour share_colour(float share)
{
    return share >= 0.8f ? theme.good : share >= 0.4f ? theme.accent : theme.warn;
}

static void mechanics_report(struct area area)
{
    static const char cooling[] = {12, 11, 1, 17};
    int team = looked_at_team(), seat = looked_at_seat(), i, over, worst[3] = {-1, -1, -1}, count, condition;
    const struct chassis *car = &chassis[team][seat];
    const struct team *own = &teams[team];
    struct reasons reasons;
    const char *text;
    float share;

    area = report_frame(area, 0);
    if (!canvas_is_drawing()) {
        return; /* nothing below can be clicked */
    }
    compare_all_cars();

    reasons.count = 0;
    if (engines[own->engine].horsepower != ranges[HORSEPOWER].most) {
        reasons.names[reasons.count++] = plain(txt(0x265a));
    }
    add_aid(&reasons, team, 2);
    add_part(&reasons, team, seat, 5);
    add_part(&reasons, team, seat, 6);
    text = advice(&reasons, 0x2658);
    if (!gearbox_is_strong_enough(team, seat, engines[own->engine].horsepower)) {
        text = form("%s %s", plain(txt(0x2657)), text);
    }
    if (!cooling_is_good_enough(team, seat)) {
        const char *help = "";

        for (i = 0; i < 4 && help[0] == 0; i++) {
            int place = shelf_place(team, cooling[i], fitted_number(team, seat, cooling[i]));

            if (is_changeable(team, seat, cooling[i]) && place >= 0 && place < 15
                && teams[player_team].part_owned[(int)cooling[i]][place + 1] < NO_PART) {
                help = plain(form(txt(0x265e), component_text(cooling[i])));
            }
        }
        for (i = 0; i < 4 && help[0] == 0; i++) {
            int last = part_count[(int)cooling[i]] - 1;

            if (last >= 0 && last < 16 && teams[player_team].part_owned[(int)cooling[i]][last] != last) {
                help = plain(form(txt(0x265f), component_text(cooling[i])));
            }
        }
        text = form("%s %s", plain(txt(0x265b)), help);
    }
    share = reasons.count == 0 ? 1 : share_of(&ranges[SPEED], car->top_speed, 1, 0);
    opinion_row(area, 0, "Engine power", share, form("%d%%", (int)(share * 100)), text, share_colour(share));

    reasons.count = 0;
    add_aid(&reasons, team, 2);
    add_aid(&reasons, team, 6);
    add_aid(&reasons, team, 5);
    add_part(&reasons, team, seat, 6);
    share = reasons.count == 0 ? 1 : share_of(&ranges[ACCELERATION], car->acceleration, 1, 0);
    opinion_row(area, 1, "Acceleration", share, form("%d%%", (int)(share * 100)), advice(&reasons, 0x2659), share_colour(share));

    reasons.count = 0;
    if (car->season_built < season_number) {
        reasons.names[reasons.count++] = plain(txt(0x265d));
    }
    add_part(&reasons, team, seat, 14);
    add_part(&reasons, team, seat, 13);
    add_part(&reasons, team, seat, 11);
    add_aid(&reasons, team, 4);
    add_part(&reasons, team, seat, 17);
    add_part(&reasons, team, seat, 12);
    add_part(&reasons, team, seat, 18);
    share = reasons.count == 0 ? 1 : share_of(&ranges[AIR], car->air_penalty, 0, 1);
    opinion_row(area, 2, "Aerodynamics", share, form("%d%%", (int)(share * 100)), advice(&reasons, 0x2660), share_colour(share));

    reasons.count = 0;
    add_aid(&reasons, team, 8);
    add_aid(&reasons, team, 7);
    add_aid(&reasons, team, 3);
    add_aid(&reasons, team, 0);
    if (driver_aids_are_outdated(team, seat)) {
        reasons.names[reasons.count++] = component_text(6);
    }
    add_part(&reasons, team, seat, 4);
    add_part(&reasons, team, seat, 3);
    add_part(&reasons, team, seat, 7);
    add_aid(&reasons, team, 1);
    share = reasons.count == 0 ? 1 : share_of(&ranges[CORNERS], car->corner_penalty, 0, 1);
    opinion_row(area, 3, "Internals", share, form("%d%%", (int)(share * 100)),
                own->chassis_test_laps < 300 ? form("The chassis needs testing: %d of 300 laps.", own->chassis_test_laps)
                : own->engine_test_laps < 100 ? form("The engine needs testing: %d of 100 laps.", own->engine_test_laps)
                : advice(&reasons, 0x265c), share_colour(share));

    for (i = 0, count = 0; i < COMPONENTS; i++) { /* the three that are worn most */
        int k = 0, m;

        condition = car->condition[i];
        if (!is_changeable(team, seat, i) || condition >= 100) {
            continue;
        }
        while (k < count && car->condition[worst[k]] <= condition) {
            k++;
        }
        for (m = 2; m > k; m--) {
            worst[m] = worst[m - 1];
        }
        if (k < 3) {
            worst[k] = i;
            count = count < 3 ? count + 1 : 3;
        }
    }
    condition = average_condition(team, seat);
#define WORN(k) component_text(worst[k]), car->condition[worst[k]]
    text = count == 0 ? plain(txt(0x264b)) : car->condition[worst[0]] >= 90 ? plain(txt(0x3b88))
           : car->condition[worst[0]] == 0 ? plain(form(txt(0x264c), component_text(worst[0])))
           : count == 1 ? plain(form(txt(0x26fe), WORN(0))) : count == 2 ? plain(form(txt(0x2653), WORN(0), WORN(1)))
           : plain(form(txt(0x264d), WORN(0), WORN(1), WORN(2)));
    opinion_row(area, 4, "Condition", condition / 100.0f, form("%d%%", condition), text, condition_colour(condition));

    over = car->weight - rules.minimum_weight;
    reasons.count = 0;
    for (i = 0; i < COMPONENTS && over > 0; i++) { /* a lighter one is in stock */
        int k, fitted = fitted_number(team, seat, i);

        for (k = 0; k < 16 && is_changeable(team, seat, i) && fitted >= 0 && fitted < 16; k++) {
            int part = teams[player_team].part_owned[i][k];

            if (part < part_count[i] && parts[i * 16 + part].score < parts[i * 16 + fitted].score && reasons.count < 24) {
                reasons.names[reasons.count++] = component_text(i);
                break;
            }
        }
    }
    count = reasons.count > 3 ? 3 : reasons.count;
    text = over < 0 ? plain(form(txt(0x2648), -over)) : over == 0 ? plain(txt(0x2649)) : plain(form(txt(0x264a), over));
    if (count > 0) {
        text = form("%s %s", text, plain(form(txt(0x2661 + count), reasons.names[0], count > 1 ? reasons.names[1] : "",
                                               count > 2 ? reasons.names[2] : "")));
    }
    opinion_row(area, 5, "Weight", rules.minimum_weight > 0 ? car->weight * 0.5f / rules.minimum_weight : 0, form("%d kg", car->weight), text,
                over < 0 ? theme.bad : over < 20 ? theme.good : theme.accent);
}

const struct screen testing_screens[] = {
    {draw_choose_circuit_page, SCREEN_EVENT, choose_circuit, "Choose a circuit"},
    {draw_testing_page, SCREEN_EVENT, testing, "Testing"},
    {draw_test_report_page, SCREEN_EVENT, test_report, "Test report"},
    {draw_post_test_report_page, SCREEN_EVENT, after_testing, "After the test"},
    {draw_drivers_report_page, SCREEN_EVENT, drivers_report, "Report on the car"},
    {draw_mechanics_report_page, SCREEN_EVENT, mechanics_report, "Report on the car"},
    {0}};
