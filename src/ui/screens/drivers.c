/* The drivers of a team, and the panels to change them: a new contract, another seat, somebody new. */
#include <string.h>

#include "art.h"
#include "game.h"
#include "people.h"
#include "stage.h"

extern unsigned char chosen_seat, marked_hire_seat;
extern int marked_driver_row;
extern int panel_control_count;
int driver_is_known(int driver);
void draw_team_drivers_page(), draw_driver_new_role_panel(), draw_pick_driver_to_hire_panel(),
    draw_formula_one_drivers_panel(), draw_pick_driver_to_view_panel(), no_key_action();

/* The team ----------------------------------------------------------------------------------------------------------- */

static void ratings(struct area area, const struct driver *driver)
{
    const struct { const char *name; int value; } all[] = {
        {"Speed", driver->quickness},          {"Overtaking", driver->overtaking},     {"In the wet", driver->wet_weather},
        {"Reliability", driver->reliability},  {"Experience", driver->experience},     {"Intelligence", driver->intelligence},
        {"Stamina", driver->stamina},          {"Character", driver->character},       {"Ambition", driver->ambition},
        {"Leadership", driver->leadership},    {"Luck", driver->luck},                 {"Morale", driver->morale}};
    int i;

    for (i = 0; i < 12; i++) {
        struct area cell = row_of(column(area, i / 6, 2, 18), i % 6, area.h / 6, 0);
        int value = all[i].value < 0 ? 0 : all[i].value > 4 ? 4 : all[i].value;

        float bars = cell.w < 140 ? 42.0f : 58.0f;

        ui_rating(centred(cut_right(&cell, bars), bars, 7), value + 1, 5);
        text_in(cell, FONT_BODY, 13, theme.soft, ALIGN_LEFT, all[i].name);
    }
}

/* Two steps for one click: open the options of a seat, then press one of them. What the game has to say against it, it
 * says there. */
static void ask_option(int seat, int option)
{
    stage_queue_press(4 + seat);
    stage_queue_press(option);
}

static void empty_seat(struct area inside, int seat, int is_own)
{
    struct area middle = centred(inside, inside.w, 190), line = cut_top(&middle, 60);

    draw_icon_in(ICON_USER_PLUS, line, 40, theme.faint);
    text_in(cut_top(&middle, 28), FONT_NARROW_BOLD, 21, theme.text, ALIGN_CENTRE, "Seat is empty");
    text_in(cut_top(&middle, 24), FONT_BODY, 14, theme.soft, ALIGN_CENTRE,
            seat == 2 ? "A test driver helps to develop the car" : "Without a driver this car cannot race");
    cut_top(&middle, 18);
    if (is_own && ui_button(centred(cut_top(&middle, 42), 190, 42), BUTTON_MAIN, ICON_SEARCH, "Find a driver")) {
        ask_option(seat, 2);
    }
}

static void seat_buttons(struct area foot, int team, int seat, int driver)
{
    int next = next_driver(team, seat), is_taken = is_signed_elsewhere(driver);
    struct area side = cut_right(&foot, seat == 2 ? 92 : 42);

    cut_right(&foot, 8);
    if (ui_button_if(!is_taken, column(foot, 0, 2, 8), BUTTON_PLAIN, ICON_NONE, "Extend")) {
        ask_option(seat, 1);
    }
    ui_tip(is_taken ? "Has already signed for the time after this contract" : "Offer a new contract");
    if (ui_button(column(foot, 1, 2, 8), BUTTON_PLAIN, ICON_NONE, "Replace")) {
        ask_option(seat, 2);
    }
    ui_tip("Look for somebody else for this seat");
    if (ui_icon_button(cut_left(&side, 42), ICON_REFRESH_CW, "Swap seats with a team mate")) {
        ask_option(seat, 3);
    }
    cut_left(&side, 8);
    if (seat == 2 && ui_icon_button(cut_left(&side, 42), ICON_USER_MINUS, "Dismiss the test driver")) {
        ask_option(seat, next >= 0 ? 5 : 4);
    }
}

