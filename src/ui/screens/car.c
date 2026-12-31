/* The car: its parts, the driver aids, the set-up, who drives which car, and what hangs on these pages. The pits open some
 * of them too, and so does a look at the plans of another team; page_context tells. */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../files.h"
#include "art.h"
#include "garage.h"
#include "network_state.h"

#define PITS 5
#define BLUEPRINTS 6
#define TESTING 7

extern int page_draw, panel_draw, panel_control, panel_handler, page_choice_3, kept_choice, marked_part;
extern int mouse_x, panel_event, page_event, page_flags, dragged_gear, dragged_gear_ratio, asking_price;
extern int main_window, staff_time_line, wind_tunnel_state, wind_tunnel_straight_speed, wind_tunnel_corner_speed;
extern unsigned char new_parts_shown, acquire_kind, first_listed_component, listed_components;
extern unsigned char chosen_seat;
extern char unsaved_changes, engine_names[];
void draw_internals_page(), draw_externals_page(), draw_driver_aids_page(), draw_car_setup_page(), draw_seat_and_car_page(),
    draw_buy_parts_page(), draw_wind_tunnel_page(), draw_part_shelf_panel(), draw_pick_internal_part_panel(),
    draw_other_car_designs_panel(), draw_copy_plans_panel(), draw_new_parts_panel(), draw_staff_time_panel(),
    draw_acquire_part_panel(), acquire_part_panel_action();
int car_is_legal(int team, int seat, unsigned int *problems);
int chassis_order_cost(unsigned int team, int count);
int chassis_cost(int team, int seat);
int technology_cost(int team, int line);
int tyre_pressure_step(int pressure);
int percentage_of_race(int percent);
int newest_part(int team, int component);
int drag_gear_ratio(void);
int mechanics_have_work(int team, int work);
int clear_setup_name(int team, int seat);
void suspension_chosen(char value, unsigned char control);
int save_or_load(int mode, char *name);
int fill_setup_fields(void);
int show_page_busy(int flags);
int show_message(int window, const char *text, const char *title, int flags);
int send_car_setup(int target, int team, int seat);

static void use_panel_control(int control)
{
    panel_control = control;
    panel_event = 4;
    ((void (*)(void))panel_handler)();
    panel_control = 9999;
}

/* A button in a row of them from the right edge. */
static int tool(struct area *bar, int control, enum button_kind kind, enum ui_icon icon, const char *label, const char *tip)
{
    float width = text_wide(FONT_BODY_BOLD, 16, label) + 54;
    struct area area;
    int clicked;

    if (!page_has_icon_bar && !stage_can(control)) {
        return 0; /* the pits never have it */
    }
    area = cut_right(bar, width);
    clicked = ui_button_if(stage_can(control), area, kind, icon, label);

    if (tip != NULL) {
        ui_tip(tip);
    }
    cut_right(bar, 8);
    if (clicked) {
        stage_press(control);
    }
    return clicked;
}

/* Without the navigation, the way back is a button of the page. */
static void way_back(struct area *area, int control, const char *label)
{
    if (!page_has_icon_bar) {
        struct area foot = foot_of(area);

        if (foot_button(&foot, BUTTON_MAIN, ICON_CHECK, label)) {
            stage_press(control);
        }
        if (page_context == BLUEPRINTS) {
            if (stage_can(1) && page_draw != (int)draw_car_setup_page
                && foot_button(&foot, BUTTON_PLAIN, ICON_LAPTOP, "Take a design in secret")) {
                stage_press(1);
            }
            if (stage_can(2) && page_draw != (int)draw_car_setup_page
                && foot_button(&foot, BUTTON_PLAIN, ICON_HANDSHAKE, "Offer them a deal")) {
                stage_press(2);
            }
        }
    }
}

/* Parts --------------------------------------------------------------------------------------------------------------- */

static const char inside_components[] = {0, 1, 2, 3, 4, 5, 6, 7, 10}, body_components[] = {11, 12, 13, 14, 15, 17, 18};

static int control_of(int component, int is_body)
{
    return is_body ? component - 6 : component == 10 ? 13 : component + 5;
}

static void part_row(struct area line, int team, int seat, int component, int number, int control)
{
    int part = fitted_number(team, seat, component), condition = chassis[team][seat].condition[component], better, is_ahead;
    int can_press = stage_can(control) && team == player_team;
    struct area name, level;

    if (ui_row(line, number, plan_pointed_at() == component, can_press)) {
        stage_press(control);
    }
    if (can_press && ui_is_hot()) {
        plan_point_at(component);
    }
    cut_left(&line, 14);
    draw_icon_in(ICON_CHEVRON_RIGHT, cut_right(&line, 26), 15, can_press ? theme.faint : 0);
    name = cut_right(&line, 92);
    number_in(area_of(name.x, name.y + line.h / 2 - 18, name.w - 4, 18), FONT_BODY_BOLD, 14, condition_colour(condition),
              ALIGN_RIGHT, form("%d%%", condition));
    ui_bar(area_of(name.x + 20, name.y + line.h / 2 + 6, name.w - 24, 4), condition / 100.0f, condition_colour(condition));
    level = cut_right(&line, 96);
    if (component == 10) {
        text_in(area_of(level.x, level.y, level.w - 12, level.h), FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT,
                form("%d laps", races_covered(part)));
    } else {
        int value = fitted_level(team, seat, component);

        ui_rating(area_of(level.x, level.y + line.h / 2 - 4, level.w - 24, 8), (value + 19) / 20, 5);
    }
    better = team == player_team ? better_place(team, seat, component) : -1;
    is_ahead = team != player_team && fitted_level(team, seat, component) > fitted_level(player_team, seat, component);
    name = area_of(line.x, line.y + line.h / 2 - 19, line.w - 4, 38);
    if (is_component_banned(team, seat, component)) {
        draw_icon_in(ICON_TRIANGLE_ALERT, cut_right(&name, 26), 18, theme.bad);
    } else if (better >= 0) {
        draw_icon_in(ICON_ARROW_UP, cut_right(&name, 26), 18, theme.good);
    }
    text_in(cut_top(&name, 20), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, component_text(component));
    text_in(name, FONT_BODY, 13, is_component_banned(team, seat, component) ? theme.bad : better >= 0 ? theme.good
            : is_ahead ? theme.warn : theme.soft,
            ALIGN_LEFT, is_component_banned(team, seat, component) ? "Against the rules"
            : better >= 0 ? "Better one in stock" : is_ahead ? "Better than yours" : part_text(component, part));
}

/* The four numbers under the car. */
static void car_facts(struct area area, int team, int seat)
{
    unsigned int problems = 0;
    int weight = chassis[team][seat].weight, over = weight - rules.minimum_weight, average = average_condition(team, seat);
    int is_legal = car_is_legal(team, seat, &problems);

    struct area work = cut_right(&area, area.w * 0.32f);

    cut_right(&area, 16);
    if (page_context == BLUEPRINTS) {
        ui_stat(column(area, 0, 3, 12), "Weight", "Unknown", "They do not tell", theme.soft);
    } else {
        ui_stat(column(area, 0, 3, 12), "Weight", form("%d kg", weight),
                over < 0 ? form("%d kg too light", -over) : over == 0 ? "At the minimum" : form("%d kg over", over),
                over < 0 ? theme.bad : over > 100 ? theme.warn : 0);
    }
    ui_stat(column(area, 1, 3, 12), "Condition", form("%d%%", average), "On average", condition_colour(average));
    ui_stat(column(area, 2, 3, 12), "Rules", is_legal ? "Legal" : "Illegal",
            is_legal ? "Allowed to race" : (problems & 0x10000000) != 0 ? "Too light: add ballast"
            : (problems & 0x1FF) != 0 ? "Banned driver aid" : "Banned part", is_legal ? theme.good : theme.bad);
    if (team == player_team && page_context != BLUEPRINTS) {
        mechanics_meter(work, page_draw == (int)draw_externals_page || page_draw == (int)draw_internals_page
                        ? 15 : -1);
    }
}

static void no_car(struct area area, int team, int seat, int control)
{
    struct area below;

    fill_round(area, 10, theme.panel);
    ui_empty(area, ICON_CAR, form("%s has not been built", seat_text(seat)),
             team == player_team ? form("A new one costs %s.", money(chassis_cost(team, seat))) : NULL);
    below = centred(area, 200, 44);
    below.y += 90;
    if (team == player_team && stage_can(control) && ui_button(below, BUTTON_MAIN, ICON_HAMMER, "Build this car")) {
        stage_press(control);
    }
}

static void view_own_team(int unused)
{
    int team, row = 0;

    (void)unused;
    for (team = 0; team < player_team; team++) {
        row += teams[team].control != 2;
    }
    use_control(1);
    if (ui_mode == 10) {
        page_choice_1 = row;
        use_panel_control(0);
    }
}