static void seat_card(struct area area, int team, int seat)
{
    int driver = season_driver(team, seat), next = next_driver(team, seat), is_own = is_player(team) && team == player_team;
    struct area inside, head, line, foot;
    const struct driver *record;

    fill_round(area, 10, theme.panel);
    inside = inset(area, 18, 14);
    ui_label(cut_top(&inside, 20), seat_name(seat));
    cut_top(&inside, 6);
    if (driver < 0) {
        empty_seat(inside, seat, is_own);
        return;
    }
    record = &drivers[driver];
    head = cut_top(&inside, 76);
    draw_portrait(driver, cut_left(&head, 76), 6);
    cut_left(&head, 14);
    text_in(cut_top(&head, 32), FONT_NARROW_BOLD, 24, theme.text, ALIGN_LEFT, driver_text(driver));
    line = cut_top(&head, 22);
    draw_flag_of(record->country, line.x, line.y + 4, 14);
    cut_left(&line, 28);
    text_in(line, FONT_BODY, 14, theme.soft, ALIGN_LEFT, form("%s, %d", country_text(record->country), record->age));
    if (record->absence_races != 0) {
        draw_icon_in(ICON_HEART_PULSE, cut_left(&head, 22), 16, theme.bad);
        text_in(head, FONT_BODY_MEDIUM, 13.5f, theme.bad, ALIGN_LEFT, absence_text(driver));
    } else if (record->championships > 0) {
        draw_icon_in(ICON_CROWN, cut_left(&head, 22), 16, theme.warn);
        text_in(head, FONT_BODY_MEDIUM, 13.5f, theme.soft, ALIGN_LEFT,
                record->championships == 1 ? "World champion" : form("%d times world champion", record->championships));
    }
    cut_top(&inside, 12);
    line = cut_top(&inside, 50);
    ui_stat(column(line, 0, 4, 6), "Races", grouped(record->races), NULL, 0);
    ui_stat(column(line, 1, 4, 6), "Wins", grouped(record->wins), NULL, 0);
    ui_stat(column(line, 2, 4, 6), "Poles", grouped(record->poles), NULL, 0);
    ui_stat(column(line, 3, 4, 6), "Points", grouped(record->points), NULL, 0);
    text_in(cut_top(&inside, 20), FONT_BODY, 13, theme.soft, ALIGN_LEFT,
            form("%d times in the points, %d fastest lap%s", record->points_finishes, record->fastest_laps,
                 record->fastest_laps == 1 ? "" : "s"));
    cut_top(&inside, 10);

    if (is_own) {
        foot = cut_bottom(&inside, 40);
        cut_bottom(&inside, 10);
        seat_buttons(foot, team, seat, driver);
    }
    line = cut_bottom(&inside, 42);
    fill_round(line, 6, theme.raised);
    line = inset(line, 12, 4);
    if (is_own && next >= 0) {
        if (ui_icon_button(centred(cut_right(&line, 32), 32, 32), ICON_X, "Break the contract with the next driver")) {
            ask_option(seat, 4);
        }
    }
    text_in(cut_top(&line, 16), FONT_BODY, 12, theme.soft, ALIGN_LEFT, "Next in this seat");
    text_in(line, FONT_BODY_BOLD, 14, next >= 0 ? theme.text : theme.soft, ALIGN_LEFT,
            next < 0 ? "Nobody signed" : form("%s, %d races", driver_text(next), teams[team].contracts[seat + 4].races));
    cut_bottom(&inside, 10);

    foot = cut_bottom(&inside, 4 * 23 + 13);
    fill(cut_top(&foot, 1), theme.line);
    cut_top(&foot, 8);
    ui_pair(cut_top(&foot, 23), record->pays_to_drive ? "Pays the team" : "Salary", money(record->salary));
    if (record->pays_to_drive) {
        ui_pair(cut_top(&foot, 23), "Bonuses", "None");
    } else {
        ui_pair(cut_top(&foot, 23), "Bonus for a win", record->race_bonus ? money(record->race_bonus) : "None");
        ui_pair(cut_top(&foot, 23), "For the championship", record->championship_bonus ? money(record->championship_bonus) : "None");
    }
    ui_pair(cut_top(&foot, 23), "Contract", form("%d of %d races left", record->contract_races_left, record->contract_races));
    cut_bottom(&inside, 6);
    ratings(cut_top(&inside, inside.h > 156 ? 156 : inside.h), record);
}