static void parts_page(struct area area, int is_body)
{
    int team = looked_at_team(), seat = looked_at_seat(), count = is_body ? (int)sizeof(body_components)
        : (int)sizeof(inside_components), i, clicked;
    const char *components = is_body ? body_components : inside_components;
    struct area bar, left, corner, inside, line, heads;
    float tall;

    way_back(&area, 3, page_context == BLUEPRINTS ? "Back to their plans" : "Done");
    bar = cut_top(&area, 40);
    cut_top(&area, 16);
    car_choice(cut_left(&bar, 300), 4);
    if (page_context != BLUEPRINTS && team != player_team) {
        if (ui_button(cut_right(&bar, 150), BUTTON_MAIN, ICON_ARROW_LEFT, "Back to yours")) {
            stage_call(view_own_team, 0);
        }
        cut_right(&bar, 8);
        tool(&bar, 1, BUTTON_PLAIN, ICON_EYE, "Other teams", "Compare with the cars of the others");
    } else if (page_context != BLUEPRINTS) {
        tool(&bar, 16, BUTTON_MAIN, ICON_PACKAGE, "Refit", "Renew what is worn, or fit the best, lightest or cheapest parts at once");
        if (is_body) {
            tool(&bar, 14, BUTTON_PLAIN, ICON_WIND, "Wind tunnel", "Tries the angles of the wings. Takes 50 hours of the mechanics.");
        }
        tool(&bar, is_body ? 13 : 14, BUTTON_PLAIN, ICON_STETHOSCOPE, "Report", "What the chief mechanic thinks of the car");
        tool(&bar, 1, BUTTON_PLAIN, ICON_EYE, "Other teams", "Compare with the cars of the others");
    }
    if (!has_car(team, seat)) {
        no_car(area, team, seat, 5);
        return;
    }
    left = cut_left(&area, area.w * 0.56f);
    cut_left(&area, 20);
    inside = ui_card_with(left, team == player_team ? form("%s \xB7 chassis %s", seat_text(seat), trimmed(chassis[team][seat].name))
                          : form("%s \xB7 %s", team_text(team), seat_text(seat)), &corner);
    text_in(corner, FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, form("Built for %d", chassis[team][seat].season_built + 1996));
    line = cut_bottom(&inside, 76);
    cut_bottom(&inside, 14);
    car_facts(line, team, seat);
    clicked = car_plan(inset(inside, 4, 6), team, seat, is_body);
    if (clicked >= 0 && team == player_team && stage_can(control_of(clicked, is_body))) {
        stage_press(control_of(clicked, is_body));
    }

    inside = ui_card_with(area, is_body ? "Bodywork" : "Internals", &corner);
    heads = inset(corner, 0, 2);
    cut_right(&heads, 30);
    text_in(cut_right(&heads, 88), FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_RIGHT, "Condition");
    text_in(cut_right(&heads, 96), FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_LEFT, "Level");
    tall = (inside.h + 4) / count;
    tall = tall > 66 ? 66 : tall < 46 ? 46 : tall;
    inside = ui_scroll(inset(inside, -8, 0), count * tall - 4);
    for (i = 0; i < count; i++) {
        part_row(area_of(inside.x, inside.y + i * tall, inside.w, tall - 4), team, seat, components[i], i,
                 control_of(components[i], is_body));
    }
    ui_scroll_end();
}

static void internals(struct area area)
{
    parts_page(area, 0);
}

static void bodywork(struct area area)
{
    parts_page(area, 1);
}

/* The stock of one part ----------------------------------------------------------------------------------------------- */

static const char *what_it_does(int component)
{
    switch (component) {
    case 1: case 11: case 12: case 17: return "Helps to cool the engine. A strong engine needs more of it.";
    case 2: return "A better gearbox stands more engine power.";
    case 3: case 4: case 7: return "Faster corners.";
    case 5: case 6: return "Better acceleration.";
    case 10: return "A larger tank means fewer stops, and more weight.";
    case 13: case 14: case 15: case 18: return "Grip in corners for less drag on the straights.";
    default: return "";
    }
}

/* The panel's own buttons for parts begin at 3 and leave out empty places. */
static int shelf_control(int component, int place)
{
    int i, control = 3;

    for (i = 0; i < place; i++) {
        control += teams[player_team].part_owned[component][i] != NO_PART
                   && (panel_draw != (int)draw_part_shelf_panel || parts[component * 16 + i].cost >= 0);
    }
    return control;
}