static void team_drivers(struct area area)
{
    int team = page_subject >= 0 && page_subject < PLAYED_TEAMS ? page_subject : player_team, clicked, i;
    struct area strip;

    if (page_context == 10) {
        event_continue(&area, "Continue", 3);
    }
    strip = cut_top(&area, 44);
    if (ui_button(cut_right(&strip, 160), BUTTON_QUIET, ICON_LIST_ORDERED, "All drivers")) {
        stage_press(2);
    }
    clicked = team_strip(strip, team);
    if (clicked >= 0 && clicked != team) {
        for (i = teams_between(team, clicked); i > 0; i--) {
            stage_queue_press(1);
        }
    }
    cut_top(&area, 18);
    area.h = area.h > 660 ? 660 : area.h;
    for (i = 0; i < 3; i++) {
        seat_card(column(area, i, 3, 16), team, i);
    }
}

/* Options of a seat ---------------------------------------------------------------------------------------------------- */

static int option_row(struct area *inside, enum ui_icon icon, const char *name, const char *text)
{
    struct area line = cut_top(inside, 58);
    int is_clicked = ui_row(line, 0, 0, 1);

    cut_top(inside, 6);
    draw_icon_in(icon, cut_left(&line, 56), 22, theme.soft);
    line = centred(line, line.w, 42);
    text_in(cut_top(&line, 22), FONT_BODY_BOLD, 15.5f, theme.text, ALIGN_LEFT, name);
    text_in(line, FONT_BODY, 13, theme.soft, ALIGN_LEFT, text);
    return is_clicked;
}

static void seat_options(struct area area)
{
    int seat = page_choice_2 >= 0 && page_choice_2 < 3 ? page_choice_2 : 0, driver = season_driver(player_team, seat),
        next = next_driver(player_team, seat), has_test = seat == 2 && driver >= 0;
    const char *name = driver >= 0 ? driver_text(driver) : seat_name(seat);
    struct area inside = ui_modal(480, 344 + 64 * ((next >= 0) + has_test), form("%s: %s", seat_name(seat), driver >= 0 ? name : "empty")),
                foot = dialog_buttons(&inside);

    (void)area;
    if (option_row(&inside, ICON_PENCIL, "Extend the contract", driver >= 0 ? form("Make %s a new offer", name) : "Nobody has this seat")) {
        stage_press(1);
    }
    if (option_row(&inside, ICON_USER_PLUS, "Hire a new driver", "From another team, a rookie or somebody without a team")) {
        stage_press(2);
    }
    if (option_row(&inside, ICON_REFRESH_CW, "Swap seats", "With one of the other two drivers")) {
        stage_press(3);
    }
    if (next >= 0 && option_row(&inside, ICON_X, form("Break with %s", driver_text(next)), "The contract for this seat has been signed")) {
        stage_press(4);
    }
    if (has_test && option_row(&inside, ICON_USER_MINUS, form("Dismiss %s", name), "The team pays the rest of the contract")) {
        stage_press(next >= 0 ? 5 : 4);
    }
    if (ui_button(cut_right(&foot, 130), BUTTON_PLAIN, ICON_NONE, "Close") || ui_key(KEY_ESCAPE)) {
        stage_press(0);
    }
}

static void driver_line(struct area line, int driver, const char *text)
{
    draw_portrait(driver, cut_left(&line, line.h), 5);
    cut_left(&line, 14);
    line = centred(line, line.w, 40);
    text_in(cut_top(&line, 22), FONT_BODY_BOLD, 15.5f, theme.text, ALIGN_LEFT, driver_text(driver));
    text_in(line, FONT_BODY, 13, theme.soft, ALIGN_LEFT, text);
}