static void part_stock(struct area whole)
{
    int component = page_choice_3 >= 0 && page_choice_3 < COMPONENTS ? page_choice_3 : 0, team = looked_at_team();
    int seat = looked_at_seat(), fitted = shelf_place(team, component, kept_choice & 0xff), place, count = 0, chosen, cost = 0;
    struct area inside = ui_modal(720, 610, component_text(component)), foot = cut_bottom(&inside, 44), list, info;
    static const float widths[] = {0, 110, 84, 90, 96};
    struct area cells[5];

    (void)whole;
    chosen = panel_draw == (int)draw_part_shelf_panel ? marked_part
             : shelf_place(team, component, fitted_number(team, seat, component));
    text_in(cut_top(&inside, 20), FONT_BODY, 14, theme.soft, ALIGN_LEFT, what_it_does(component));
    cut_top(&inside, 12);
    info = cut_top(&inside, 22);
    ui_columns(inset(info, 14, 0), widths, 5, 12, cells);
    ui_label(cells[0], "In stock");
    ui_label(cells[1], component == 10 ? "Range" : "Level");
    text_in(cells[2], FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_RIGHT, "Weight");
    text_in(cells[3], FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_RIGHT, "Price");
    cut_bottom(&inside, 18);
    for (place = 0; place < NO_PART; place++) {
        count += teams[player_team].part_owned[component][place] != NO_PART;
    }
    list = ui_scroll(inside, count * 38.0f);
    for (place = 0, count = 0; place < NO_PART; place++) {
        int part = teams[player_team].part_owned[component][place], is_banned = place > rules.newest_legal_part[component];
        struct area line = area_of(list.x, list.y + count * 38, list.w, 36);
        colour ink = is_banned ? theme.faint : theme.text;

        if (part == NO_PART) {
            continue;
        }
        if (ui_row(line, count, place == chosen, 1)) {
            stage_press(shelf_control(component, place));
        }
        count++;
        if (place == chosen) {
            cost = parts[component * 16 + part].cost;
        }
        ui_columns(inset(line, 14, 0), widths, 5, 12, cells);
        text_in(cells[0], FONT_BODY_BOLD, 14.5f, ink, ALIGN_LEFT, part_text(component, part));
        if (component == 10) {
            text_in(cells[1], FONT_BODY, 14, theme.soft, ALIGN_LEFT, form("%d laps", races_covered(part)));
        } else {
            int level = part_level(player_team, component, place);

            ui_bar(area_of(cells[1].x, cells[1].y + 15, 62, 6), level / 100.0f, is_banned ? theme.faint : theme.accent);
            number_in(cells[1], FONT_BODY_MEDIUM, 13, theme.soft, ALIGN_RIGHT, form("%d%%", level));
        }
        number_in(cells[2], FONT_BODY_MEDIUM, 14, ink, ALIGN_RIGHT, form("%d kg", parts[component * 16 + part].score));
        number_in(cells[3], FONT_BODY_MEDIUM, 14, ink, ALIGN_RIGHT,
                  parts[component * 16 + part].cost <= 0 ? "Free" : money(parts[component * 16 + part].cost));
        if (is_banned) {
            ui_chip(cells[4].x, cells[4].y + 7, "Banned", theme.bad);
        } else if (place == fitted) {
            ui_chip(cells[4].x, cells[4].y + 7, "Fitted", theme.good);
        }
    }
    ui_scroll_end();
    if (ui_button_if(chosen >= 0 && chosen < NO_PART, cut_right(&foot, 170), BUTTON_MAIN, ICON_WRENCH,
                     chosen == fitted ? "Renew it" : "Fit it") || ui_key(KEY_ENTER)) {
        stage_press(0);
    }
    cut_right(&foot, 12);
    if (ui_button(cut_right(&foot, 110), BUTTON_QUIET, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_press(1);
    }
    info = cut_top(&foot, 22);
    text_in(info, FONT_BODY_BOLD, 14, cost > (int)teams[player_team].cash ? theme.bad : theme.text, ALIGN_LEFT,
            form("%s and 10 hours of work", cost <= 0 ? "Free" : money(cost)));
    text_in(foot, FONT_BODY, 13, chassis[team][seat].condition[component] < 20 ? theme.bad : theme.soft, ALIGN_LEFT,
            form("On the car now: condition %d%%", chassis[team][seat].condition[component]));
}

/* The other panels of these pages ------------------------------------------------------------------------------------- */

static int choice_line(struct area area, enum ui_icon icon, const char *title, const char *text)
{
    int clicked = ui_press(area);

    fill_round(area, 8, ui_is_hot() ? theme.hover : theme.raised);
    if (ui_has_focus()) {
        frame_round(area, 8, 2, theme.text);
    }
    draw_icon_in(icon, cut_left(&area, 60), 22, theme.accent);
    draw_icon_in(ICON_CHEVRON_RIGHT, cut_right(&area, 38), 16, theme.faint);
    area = centred(area, area.w, text != NULL ? 42 : 22);
    text_in(cut_top(&area, 22), FONT_BODY_BOLD, 15.5f, theme.text, ALIGN_LEFT, title);
    if (text != NULL) {
        text_in(area, FONT_BODY, 13, theme.soft, ALIGN_LEFT, text);
    }
    return clicked;
}

static void refit(struct area whole)
{
    static const struct {
        enum ui_icon icon;
        const char *title, *text;
    } ways[] = {{ICON_REFRESH_CW, "Renew worn parts", "The same parts again, for all below 100%"},
                {ICON_TROPHY, "Fit the best", "The highest level that the rules allow"},
                {ICON_TRENDING_DOWN, "Fit the lightest", "To get closer to the minimum weight"},
                {ICON_COINS, "Fit the cheapest", "When money is short"}};
    static const int controls[] = {1, 3, 2, 4};
    struct area inside = ui_modal(500, 500, "Refit the car");
    int i;

    (void)whole;
    for (i = 0; i < 4; i++) {
        if (choice_line(row_of(inside, i, 66, 8), ways[i].icon, ways[i].title, ways[i].text)) {
            stage_press(controls[i]);
        }
    }
    cut_top(&inside, 4 * 74 + 6);
    if (ui_switch(cut_top(&inside, 34), "Internals and bodywork together", new_parts_shown != 0)) {
        stage_press(5);
    }
    if (ui_button(cut_bottom(&inside, 40), BUTTON_QUIET, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_press(0);
    }
}

static void share_time(struct area whole)
{
    static const struct {
        const char *title, *own, *text;
    } roles[] = {{"Designers' time", "New chassis", "The chassis for next year, or research projects"},
                 {"Engineers' time", "Manufacturing", "Better parts for the car, or research projects"},
                 {"Mechanics' time", "Race cars", "Work on the race cars, or research projects"}};
    int role = staff_time_line >= 0 && staff_time_line < 3 ? staff_time_line : 0;
    int research = teams[player_team].line_share[role].overall, wanted;
    struct area inside = ui_modal(520, 330, roles[role].title), line;
    float value = research / 100.0f;

    (void)whole;
    text_in(cut_top(&inside, 22), FONT_BODY, 14.5f, theme.soft, ALIGN_LEFT, roles[role].text);
    cut_top(&inside, 22);
    line = cut_top(&inside, 54);
    ui_stat(cut_left(&line, line.w / 2), roles[role].own, form("%d%%", 100 - research), NULL, 0);
    text_in(cut_top(&line, 18), FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_RIGHT, "Research");
    text_in(cut_top(&line, 32), FONT_NARROW_BOLD, 28, theme.accent, ALIGN_RIGHT, form("%d%%", research));
    line = cut_top(&inside, 36);
    if (ui_icon_button_if(research > 0, cut_left(&line, 36), ICON_MINUS, "Less research")) {
        stage_press(2);
    }
    if (ui_icon_button_if(research < 100, cut_right(&line, 36), ICON_PLUS, "More research")) {
        stage_press(3);
    }
    if (ui_slider(inset(line, 6, 0), &value)) {
        wanted = (int)(value * 100 + 0.5f);
        if (wanted != research) {
            stage_press_point(1, panel_controls[1].right - 10 - wanted, panel_controls[1].top + 4);
        }
    }
    if (ui_button(cut_bottom(&inside, 44), BUTTON_MAIN, ICON_CHECK, "Done") || ui_key(KEY_ENTER) || ui_key(KEY_ESCAPE)) {
        stage_press(0);
    }
}

static void view_team(int row)
{
    page_choice_1 = row;
    use_panel_control(0);
}

static void other_teams(struct area whole)
{
    int team, row = 0, count = 0, is_ranked = 0;
    struct area inside, foot;

    (void)whole;
    for (team = 0; team < PLAYED_TEAMS; team++) {
        count += teams[team].control != 2;
        is_ranked |= teams[team].position != 0; /* all are first before the season's first race */
    }
    inside = ui_modal(480, 160 + count * 38.0f, "Whose car?");
    foot = cut_bottom(&inside, 40);
    for (team = 0; team < PLAYED_TEAMS; team++) {
        struct area line = area_of(inside.x, inside.y + row * 38, inside.w, 36);

        if (teams[team].control == 2) {
            continue;
        }
        if (ui_row(line, row, kept_choice == team, 1)) {
            stage_call(view_team, row);
        }
        cut_left(&line, 12);
        fill_round(centred(cut_left(&line, 8), 4, 18), 2, team_colour(team));
        cut_left(&line, 10);
        if (is_ranked) {
            number_in(cut_right(&line, 60), FONT_BODY_BOLD, 14, theme.soft, ALIGN_CENTRE, ordinal(teams[team].position + 1));
        }
        text_in(line, FONT_BODY_MEDIUM, 15, theme.text, ALIGN_LEFT,
                team == player_team ? form("%s (yours)", team_text(team)) : team_text(team));
        row++;
    }
    if (ui_button(foot, BUTTON_QUIET, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_press(1);
    }
}

static void copy_setup(struct area whole)
{
    int is_theirs = page_context == BLUEPRINTS, seat = is_theirs ? 2 : looked_at_seat(), i, count = is_theirs ? 4 : 3;
    int to[2];
    struct area inside = ui_modal(460, 190 + count * 60.0f, is_theirs ? "Use their set-up" : "Copy this set-up");

    (void)whole;
    to[0] = seat == 0 ? 1 : 0;
    to[1] = seat == 2 ? 1 : 2;
    text_in(cut_top(&inside, 22), FONT_BODY, 14, theme.soft, ALIGN_LEFT,
            is_theirs ? form("The settings of %s for a car of yours", team_text(looked_at_team()))
            : form("From %s to", seat == 2 ? "the test car" : seat_text(seat)));
    cut_top(&inside, 10);
    for (i = 0; i < count; i++) {
        const char *name = i == 0 ? (is_theirs ? "All three cars" : "Both other cars") : seat_text(i == 3 ? 2 : to[i - 1]);

        if (choice_line(row_of(inside, i, 52, 8), i == 0 ? ICON_LAYERS : ICON_CAR, name, NULL)) {
            stage_press(i + 1);
        }
    }
    if (ui_button(cut_bottom(&inside, 40), BUTTON_QUIET, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_press(0);
    }
}

/* A design of another team, by a deal or in secret. The panel changes its handler when there is something to agree to. */
static void acquire(struct area whole)
{
    int is_deal = acquire_kind == 1, team = looked_at_team(), component = page_choice_3, i;
    int is_offer = panel_handler != (int)acquire_part_panel_action && component >= 0 && component < 28 && stage_can(1), count = 0;
    struct area inside = ui_modal(620, 610, is_deal ? "Offer them a deal" : "Take a design in secret"), foot, list, line;
    void swap_technology_panel_action(void);

    (void)whole;
    foot = cut_bottom(&inside, 44);
    cut_bottom(&inside, 16);
    while (count < 40 && stage_can(count + 2) && panel_controls[count + 2].value >= 0 && panel_controls[count + 2].value < 28) {
        count++;
    }
    text_in(cut_top(&inside, 22), FONT_BODY, 14, theme.soft, ALIGN_LEFT,
            is_deal ? form("%s may want money, or one of your designs in return.", team_text(team))
            : form("Cheap, but %s may notice, and then the FIA fines you.", team_text(team)));
    cut_top(&inside, 14);
    if (is_offer) {
        int is_swap = panel_handler == (int)swap_technology_panel_action;

        line = cut_bottom(&inside, 78);
        cut_bottom(&inside, 14);
        fill_round(line, 8, blend(theme.panel, theme.accent, 0.18f));
        line = inset(line, 18, 12);
        text_in(cut_top(&line, 28), FONT_NARROW_BOLD, 20, theme.text, ALIGN_LEFT,
                is_swap ? form("They want your %s for it", component_text(asking_price))
                : is_deal ? form("They ask %s", money(asking_price)) : form("It would cost %s", money(asking_price)));
        text_in(line, FONT_BODY, 14, theme.soft, ALIGN_LEFT, form("For their %s. Do you agree?", component_text(component)));
    }
    line = cut_top(&inside, 22);
    ui_label(inset(line, 14, 0), "Design");
    text_in(area_of(line.x, line.y, line.w - 250, line.h), FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_RIGHT, "Theirs");
    text_in(area_of(line.x, line.y, line.w - 150, line.h), FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_RIGHT, "Yours");
    text_in(area_of(line.x, line.y, line.w - 14, line.h), FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_RIGHT,
            is_deal ? "Swap, or" : "Costs");
    list = ui_scroll(inside, count * 38.0f);
    for (i = 0; i < count; i++) {
        int is_aid, theirs, ours, cost, c = panel_controls[i + 2].value;

        line = area_of(list.x, list.y + i * 38, list.w, 36);
        if (ui_row(line, i, c == component, 1) && !is_offer) {
            stage_press(i + 2);
        }
        is_aid = c >= COMPONENTS;
        if (is_aid) {
            theirs = teams[team].line_progress[c - COMPONENTS];
            ours = teams[player_team].line_progress[c - COMPONENTS];
            cost = technology_cost(team, c - COMPONENTS);
        } else {
            theirs = part_level(team, c, newest_part(team, c));
            ours = part_level(player_team, c, newest_part(player_team, c));
            cost = c == 15 ? parts[part_count[c] + c * 16 - 2].cost >> 3 : parts[part_count[c] + c * 16 - 1].cost >> (is_deal ? 0 : 3);
        }
        text_in(area_of(line.x + 14, line.y, line.w - 300, line.h), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, component_text(c));
        number_in(area_of(line.x, line.y, line.w - 250, line.h), FONT_BODY_BOLD, 14.5f, theirs > ours ? theme.good : theme.soft,
                  ALIGN_RIGHT, form("%d%%", theirs));
        number_in(area_of(line.x, line.y, line.w - 150, line.h), FONT_BODY_MEDIUM, 14.5f, theme.soft, ALIGN_RIGHT, form("%d%%", ours));
        number_in(area_of(line.x, line.y, line.w - 14, line.h), FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_RIGHT, money(cost));
    }
    ui_scroll_end();
    if (count == 0) {
        ui_empty(inside, ICON_LAPTOP, "Nothing to take", "This team has not developed any driver aids yet.");
    }
    if (is_offer) {
        if (ui_button(cut_right(&foot, 150), BUTTON_MAIN, ICON_CHECK, "Agree")) {
            stage_press(1);
        }
        cut_right(&foot, 12);
        if (ui_button(cut_right(&foot, 130), BUTTON_PLAIN, ICON_X, "No") || ui_key(KEY_ESCAPE)) {
            stage_press(0);
        }
    } else if (ui_button(cut_right(&foot, 130), BUTTON_QUIET, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_press(0);
    }
}

/* Driver aids --------------------------------------------------------------------------------------------------------- */

static void open_research(int unused)
{
    (void)unused;
    icon_bar_choice(20);
}

static void driver_aids(struct area area)
{
    static const signed char weights[] = {8, 3, 5, 2, 2, 5, 7, 3, 8};
    static const enum ui_icon icons[] = {ICON_SLIDERS_HORIZONTAL, ICON_GAUGE, ICON_ZAP, ICON_ROUTE, ICON_LAYERS, ICON_COG, ICON_COG,
                                         ICON_SLIDERS_HORIZONTAL, ICON_DISC};
    int team = looked_at_team(), seat = looked_at_seat(), is_known = team == player_team || page_context == BLUEPRINTS, i;
    struct area bar, foot;

    way_back(&area, 3, page_context == BLUEPRINTS ? "Back to their plans" : "Done");
    bar = cut_top(&area, 40);
    cut_top(&area, 16);
    car_choice(cut_left(&bar, 300), 4);
    if (page_context != BLUEPRINTS) {
        tool(&bar, 1, BUTTON_PLAIN, ICON_EYE, "Other teams", "Compare with the cars of the others");
        if (page_has_icon_bar) {
            struct area link = cut_right(&bar, 130);

            if (ui_button(link, BUTTON_PLAIN, ICON_FLASK_CONICAL, "Research")) {
                stage_call(open_research, 0);
            }
        }
    }
    if (!has_car(team, seat)) {
        no_car(area, team, seat, 5);
        return;
    }
    foot = cut_bottom(&area, 104);
    cut_bottom(&area, 16);
    fill_round(foot, 10, theme.panel);
    car_facts(inset(foot, 20, 14), team, seat);
    for (i = 0; i < 9; i++) {
        struct area card = column(area_of(area.x, area.y + (i / 3) * ((area.h - 32) / 3 + 16), area.w, (area.h - 32) / 3), i % 3, 3, 16);
        struct area inside = inset(card, 18, 14), line;
        int level = teams[team].line_progress[i], own = teams[player_team].line_progress[i];
        int is_on = (chassis[team][seat].driver_aids & 1 << i) != 0, is_banned = (rules.banned_driver_aids & 1 << i) != 0;
        int can_fit = stage_can(i + 5);

        fill_round(card, 10, is_on ? blend(theme.panel, theme.accent, 0.10f) : theme.panel);
        if (is_on) {
            fill_round(area_of(card.x, card.y + 14, 3, card.h - 28), 1.5f, is_banned ? theme.bad : theme.accent);
        }
        line = cut_top(&inside, 26);
        draw_icon_in(icons[i], cut_left(&line, 32), 20, level == 0 && is_known ? theme.faint : is_on ? theme.accent : theme.soft);
        if (can_fit) {
            struct area flip = cut_right(&line, 48);

            if (ui_switch(flip, "", is_on)) {
                stage_press(i + 5);
            }
            ui_tip(is_on ? "Take it out of the car" : is_banned ? "Banned: a car with it is not allowed to race" : "Fit it to the car");
        } else if (is_on) {
            draw_icon_in(ICON_CIRCLE_CHECK, cut_right(&line, 24), 20, theme.good);
        }
        text_in(line, FONT_NARROW_BOLD, 19, level == 0 && is_known ? theme.soft : theme.text, ALIGN_LEFT, component_text(COMPONENTS + i));
        cut_top(&inside, 6);
        line = cut_bottom(&inside, 8);
        if (is_known) {
            ui_rating(line, level / 10, 10);
        }
        cut_bottom(&inside, 6);
        line = cut_bottom(&inside, 20);
        if (!is_known) {
            text_in(line, FONT_BODY_MEDIUM, 13.5f, level > own ? theme.warn : level < own ? theme.good : theme.soft, ALIGN_LEFT,
                    level > own ? "Ahead of yours" : level < own ? "Behind yours" : "As good as yours");
        } else {
            if (page_context == BLUEPRINTS) {
                text_in(line, FONT_BODY_MEDIUM, 13, level > own ? theme.warn : theme.soft, ALIGN_RIGHT, form("You: level %d", own / 10));
            } else {
                text_in(line, FONT_BODY, 13, theme.soft, ALIGN_RIGHT, form("%d kg", weights[i]));
            }
            text_in(line, FONT_BODY_MEDIUM, 13.5f, level == 0 ? theme.faint : theme.soft, ALIGN_LEFT,
                    level == 0 ? "Not developed yet" : form("Level %d of 10", level / 10));
        }
        if (is_banned && inside.h > 22) {
            ui_chip(inside.x, inside.y, "Banned this season", theme.bad);
        }
    }
}

/* Set-up --------------------------------------------------------------------------------------------------------------- */

static void tested_chip(struct area corner, int item)
{
    int is_known = teams[player_team].setup_is_known[item][looked_at_seat()] != 0;
    const char *text = is_known ? "Tested" : "Not tested";
    float width = text_wide(FONT_BODY_BOLD, 12, text) + 16;

    if (page_context != BLUEPRINTS) {
        ui_chip(corner.x + corner.w - width, corner.y + 1, text, is_known ? theme.good : theme.soft);
        ui_press(area_of(corner.x + corner.w - width, corner.y + 1, width, 22));
        ui_tip(is_known ? "The driver has driven laps with this setting, so his report can judge it."
               : "Changed since the last laps. A test shows what the driver thinks of it.");
    }
}

static void wing_picture(struct area area, int angle, int is_front)
{
    static const float shape[] = {-0.5f, 0.02f, -0.44f, -0.07f, -0.3f, -0.12f, -0.05f, -0.12f, 0.25f, -0.06f, 0.5f, 0.0f,
                                  0.22f, 0.02f, -0.1f, 0.04f, -0.38f, 0.07f};
    float points[18], turn = angle * 0.0175f * 0.62f, size = area.h * 0.92f;
    float x = area.x + area.w / 2, y = area.y + area.h / 2;
    int i;

    for (i = 0; i < 4; i++) { /* the air */
        float line_y = area.y + area.h * (0.14f + 0.24f * i), rise = angle / 90.0f * area.h * (0.10f + 0.05f * (3 - i));

        line_between(area.x, line_y, x - size * 0.1f, line_y, 1, fade(theme.info, 0.45f));
        line_between(x - size * 0.1f, line_y, area.x + area.w, line_y - rise, 1, fade(theme.info, 0.45f));
    }
    for (i = 0; i < 9; i++) {
        float a = shape[2 * i] * size, b = shape[2 * i + 1] * size;

        points[2 * i] = x + a * cosf(turn) + b * sinf(turn);
        points[2 * i + 1] = y - a * sinf(turn) + b * cosf(turn);
    }
    fill_path(points, 9, theme.accent);
    draw_path(points, 9, 1, 1, blend(theme.accent, 0xFFFFFFFF, 0.4f));
    (void)is_front;
}

static void wing_row(struct area area, int angle, int first_control, const char *name)
{
    struct area picture = cut_left(&area, 92), line;
    float value = angle / 90.0f;
    int change;

    fill_round(picture, 8, theme.back);
    clip_push(picture);
    wing_picture(inset(picture, 6, 8), angle, first_control == 13);
    clip_pop();
    cut_left(&area, 18);
    area = centred(area, area.w, 84);
    line = cut_top(&area, 32);
    text_in(line, FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, name);
    change = ui_stepper(cut_right(&line, 122), form("%d\xB0", angle), angle > 0 && stage_can(first_control + 2),
                        angle < 90 && stage_can(first_control + 2));
    if (change != 0) {
        stage_press(change > 0 ? first_control : first_control + 1);
    }
    cut_top(&area, 6);
    if (stage_can(first_control + 2) && ui_set_slider(cut_top(&area, 26), &value)) {
        if ((int)(value * 90 + 0.5f) != angle) {
            stage_text(first_control + 2, form("%d", (int)(value * 90 + 0.5f)));
        }
    } else if (!stage_can(first_control + 2)) {
        ui_bar(centred(cut_top(&area, 26), area.w - 16, 6), value, theme.accent);
    }
    line = cut_top(&area, 18);
    text_in(line, FONT_BODY, 12.5f, theme.soft, ALIGN_RIGHT, "More grip");
    text_in(line, FONT_BODY, 12.5f, theme.soft, ALIGN_LEFT,
            (int)(value * 90 + 0.5f) != angle ? form("Set to %d\xB0", (int)(value * 90 + 0.5f)) : "More speed");
}

static void wings(struct area area, const struct chassis *car)
{
    struct area corner, inside = ui_card_with(area, "Wings", &corner);

    tested_chip(corner, 0);
    wing_row(row_of(inside, 0, (inside.h - 16) / 2, 16), car->front_wing, 13, "Front");
    wing_row(row_of(inside, 1, (inside.h - 16) / 2, 16), car->rear_wing, 17, "Rear");
}

static int wanted_gear, wanted_ratio;

/* The page's own handler takes the gear nearest to the mouse. This tells it which one. */
static void set_gear_ratio(int unused)
{
    (void)unused;
    unsaved_changes = 1;
    clear_setup_name(player_team, page_choice_2);
    if (!mechanics_have_work(player_team, 1)) {
        show_message(main_window, txt(0x1afe), txt(0x1aff), 0);
        return;
    }
    page_choice_3 = dragged_gear = wanted_gear;
    dragged_gear_ratio = chassis[page_choice_1][page_choice_2].gear_ratio[wanted_gear];
    mouse_x = 0x66 + wanted_ratio;
    page_flags &= ~1;
    page_event = 0;
    drag_gear_ratio();
    page_event = 4;
    drag_gear_ratio();
}

static int ratio_within(const struct chassis *car, int gear, int ratio)
{
    int least = gear > 0 ? car->gear_ratio[gear - 1] + 5 : 3, most = gear < car->gears - 2 ? car->gear_ratio[gear + 1] - 5 : 110;

    return ratio < least ? least : ratio > most ? most : ratio;
}

static void ask_ratio(const struct chassis *car, int gear, int ratio)
{
    ratio = ratio_within(car, gear, ratio);
    if (ratio != car->gear_ratio[gear]) {
        wanted_gear = gear;
        wanted_ratio = ratio;
        stage_call(set_gear_ratio, 0);
    }
}

#define RATIOS 112.0f

static void gearbox(struct area area, const struct chassis *car)
{
    static int moved = -1, moved_to;
    static unsigned int moved_at;
    struct area corner, inside = ui_card_with(area, "Gearbox", &corner), line, graph;
    int gears = car->gears < 4 ? 4 : car->gears > 7 ? 7 : car->gears, i, change, can = stage_can(12);
    float x, last_x, from, base = 8;

    tested_chip(corner, 1);
    line = cut_top(&inside, 30);
    change = ui_stepper(cut_right(&line, 150), form("%d gears", gears), gears > 4 && stage_can(10) && can,
                        gears < 7 && stage_can(9) && can);
    if (change != 0) {
        stage_press(change > 0 ? 9 : 10);
    }
    text_in(line, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT,
            can ? "Drag a gear: left for acceleration, right for top speed" : "Speed that each gear reaches");
    cut_top(&inside, 12);
    line = cut_bottom(&inside, 48);
    cut_bottom(&inside, 10);
    graph = inside;
    fill_round(graph, 8, theme.back);
    graph = inset(graph, 18, 0);
    if (can && ui_drag(graph, &x, NULL)) {
        int ratio = (int)(x * RATIOS + 0.5f);

        if (moved < 0 || ui.now - moved_at > 1000) {
            int nearest = 0;

            for (i = 1; i < gears - 1; i++) {
                if (abs(car->gear_ratio[i] - ratio) < abs(car->gear_ratio[nearest] - ratio)) {
                    nearest = i;
                }
            }
            moved = nearest;
        }
        moved_to = ratio_within(car, moved, ratio);
        moved_at = ui.now;
    } else if (moved >= 0 && ui.is_input) {
        if (ui.now - moved_at < 1000 && moved < gears - 1) {
            ask_ratio(car, moved, moved_to);
        }
        moved = -1;
    }
    last_x = graph.x;
    from = 0.25f;
    for (i = 0; i < gears; i++) { /* the speed of the engine while the car gets faster */
        int ratio = i == 0 ? 0 : i - 1 == moved ? moved_to : car->gear_ratio[i - 1];
        float at = graph.x + graph.w * ratio / RATIOS, top = graph.y + 26, low = graph.y + graph.h - 14, points[6];
        colour of = i - 1 == moved && i > 0 ? theme.text : i == gears - 1 ? theme.accent : blend(theme.accent, theme.panel, 0.35f);

        if (i > 0) {
            points[0] = last_x;
            points[1] = low - (low - top) * from;
            points[2] = at;
            points[3] = top;
            points[4] = at;
            points[5] = low;
            draw_path(points, 2, 0, 2.5f, of);
            line_between(at, top, at, graph.y + graph.h, 1, fade(theme.line, 0.9f));
            fill_circle(at, top, 6, of);
            text_in(area_of(at - 20, graph.y + 3, 40, 16), FONT_BODY_BOLD, 12.5f, theme.text, ALIGN_CENTRE, form("%d", i + 1));
        }
        from = i + 1 < gears ? (base + ratio) / (base + (i == moved ? moved_to : car->gear_ratio[i])) : 0;
        last_x = at;
    }
    for (i = 0; i < gears - 1; i++) {
        struct area cell = column(line, i, 6, 8);

        text_in(cut_top(&cell, 18), FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_CENTRE, i == gears - 2 ? "Top" : ordinal(i + 2));
        change = ui_stepper(cut_top(&cell, 28), form("%d", i == moved ? moved_to : car->gear_ratio[i]),
                            can && ratio_within(car, i, car->gear_ratio[i] - 1) != car->gear_ratio[i],
                            can && ratio_within(car, i, car->gear_ratio[i] + 1) != car->gear_ratio[i]);
        if (change != 0) {
            ask_ratio(car, i, car->gear_ratio[i] + change);
        }
    }
}

static const char *const stiffness[] = {"Very soft", "Soft", "Standard", "Stiff", "Very stiff"};

static void set_suspension(int choice)
{
    unsaved_changes = 1;
    clear_setup_name(player_team, page_choice_2);
    suspension_chosen((char)(choice % 10), (unsigned char)(0x10 + choice / 10));
}

static void spring(struct area area, const struct chassis *car, int which, const char *name)
{
    int value = car->suspension[which] > 4 ? 4 : car->suspension[which], i, can = stage_can(34 + which) && page_context != BLUEPRINTS;
    struct area head = cut_top(&area, 22);

    ui_label(cut_left(&head, 66), name);
    text_in(head, FONT_BODY_BOLD, 14, theme.text, ALIGN_RIGHT, stiffness[value]);
    cut_top(&area, 4);
    for (i = 0; i < 5; i++) {
        struct area cell = column(cut_top(&area, 0), i, 5, 4);

        cell.h = 24;
        if (can && ui_press(cell) && i != value) {
            stage_call(set_suspension, which * 10 + i);
        }
        fill_round(cell, 4, i == value ? theme.accent : can && ui_is_hot() ? theme.faint : i < value
                   ? blend(theme.hover, theme.accent, 0.35f) : theme.hover);
        if (can) {
            ui_tip(form("%s. A change takes 10 hours.", stiffness[i]));
        }
    }
}

static void suspension(struct area area, const struct chassis *car)
{
    struct area corner, inside = ui_card_with(area, "Suspension", &corner), left, right, middle;

    tested_chip(corner, 5);
    left = cut_left(&inside, (inside.w - (inside.w > 420 ? 180 : 130)) / 2);
    right = cut_right(&inside, left.w);
    middle = inset(inside, 14, 0);
    car_shape(middle, blend(theme.panel, theme.soft, 0.35f));
    left = centred(left, left.w, left.h < 140 ? left.h : 140);
    right = centred(right, right.w, left.h);
    spring(area_of(left.x, left.y, left.w, 50), car, 0, "Front right"); /* the nose points to the left */
    spring(area_of(right.x, right.y, right.w, 50), car, 1, "Rear right");
    spring(area_of(left.x, left.y + left.h - 50, left.w, 50), car, 2, "Front left");
    spring(area_of(right.x, right.y + right.h - 50, right.w, 50), car, 3, "Rear left");
}

/* The pressure is an angle of the dial of 1996: from very low at -105 back through 180 and 0 to very high at -70. */
static float pressure_share(int pressure)
{
    int turn = pressure <= -105 ? -105 - pressure : 255 - pressure;

    return turn < 0 ? 0 : turn > 325 ? 1 : turn / 325.0f;
}

static int pressure_at(float share)
{
    int turn = (int)(share * 325 + 0.5f), pressure = -105 - turn;

    pressure = pressure < -180 ? pressure + 360 : pressure;
    return pressure > 179 ? 179 : pressure < -179 && pressure > -181 ? -179 : pressure;
}

static const char *pressure_text(int pressure)
{
    switch (tyre_pressure_step(pressure)) {
    case -3: return "Dangerous";
    case -2: return "Very low";
    case -1: return "Low";
    case 0: return "Standard";
    case 1: return "High";
    default: return "Very high";
    }
}

static void slider_ends(struct area area, const char *left, const char *right)
{
    text_in(area, FONT_BODY, 12.5f, theme.soft, ALIGN_LEFT, left);
    text_in(area, FONT_BODY, 12.5f, theme.soft, ALIGN_RIGHT, right);
}

static void tyres_and_brakes(struct area area, const struct chassis *car)
{
    struct area corner, inside = ui_card_with(area, "Tyres and brakes", &corner), line;
    float value = pressure_share(car->tyre_pressure);
    int wanted, pressure = car->tyre_pressure, balance = car->brake_balance;

    tested_chip(corner, 4);
    line = cut_top(&inside, 24);
    text_in(line, FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, "Tyre pressure");
    corner = cut_top(&inside, 30);
    if (!stage_can(21)) {
        ui_bar(centred(corner, corner.w - 16, 6), value, theme.accent);
    } else if (ui_set_slider(corner, &value)) {
        wanted = pressure_at(value);
        if (wanted != pressure) {
            double angle = (wanted + (wanted > 0 ? 0.4 : wanted < 0 ? -0.4 : 0)) / 57.0;

            stage_press_point(21, 0x1ed + (int)floor(20000 * cos(angle) + 0.5), 0x12d - (int)floor(20000 * sin(angle) + 0.5));
        }
    }
    wanted = pressure_at(value);
    text_in(line, FONT_BODY_BOLD, 14, tyre_pressure_step(wanted) == -3 ? theme.bad : theme.text, ALIGN_RIGHT, pressure_text(wanted));
    slider_ends(cut_top(&inside, 18), "Lower", "Higher");

    cut_top(&inside, inside.h > 130 ? 24 : 12);
    line = cut_top(&inside, 24);
    value = balance / 128.0f;
    text_in(line, FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, "Brake balance");
    corner = cut_top(&inside, 30);
    if (!stage_can(24)) {
        ui_bar(centred(corner, corner.w - 16, 6), value, theme.accent);
    } else if (ui_set_slider(corner, &value)) {
        wanted = (int)(value * 128 + 0.5f);
        if (wanted != balance) {
            stage_press_point(24, (wanted * 0x1fc + 127) / 128 + 0x18 + 8, 0x170);
        }
    }
    wanted = (int)(value * 100 + 0.5f);
    number_in(line, FONT_BODY_BOLD, 14, theme.text, ALIGN_RIGHT, form("%d%% front", wanted));
    slider_ends(cut_top(&inside, 18), "Rear", "Front");
}

static void ballast(struct area area, const struct chassis *car)
{
    struct area corner, inside = ui_card_with(area, "Weight", &corner), line;
    int over = car->weight - rules.minimum_weight, change, can = stage_can(32), needed = car->ballast - over;
    float value = car->centre_of_gravity / 132.0f;

    tested_chip(corner, 2);
    line = cut_top(&inside, 24);
    text_in(line, FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, "Total");
    if (page_context != BLUEPRINTS) {
        number_in(line, FONT_BODY_BOLD, 14, over < 0 ? theme.bad : theme.text, ALIGN_RIGHT,
                  over < 0 ? form("%d kg, %d too light", car->weight, -over) : form("%d kg, %d over", car->weight, over));
    } else {
        text_in(line, FONT_BODY_BOLD, 14, theme.soft, ALIGN_RIGHT, "Unknown");
    }
    cut_top(&inside, 8);
    line = cut_top(&inside, 32);
    change = ui_stepper(cut_right(&line, 130), form("%d kg", car->ballast), can && car->ballast > 0, can && car->ballast < 999);
    if (change != 0) {
        stage_press(change > 0 ? 30 : 31);
    }
    cut_right(&line, 8);
    if (can && over != 0 && needed >= 0 && needed <= 999 && page_context != BLUEPRINTS) {
        if (ui_icon_button(cut_right(&line, 32), ICON_TARGET, form("Exactly the minimum weight: %d kg of ballast", needed))) {
            stage_text(32, form("%d", needed));
        }
    }
    text_in(line, FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, "Ballast");
    cut_top(&inside, inside.h > 100 ? 22 : 8);
    line = cut_top(&inside, 24);
    text_in(line, FONT_BODY_BOLD, 14.5f, car->ballast > 0 ? theme.text : theme.faint, ALIGN_LEFT, "Centre of gravity");
    corner = cut_top(&inside, 30);
    if (can && car->ballast > 0) {
        if (ui_set_slider(corner, &value)) {
            change = (int)(value * 132 + 0.5f);
            if (change != car->centre_of_gravity) {
                stage_press_point(27, 0x10, 0x152 - change + 6);
            }
        }
        number_in(line, FONT_BODY_BOLD, 14, theme.text, ALIGN_RIGHT, form("%d", (int)(value * 132 + 0.5f)));
        slider_ends(cut_top(&inside, 18), "Low", "High");
    } else {
        ui_bar(centred(corner, corner.w - 16, 6), value, theme.faint);
        text_in(cut_top(&inside, 18), FONT_BODY, 12.5f, theme.soft, ALIGN_LEFT, "Only ballast can move it");
    }
}

/* The files with set-ups, in place of the dialog of Windows. */
static struct file_list setups;
static char setup_file[FILE_NAME_ROOM];
static int is_saving;

static void keep_or_load(int unused)
{
    char path[260];

    (void)unused;
    if (!saved_file_path(setup_file, "csu", path, sizeof(path))) {
        return;
    }
    if (save_or_load(is_saving ? 0x100 : 0x200, path) == 0 && !is_saving) {
        unsaved_changes = 1;
        fill_setup_fields();
        show_page_busy(0);
        if (network.mode != 0) {
            send_car_setup(0xfe, player_team, page_choice_2);
        }
    }
}

static int is_kept(const char *name)
{
    int i;

    for (i = 0; i < setups.count; i++) {
        if (_stricmp(setups.names[i], name) == 0) {
            return 1;
        }
    }
    return 0;
}

static void setup_files(void)
{
    struct area inside = ui_modal(480, 560, is_saving ? "Save this set-up" : "Load a set-up"), foot = cut_bottom(&inside, 44), list;
    int i, can = is_file_name(setup_file) && (is_saving || is_kept(setup_file));

    cut_bottom(&inside, 16);
    if (is_saving) {
        ui_label(cut_top(&inside, 20), "Name");
        ui_text_field(cut_top(&inside, 40), setup_file, 32);
        cut_top(&inside, 14);
    }
    list = ui_scroll(inside, setups.count * 38.0f);
    for (i = 0; i < setups.count; i++) {
        struct area line = area_of(list.x, list.y + i * 38, list.w, 36);

        if (ui_row(line, i, _stricmp(setups.names[i], setup_file) == 0, 1)) {
            snprintf(setup_file, sizeof(setup_file), "%s", setups.names[i]);
        }
        draw_icon_in(ICON_SLIDERS_HORIZONTAL, cut_left(&line, 44), 17, theme.soft);
        text_in(line, FONT_BODY_MEDIUM, 15, theme.text, ALIGN_LEFT, setups.names[i]);
    }
    ui_scroll_end();
    if (setups.count == 0) {
        ui_empty(inside, ICON_FOLDER_OPEN, "No set-ups saved yet", NULL);
    }
    if (ui_button_if(can, cut_right(&foot, 150), BUTTON_MAIN, is_saving ? ICON_SAVE : ICON_FOLDER_OPEN,
                     !is_saving ? "Load" : is_kept(setup_file) ? "Replace" : "Save") || (can && ui_key(KEY_ENTER))) {
        stage_show(NULL);
        stage_call(keep_or_load, 0);
    }
    cut_right(&foot, 12);
    if (ui_button(cut_right(&foot, 110), BUTTON_QUIET, ICON_NONE, "Cancel")) {
        stage_show(NULL);
    }
}

static void show_setup_files(int saves)
{
    const char *name = teams[player_team].setup_name[looked_at_seat()], *file = strrchr(name, '\\'), *end;

    list_saved_files("csu", &setups);
    is_saving = saves;
    file = file != NULL ? file + 1 : name;
    end = strrchr(file, '.');
    snprintf(setup_file, sizeof(setup_file), "%.*s", end != NULL ? (int)(end - file) : (int)strlen(file), file);
    if (!is_file_name(setup_file) || (!saves && !is_kept(setup_file))) {
        snprintf(setup_file, sizeof(setup_file), "%s", !saves ? (setups.count > 0 ? setups.names[0] : "") : trimmed(current_track.name));
    }
    stage_show(setup_files);
}

static void setup_page(struct area area)
{
    int team = looked_at_team(), seat = looked_at_seat();
    const struct chassis *car = &chassis[team][seat];
    struct area bar, top, foot;

    if (!page_has_icon_bar) {
        foot = foot_of(&area);
        if (foot_button(&foot, BUTTON_MAIN, ICON_CHECK, page_context == BLUEPRINTS ? "Back to their plans" : "Done")) {
            stage_press(1);
        }
        if (stage_can(8) && page_context != BLUEPRINTS
            && foot_button(&foot, BUTTON_PLAIN, ICON_STETHOSCOPE, "What the driver says")) {
            stage_press(8);
        }
    }
    bar = cut_top(&area, 40);
    cut_top(&area, 16);
    car_choice(cut_left(&bar, 270), 4);
    if (page_context == BLUEPRINTS) {
        tool(&bar, 3, BUTTON_MAIN, ICON_COPY, "Use this set-up", "Copies it to a car of yours");
    } else {
        if (stage_can(6)) {
            tool(&bar, 6, BUTTON_MAIN, ICON_TIMER, "Test", "Drive it on a circuit");
            tool(&bar, 7, BUTTON_PLAIN, ICON_WIND, "Wind tunnel", "Tries the angles of the wings. Takes 50 hours of the mechanics.");
        }
        tool(&bar, 5, BUTTON_PLAIN, ICON_COPY, "Copy", "Gives this set-up to your other cars");
        if (ui_button_if(stage_can(2), cut_right(&bar, 86), BUTTON_PLAIN, ICON_SAVE, "Save")) {
            stage_call(show_setup_files, 1);
        }
        cut_right(&bar, 8);
        if (ui_button_if(stage_can(3), cut_right(&bar, 86), BUTTON_PLAIN, ICON_FOLDER_OPEN, "Load")) {
            stage_call(show_setup_files, 0);
        }
        cut_right(&bar, 8);
    }
    if (!has_car(team, seat)) {
        fill_round(area, 10, theme.panel);
        ui_empty(area, ICON_CAR, form("%s has not been built", seat_text(seat)), "Build it on the page Seat & car.");
        return;
    }
    if (page_context != BLUEPRINTS) {
        bar = cut_top(&area, 44);
        cut_top(&area, 12);
        fill_round(bar, 8, theme.panel);
        bar = inset(bar, 20, 0);
        if (stage_can(33)) {
            if (text_link(cut_right(&bar, 80), "Share out")) {
                stage_press(33);
            }
            cut_right(&bar, 14);
        }
        text_in(cut_left(&bar, 158), FONT_BODY_BOLD, 14, theme.text, ALIGN_LEFT, "Mechanics' time left");
        number_in(cut_right(&bar, 190), FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT,
                  form("%s of %s hours", grouped(teams[player_team].mechanics.available), grouped(teams[player_team].mechanics.capacity)));
        cut_right(&bar, 16);
        ui_bar(centred(bar, bar.w, 6), teams[player_team].mechanics.capacity > 0
               ? (float)teams[player_team].mechanics.available / teams[player_team].mechanics.capacity : 0, theme.accent);
    }
    top = cut_top(&area, (area.h - 16) * 0.53f);
    cut_top(&area, 16);
    wings(cut_left(&top, top.w * 0.42f), car);
    cut_left(&top, 16);
    gearbox(top, car);
    suspension(cut_left(&area, area.w * 0.46f), car);
    cut_left(&area, 16);
    tyres_and_brakes(cut_left(&area, (area.w - 16) / 2), car);
    cut_left(&area, 16);
    ballast(area, car);
}

/* Wind tunnel ------------------------------------------------------------------------------------------------------------ */

static void tunnel_dial(struct area area, int angle, int control, int is_free, const char *name)
{
    int middle_x = control == 4 ? 0x1ea : 0x230, wanted;
    struct area picture = cut_left(&area, 130), line;
    float value = angle / 90.0f;

    fill_round(picture, 8, theme.back);
    clip_push(picture);
    wing_picture(inset(picture, 8, 10), angle, control == 4);
    clip_pop();
    cut_left(&area, 20);
    area = centred(area, area.w, 76);
    line = cut_top(&area, 28);
    text_in(line, FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, name);
    if (is_free && ui_slider(cut_top(&area, 30), &value)) {
        wanted = (int)(value * 90 + 0.5f);
        if (wanted != angle) {
            double turn = (wanted + (wanted > 0 ? 0.4 : 0)) / 57.0;

            stage_press_point(control, middle_x + (int)floor(20000 * cos(turn) + 0.5), 0x5c - (int)floor(20000 * sin(turn) + 0.5));
        }
    } else if (!is_free) {
        ui_bar(centred(cut_top(&area, 30), area.w - 16, 6), value, theme.accent);
    }
    number_in(line, FONT_NARROW_BOLD, 24, theme.text, ALIGN_RIGHT, form("%d\xB0", (int)(value * 90 + 0.5f)));
    slider_ends(cut_top(&area, 18), "More speed", "More grip");
}

static void speed_dial(struct area area, const char *name, int speed)
{
    float x = area.x + area.w / 2, radius = (area.h < area.w ? area.h : area.w) * 0.42f, y = area.y + area.h * 0.52f;
    float share = ui_ease(ui_name(speed_dial, name[0]), speed / 235.0f, 200);

    share = share > 1 ? 1 : share < 0 ? 0 : share;
    draw_ring(x, y, radius, 12, -0.35f, 0.35f, theme.hover);
    if (share > 0.005f) {
        draw_ring(x, y, radius, 12, -0.35f, -0.35f + 0.7f * share, theme.accent);
    }
    number_in(area_of(area.x, y - 30, area.w, 48), FONT_NARROW_BOLD, 46, speed > 0 ? theme.text : theme.faint, ALIGN_CENTRE,
              speed > 0 ? form("%d", speed) : "-");
    text_in(area_of(area.x, y + 18, area.w, 20), FONT_BODY, 13, theme.soft, ALIGN_CENTRE, "mph");
    text_in(area_of(area.x, y + radius * 0.72f + 8, area.w, 22), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_CENTRE, name);
}

static void wind_tunnel(struct area area)
{
    int team = player_team, seat = looked_at_seat(), is_running = wind_tunnel_state != 0;
    const struct chassis *car = &chassis[team][seat];
    struct area bar = cut_top(&area, 44), left, inside;

    cut_top(&area, 16);
    if (ui_button(cut_right(&bar, 120), is_running ? BUTTON_PLAIN : BUTTON_QUIET, ICON_CHECK, "Done")) {
        stage_press(1);
    }
    cut_right(&bar, 10);
    if (is_running) {
        if (ui_button(cut_right(&bar, 160), BUTTON_DANGER, ICON_SQUARE, "Stop")) {
            stage_press(3);
        }
    } else if (ui_button(cut_right(&bar, 160), BUTTON_MAIN, ICON_WIND, "Start the fan")) {
        stage_press(2);
    }
    ui_heading(bar, form("Wind tunnel \xB7 %s", seat_text(seat)));
    left = cut_left(&area, area.w * 0.5f);
    cut_left(&area, 20);
    inside = ui_card(cut_top(&left, (left.h - 20) * 0.5f), "Wings");
    tunnel_dial(row_of(inside, 0, (inside.h - 14) / 2, 14), car->front_wing, 4, !is_running, "Front");
    tunnel_dial(row_of(inside, 1, (inside.h - 14) / 2, 14), car->rear_wing, 5, !is_running, "Rear");
    cut_top(&left, 20);
    fill_round(left, 10, theme.panel);
    clip_push(left);
    if (is_running) {
        int i;

        for (i = 0; i < 26; i++) { /* the air */
            float y = left.y + left.h * (i + 0.5f) / 26, speed = 0.32f + (i * 7 % 5) * 0.05f;
            float x = left.x + fmodf(ui.now * speed + i * 137.0f, left.w + 160) - 160;

            line_between(x, y, x + 70 + i * 13 % 60, y, 1.5f, fade(theme.info, 0.35f));
        }
        ui.wants_frame = 1;
    }
    car_shape(inset(left, 40, 30), team_colour(team));
    clip_pop();
    inside = ui_card(area, "Speed that the car would reach");
    text_wrapped(cut_bottom(&inside, 62), FONT_BODY, 13.5f, 19, theme.soft, is_running
                 ? "The wings are locked while the fan runs."
                 : "Set the wings and start the fan. Flat wings are fast on the straights, steep ones in the corners; a front"
                   " and rear wing that do not match lose speed in both.");
    cut_bottom(&inside, 10);
    speed_dial(row_of(inside, 0, (inside.h - 10) / 2, 10), "Straights", wind_tunnel_straight_speed);
    speed_dial(row_of(inside, 1, (inside.h - 10) / 2, 10), "Corners", wind_tunnel_corner_speed);
}

/* Who drives which car ------------------------------------------------------------------------------------------------- */

static void swap_drivers(int seats)
{
    use_control(3 + seats / 10);
    if (ui_mode == 10) {
        use_panel_control(1 + seats % 10);
        use_panel_control(0);
    }
}

static void swap_cars(int seats)
{
    use_control(6 + seats / 10);
    if (ui_mode == 10) {
        use_panel_control(1 + seats % 10);
        use_panel_control(0);
    }
}

static void swap_line(struct area area, const char *label, int seat, int first_control, void (*swap)(int))
{
    int i, count = 0;
    struct area name = cut_left(&area, 86);

    ui_label(name, label);
    for (i = 0; i < 3; i++) {
        if (i != seat) {
            if (ui_button_if(stage_can(first_control + seat) && stage_can(first_control + i), column(area, count++, 2, 8),
                             BUTTON_PLAIN, ICON_NONE, seat_text(i))) {
                stage_call(swap, seat * 10 + i);
            }
        }
    }
}

static void seat_card(struct area area, int seat)
{
    const struct chassis *car = &chassis[player_team][seat];
    struct area inside, line, face, corner;
    int driver = season_driver(player_team, seat), average;
    unsigned int problems = 0;

    inside = ui_card_with(area, seat_text(seat), &corner);
    text_in(corner, FONT_NARROW_BOLD, 19, theme.accent, ALIGN_RIGHT, seat < 2 ? form("#%d", teams[player_team].car_number[seat]) : "");
    swap_line(cut_bottom(&inside, 36), "Swap cars", seat, 6, swap_cars);
    cut_bottom(&inside, 8);
    swap_line(cut_bottom(&inside, 36), "Swap drivers", seat, 3, swap_drivers);
    cut_bottom(&inside, 16);
    line = cut_top(&inside, inside.h * 0.32f > 84 ? (inside.h * 0.32f > 130 ? 130 : inside.h * 0.32f) : 84);
    if (driver < 0) {
        fill_round(line, 8, theme.raised);
        text_in(line, FONT_BODY_MEDIUM, 14.5f, theme.soft, ALIGN_CENTRE, "No driver in this seat");
    } else {
        face = cut_left(&line, line.h * 0.86f);
        draw_portrait(driver, face, 8);
        cut_left(&line, 14);
        line = centred(line, line.w, 66);
        draw_flag_of(drivers[driver].country, line.x, line.y + 1, 14);
        cut_top(&line, 20);
        text_in(cut_top(&line, 24), FONT_NARROW_BOLD, 19, theme.text, ALIGN_LEFT, driver_text(driver));
        text_in(cut_top(&line, 20), FONT_BODY, 13, drivers[driver].absence_races != 0 ? theme.bad : theme.soft, ALIGN_LEFT,
                drivers[driver].absence_races != 0 ? "Cannot race now" : seat == 2 ? "Test driver" : "Race driver");
    }
    cut_top(&inside, 14);
    if (!has_car(player_team, seat)) {
        ui_empty(inside, ICON_CAR, "No car", "Order one with Buy chassis and engines.");
        return;
    }
    line = cut_bottom(&inside, 3 * 24.0f);
    cut_bottom(&inside, 6);
    average = average_condition(player_team, seat);
    if (inside.h > 50) {
        car_shape(inside, team_colour(player_team));
    }
    ui_pair(cut_top(&line, 24), "Chassis", form("%s, built for %d", trimmed(car->name), car->season_built + 1996));
    face = cut_top(&line, 24);
    ui_pair(face, "Condition", form("%d%%", average));
    ui_bar(area_of(face.x + 78, face.y + 10, face.w - 78 - 50, 5), average / 100.0f, condition_colour(average));
    face = cut_top(&line, 24);
    text_in(face, FONT_BODY, 14, theme.soft, ALIGN_LEFT, "Ready to race");
    if (teams[player_team].absent != 0 || !car_is_legal(player_team, seat, &problems)) {
        text_in(face, FONT_BODY_BOLD, 14, theme.bad, ALIGN_RIGHT, "Not legal");
    } else {
        text_in(face, FONT_BODY_BOLD, 14, car->engine_fitted ? theme.good : theme.bad, ALIGN_RIGHT, car->engine_fitted ? "Yes" : "No engine");
    }
}

static void seat_and_car(struct area area)
{
    struct area bar = cut_top(&area, 40);
    int i;

    cut_top(&area, 16);
    tool(&bar, 2, BUTTON_MAIN, ICON_SHOPPING_BAG, "Buy chassis and engines", NULL);
    text_in(bar, FONT_BODY, 14, theme.soft, ALIGN_LEFT, "Who sits in which car on race day. A driver who moves up gains morale, the other loses it.");
    for (i = 0; i < 3; i++) {
        seat_card(column(area, i, 3, 20), i);
    }
}

static void buy_parts(struct area area)
{
    int i, engine = teams[player_team].engine < 16 ? teams[player_team].engine : 0, price = engines[engine].price;
    int year = teams[player_team].chassis_percent >= 100 ? season_number + 1996 : teams[player_team].chassis_year;
    struct area bar, foot, card;

    if (page_has_icon_bar) {
        bar = cut_top(&area, 40);
        cut_top(&area, 16);
        if (ui_button(cut_right(&bar, 110), BUTTON_PLAIN, ICON_CHECK, "Done")) {
            stage_press(1);
        }
        cut_right(&bar, 16);
        ui_heading(bar, "Chassis and engines");
    } else {
        foot = foot_of(&area);
        if (foot_button(&foot, BUTTON_MAIN, ICON_CHECK, "Continue")) {
            stage_press(1);
        }
    }
    card = cut_top(&area, 92);
    cut_top(&area, 20);
    fill_round(card, 10, theme.panel);
    card = inset(card, 24, 14);
    ui_stat(column(card, 0, 3, 20), form("A chassis for %d", year), money(chassis_order_cost(player_team, 1)), NULL, 0);
    ui_stat(column(card, 1, 3, 20), form("Engine \xB7 %s", trimmed(engine_names + engines[engine].name * 20)),
            price <= 0 ? "Free" : money(price), "With your contract", 0);
    ui_stat(column(card, 2, 3, 20), "In the bank", money((int)teams[player_team].cash), NULL, (int)teams[player_team].cash < 0 ? theme.bad : 0);
    for (i = 0; i < 3; i++) {
        const struct chassis *car = &chassis[player_team][i];
        int is_old = has_car(player_team, i) && car->season_built + 1996 < year;
        struct area inside = ui_card(column(area, i, 3, 20), seat_text(i)), line;

        line = cut_bottom(&inside, 42);
        if (ui_button_if(stage_can(3 + 2 * i), line, car->engine_fitted ? BUTTON_PLAIN : BUTTON_MAIN, ICON_ZAP,
                         car->engine_fitted ? "New engine" : "Buy engine")) {
            stage_press(3 + 2 * i);
        }
        cut_bottom(&inside, 8);
        line = cut_bottom(&inside, 42);
        if (ui_button_if(stage_can(2 + 2 * i), line, has_car(player_team, i) && !is_old ? BUTTON_PLAIN : BUTTON_MAIN, ICON_CAR,
                         has_car(player_team, i) ? "New chassis" : "Buy chassis")) {
            stage_press(2 + 2 * i);
        }
        cut_bottom(&inside, 14);
        line = cut_bottom(&inside, 52);
        ui_pair(cut_top(&line, 26), "Chassis", !has_car(player_team, i) ? "None" : is_old
                ? form("%d, out of date", car->season_built + 1996) : form("%d", car->season_built + 1996));
        ui_pair(cut_top(&line, 26), "Engine", car->engine_fitted ? "Fitted" : "None");
        if (has_car(player_team, i)) {
            car_shape(inset(inside, 6, 6), team_colour(player_team));
        } else if (inside.h > 60) {
            car_shape(inset(inside, 6, 6), theme.hover);
        }
    }
}

const struct screen car_screens[] = {
    {draw_internals_page, SCREEN_EITHER, internals, "Internals", 1},
    {draw_externals_page, SCREEN_EITHER, bodywork, "Bodywork", 2},
    {draw_driver_aids_page, SCREEN_EITHER, driver_aids, "Driver aids", 3},
    {draw_car_setup_page, SCREEN_EITHER, setup_page, "Set-up", 4},
    {draw_seat_and_car_page, SCREEN_EITHER, seat_and_car, "Seat and car", 5},
    {draw_buy_parts_page, SCREEN_EITHER, buy_parts, "New chassis and engines", 5},
    {draw_wind_tunnel_page, SCREEN_EITHER, wind_tunnel, "Wind tunnel", 4},
    {draw_part_shelf_panel, SCREEN_PANEL, part_stock},
    {draw_pick_internal_part_panel, SCREEN_PANEL, part_stock},
    {draw_new_parts_panel, SCREEN_PANEL, refit},
    {draw_staff_time_panel, SCREEN_PANEL, share_time},
    {draw_other_car_designs_panel, SCREEN_PANEL, other_teams},
    {draw_copy_plans_panel, SCREEN_PANEL, copy_setup},
    {draw_acquire_part_panel, SCREEN_PANEL, acquire},
    {0}};