static void new_role(struct area area)
{
    int from = page_choice_2 >= 0 && page_choice_2 < 3 ? page_choice_2 : 0, mover = season_driver(player_team, from), i;
    struct area inside = ui_modal(500, 374, "Swap seats"), foot = dialog_buttons(&inside);

    (void)area;
    text_in(cut_top(&inside, 24), FONT_BODY, 14, theme.soft, ALIGN_LEFT,
            form("Who changes places with %s?", mover >= 0 ? driver_text(mover) : seat_name(from)));
    cut_top(&inside, 10);
    for (i = 0; i < 3; i++) {
        int driver = season_driver(player_team, i);
        struct area line;

        if (i == from || driver < 0) {
            continue;
        }
        line = cut_top(&inside, 68);
        cut_top(&inside, 8);
        if (ui_row(line, 0, chosen_seat == i, 1)) {
            stage_press(1 + i);
        }
        line = inset(line, 10, 8);
        if (chosen_seat == i) {
            draw_icon_in(ICON_CIRCLE_CHECK, cut_right(&line, 40), 22, theme.accent);
        }
        driver_line(line, driver, seat_name(i));
    }
    text_in(cut_top(&inside, 26), FONT_BODY, 13, theme.soft, ALIGN_LEFT, "The one who moves up is happier for it, the other one is not.");
    if (ui_button_if(chosen_seat != from, cut_right(&foot, 150), BUTTON_MAIN, ICON_REFRESH_CW, "Swap") || ui_key(KEY_RETURN)) {
        stage_press(0);
    }
    cut_right(&foot, 10);
    if (ui_button(cut_right(&foot, 120), BUTTON_QUIET, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_queue_press(1 + from); /* the original has only OK, and with the same seat nothing changes */
        stage_queue_press(0);
    }
}

/* Somebody new --------------------------------------------------------------------------------------------------------- */

static void ways_to_hire(struct area area, int chosen)
{
    static const char *const ways[] = {"In a team", "Free, with experience", "Rookies"};
    int clicked = ui_segments(area, ways, 3, chosen);

    if (clicked < 0 || clicked == chosen) {
        return;
    }
    if (chosen != 0) {
        stage_queue_press(0);
    }
    if (clicked != 0) {
        stage_queue_press(clicked == 1 ? 3 : 2);
    }
}

static void candidate(struct area area, int driver, int is_free)
{
    const struct driver *record;
    struct area line;

    fill_round(area, 8, theme.raised);
    area = inset(area, 16, 16);
    if (driver < 0) {
        ui_empty(area, ICON_USER_ROUND, "Choose a driver", "Click a name in the list.");
        return;
    }
    record = &drivers[driver];
    draw_portrait(driver, centred(cut_top(&area, 96), 96, 96), 8);
    cut_top(&area, 10);
    text_in(cut_top(&area, 28), FONT_NARROW_BOLD, 23, theme.text, ALIGN_CENTRE, driver_text(driver));
    text_in(cut_top(&area, 22), FONT_BODY, 14, theme.soft, ALIGN_CENTRE,
            form("%s, %d", country_text(record->country), record->age));
    cut_top(&area, 14);
    ui_pair(cut_top(&area, 24), "Drives for", driver_team_text(driver));
    if (is_free) {
        ui_pair(cut_top(&area, 24), record->pays_to_drive ? "Brings the team" : "Pays to drive",
                record->pays_to_drive ? money(record->asking_price) : "No");
        ui_pair(cut_top(&area, 24), "Can start", "At once");
        return;
    }
    ui_pair(cut_top(&area, 24), record->pays_to_drive ? "Pays the team" : "Salary", money(record->salary));
    ui_pair(cut_top(&area, 24), "Contract", form("%d races left", record->contract_races_left));
    cut_top(&area, 10);
    line = cut_top(&area, area.h > 260 ? 260 : area.h);
    {
        static const char *const names[] = {"Speed", "Overtaking", "In the wet", "Reliability", "Experience", "Morale"};
        const int values[] = {record->quickness, record->overtaking, record->wet_weather, record->reliability,
                              record->experience, record->morale};
        int i, count = (int)(line.h / 23);

        for (i = 0; i < 6 && i < count; i++) {
            struct area cell = cut_top(&line, 23);

            ui_rating(centred(cut_right(&cell, 90), 90, 7), (values[i] > 4 ? 4 : values[i]) + 1, 5);
            text_in(cell, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, names[i]);
        }
    }
}

/* The hire panel and the list of all drivers have the same table: a line for each team, its three drivers beside it. */
static void teams_table(struct area area, int first, int is_hiring)
{
    static const float widths[] = {170, 0, 0, 0};
    struct area cells[4], line = cut_top(&area, 24);
    int i, k, row = 0, count = 0;
    float height;

    for (i = 0; i < PLAYED_TEAMS; i++) {
        count += is_in_championship(i);
    }
    ui_columns(inset(line, 10, 0), widths, 4, 6, cells);
    for (k = 0; k < 3; k++) {
        cut_left(&cells[k + 1], 8);
        ui_label(cells[k + 1], seat_name(k));
    }
    height = area.h / (count > 0 ? count : 1);
    height = height > 38 ? 38 : height;
    for (i = 0; i < PLAYED_TEAMS; i++) {
        int is_chosen = is_hiring ? 0 : page_subject == i;

        if (!is_in_championship(i)) {
            continue;
        }
        line = cut_top(&area, height);
        if (ui_row(line, row, is_chosen, !is_hiring)) {
            stage_queue_press(first + row);
            stage_queue_press(0);
        }
        ui_columns(inset(line, 10, 0), widths, 4, 6, cells);
        draw_logo(i, centred(cut_left(&cells[0], 26), 24, 24));
        cut_left(&cells[0], 10);
        text_in(cells[0], FONT_BODY_BOLD, 14, is_player(i) ? theme.accent : theme.text, ALIGN_LEFT, team_text(i));
        for (k = 0; k < 3; k++) {
            int driver = season_driver(i, k), is_taken = driver >= 0 && is_signed_elsewhere(driver),
                is_marked = is_hiring && driver >= 0 && chosen_seat == i && marked_hire_seat == k;
            struct area cell = inset(cells[k + 1], 0, 2);

            if (is_hiring && driver >= 0) {
                static const int places[] = {200, 370, 500}; /* where the original's columns are */

                if (ui_press(cell)) {
                    stage_press_point(first + row, places[k], panel_controls[first + row].top + 4);
                }
                if (is_taken) {
                    ui_tip("Has signed for the time after this contract");
                }
                if (is_marked || ui_is_hot() || ui_has_focus()) {
                    fill_round(cell, 5, is_marked ? theme.accent : theme.hover);
                }
            }
            cut_left(&cell, 8);
            if (is_taken) {
                draw_icon_in(ICON_LOCK, cut_right(&cell, 22), 13, is_marked ? theme.on_accent : theme.faint);
            }
            text_in(cell, FONT_BODY_MEDIUM, 14, is_marked ? theme.on_accent : driver < 0 || is_taken ? theme.faint : theme.text,
                    ALIGN_LEFT, driver >= 0 ? driver_text(driver) : "Empty");
        }
        row++;
    }
}

static void hire_buttons(struct area foot, int can_offer)
{
    if (ui_button_if(can_offer, cut_right(&foot, 190), BUTTON_MAIN, ICON_HANDSHAKE, "Make an offer")) {
        stage_press(1);
    }
}

static struct area hire_frame(int way, struct area *foot)
{
    int seat = page_choice_2 >= 0 && page_choice_2 < 3 ? page_choice_2 : 0;
    float height = ui.height - 40 > 680 ? 680 : ui.height - 40;
    struct area inside = ui_modal(1060, height, form("A new %s", seat == 2 ? "test driver" : seat == 0 ? "first driver" : "second driver"));

    ways_to_hire(centred(cut_top(&inside, 38), inside.w, 38), way);
    cut_top(&inside, 14);
    *foot = dialog_buttons(&inside);
    return inside;
}

static void hire_from_team(struct area area)
{
    struct area foot, inside = hire_frame(0, &foot), side;
    int driver = chosen_seat < PLAYED_TEAMS && marked_hire_seat < 3 ? season_driver(chosen_seat, marked_hire_seat) : -1;

    (void)area;
    side = cut_right(&inside, 270);
    cut_right(&inside, 18);
    teams_table(inside, 4, 1);
    candidate(side, driver, 0);
    hire_buttons(foot, driver >= 0);
    if (ui_button(cut_left(&foot, 120), BUTTON_QUIET, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_press(0);
    }
}

static void hire_free(struct area area)
{
    int count = panel_control_count - 2, i, chosen = -1, is_rookies = 1, rows;
    struct area foot, inside, side, list;

    (void)area;
    count = count < 0 ? 0 : count > 78 ? 78 : count;
    if (marked_driver_row >= 2 && marked_driver_row < count + 2) {
        chosen = panel_controls[marked_driver_row].value;
        chosen = chosen >= 0 && chosen < 78 ? chosen : -1;
    }
    if (chosen >= 0) {
        is_rookies = !driver_is_known(chosen);
    }
    inside = hire_frame(is_rookies ? 2 : 1, &foot);
    side = cut_right(&inside, 270);
    cut_right(&inside, 18);
    rows = (count + 1) / 2;
    list = ui_scroll(inside, rows * 48.0f);
    for (i = 0; i < count; i++) {
        struct area line = inset(row_of(column(list, i % 2, 2, 8), i / 2, 48, 0), 0, 2);
        int driver = panel_controls[i + 2].value;

        if (driver < 0 || driver > 77) {
            continue;
        }
        if (ui_row(line, i / 2, driver == chosen, 1)) {
            stage_press(i + 2);
        }
        line = inset(line, 10, 0);
        draw_flag_of(drivers[driver].country, line.x, line.y + line.h / 2 - 7, 14);
        cut_left(&line, 32);
        text_in(cut_right(&line, 30), FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, form("%d", drivers[driver].age));
        if (drivers[driver].pays_to_drive) {
            text_in(cut_right(&line, 90), FONT_BODY_MEDIUM, 13, theme.good, ALIGN_RIGHT, form("+%s", short_money(drivers[driver].asking_price)));
        }
        text_in(line, FONT_BODY_MEDIUM, 15, theme.text, ALIGN_LEFT, driver_text(driver));
    }
    ui_scroll_end();
    candidate(side, chosen, 1);
    hire_buttons(foot, chosen >= 0);
    if (ui_button(cut_left(&foot, 120), BUTTON_QUIET, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_queue_press(0);
        stage_queue_press(0);
    }
}

static void all_drivers(struct area area)
{
    float height = ui.height - 40 > 660 ? 660 : ui.height - 40;
    struct area inside = ui_modal(900, height, "All drivers"), foot = dialog_buttons(&inside);

    (void)area;
    teams_table(inside, 2, 0);
    text_in(foot, FONT_BODY, 13, theme.soft, ALIGN_LEFT, "Click a team to see its drivers. A lock: signed for the time after the contract.");
    if (ui_button(cut_right(&foot, 120), BUTTON_PLAIN, ICON_NONE, "Close") || ui_key(KEY_ESCAPE)) {
        stage_press(1);
    }
}

const struct screen driver_screens[] = {
    {draw_team_drivers_page, SCREEN_PAGE, team_drivers, "Drivers", 12},
    {no_key_action, SCREEN_PANEL, seat_options, NULL, 0}, /* the options of a seat are the only panel that draws nothing */
    {draw_driver_new_role_panel, SCREEN_PANEL, new_role, NULL, 0},
    {draw_pick_driver_to_hire_panel, SCREEN_PANEL, hire_from_team, NULL, 0},
    {draw_formula_one_drivers_panel, SCREEN_PANEL, hire_free, NULL, 0},
    {draw_pick_driver_to_view_panel, SCREEN_PANEL, all_drivers, NULL, 0},
    {0}};
