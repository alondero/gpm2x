/* The factory: next year's chassis, research projects, the parts that the engineers develop, buildings, and a look at what
 * other teams have. */
#include <stdio.h>
#include <string.h>

#include "art.h"
#include "garage.h"

extern int mouse_x;
extern int facility_build_costs[], facility_sale_values[], facility_running_costs[];
void draw_car_design_page(), draw_research_projects_page(), draw_research_project_page(), draw_manufacturing_page(),
    draw_facilities_page(), draw_acquire_technology_page(), draw_research_menu_page();
void show_research_projects_page(void);
void show_research_project_page(void);
void show_staff_time_panel(int line);
int unshared_line_percent(int team, int role);
int newest_part(int team, int component);
int team_has_test_car(int team);
int technology_cost(int team, int line);

static const struct team *own_team(void)
{
    return &teams[player_team];
}

/* What a department would do in a race weekend with this much of its time, by its size now. */
static int work_with(const struct department *department, int percent)
{
    return (department->capacity + department->output) * percent / 100;
}

/* How the time of a department is divided, with a slider. first: what the slider is for, second: the rest. */
static void time_split(struct area area, const char *first, const char *second, int percent, int less, int more, int bar, int bar_left)
{
    float value = percent / 100.0f;
    struct area line = cut_top(&area, 54);
    int wanted;

    text_in(area_of(line.x, line.y, line.w / 2, 18), FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_LEFT, first);
    text_in(area_of(line.x + line.w / 2, line.y, line.w / 2, 18), FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_RIGHT, second);
    number_in(area_of(line.x, line.y + 18, 120, 34), FONT_NARROW_BOLD, 30, theme.accent, ALIGN_LEFT, form("%d%%", percent));
    number_in(area_of(line.x + line.w - 120, line.y + 18, 120, 34), FONT_NARROW_BOLD, 30, theme.soft, ALIGN_RIGHT,
              form("%d%%", 100 - percent));
    line = cut_top(&area, 36);
    if (ui_icon_button_if(percent > 0, cut_left(&line, 36), ICON_MINUS, "Less")) {
        stage_press(less);
    }
    if (ui_icon_button_if(percent < 100, cut_right(&line, 36), ICON_PLUS, "More")) {
        stage_press(more);
    }
    if (ui_slider(inset(line, 6, 0), &value)) {
        wanted = (int)(value * 100 + 0.5f);
        if (wanted != percent) {
            stage_press_point(bar, bar_left + wanted, 0x80);
        }
    }
}

/* Next year's car ------------------------------------------------------------------------------------------------------ */

static void car_design(struct area area)
{
    const struct team *team = own_team();
    int done = team->chassis_percent > 100 ? 100 : team->chassis_percent, share = 100 - team->line_share[0].overall;
    int year = current_year + (team->chassis_year >= current_year), left = rules.races_in_season - race_index;
    int work = work_with(&team->design, share), races, designer = chief_of(0, player_team);
    struct area card = cut_left(&area, area.w * 0.60f), inside, drawing, part;
    float step;

    work = team->facility_state[3] == 2 ? work * 6 / 5 : work;
    step = team->chassis_work_needed > 0 ? work / (team->chassis_work_needed * 10.0f) : 0;
    races = done >= 100 ? 0 : step > 0.01f ? (int)((100 - done) / step + 0.999f) : 999;
    cut_left(&area, 20);
    fill_round(card, 10, theme.panel);
    inside = inset(card, 28, 24);
    text_in(cut_top(&inside, 44), FONT_DISPLAY, 38, theme.text, ALIGN_LEFT, form("The %d car", year));
    text_wrapped(cut_top(&inside, 44), FONT_BODY, 14.5f, 20, theme.soft,
            done >= 100 ? "The design is finished. New chassis are built to it."
            : "A new chassis has less air resistance than an old one. Finish it before the season starts.");
    part = cut_bottom(&inside, 76);
    ui_stat(column(part, 0, 3, 16), "Design finished", form("%d%%", done), NULL, done >= 100 ? theme.good : 0);
    ui_stat(column(part, 1, 3, 16), "At this pace", done >= 100 ? "Done" : races > 99 ? "Never" : races == 1 ? "1 race" : form("%d races", races),
            done >= 100 ? NULL : "until it is ready", done >= 100 ? theme.good : races > left ? theme.bad : theme.good);
    ui_stat(column(part, 2, 3, 16), "Season", left == 1 ? "1 race" : form("%d races", left), "still to come", 0);
    cut_bottom(&inside, 16);
    ui_bar_with_mark(cut_bottom(&inside, 10), done / 100.0f, step * left + done >= 100 ? 1 : (step * left + done) / 100,
                     done >= 100 ? theme.good : theme.accent);
    if (done < 100) {
        ui_press(area_of(inside.x, inside.y + inside.h, inside.w, 10));
        ui_tip("The mark is what will be finished when the season ends");
    }
    drawing = inset(inside, 30, 18);
    car_shape(drawing, theme.hover); /* what is drawn already, from the nose on */
    clip_push(area_of(drawing.x, drawing.y, drawing.w * done / 100, drawing.h));
    car_shape(drawing, team_colour(player_team));
    clip_pop();
    if (done > 0 && done < 100) {
        float x = drawing.x + drawing.w * done / 100;

        line_between(x, drawing.y, x, drawing.y + drawing.h, 2, theme.text);
    }

    inside = ui_card(cut_top(&area, 230), "The designers' time");
    time_split(inside, "Design", "Research", share, 3, 2, 4, 0x14);
    text_in(cut_bottom(&inside, 20), FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, "Counts from the next race on");
    cut_top(&area, 20);
    inside = ui_card(area, "What makes them faster");
    ui_pair(cut_top(&inside, 30), "Chief designer", designer < 0 ? "None" : form("%d of 10", designers[designer].ability));
    ui_pair(cut_top(&inside, 30), "CAD network, half as fast again", team->facility_state[0] == 2 ? "In use" : "Not built");
    ui_pair(cut_top(&inside, 30), "Wind tunnel, a fifth faster", team->facility_state[3] == 2 ? "In use" : "Not built");
    if (inside.h > 44 && ui_button(cut_bottom(&inside, 40), BUTTON_PLAIN, ICON_FACTORY, "See the facilities")) {
        stage_call((void (*)(int))icon_bar_choice, 6);
    }
}

/* Research ------------------------------------------------------------------------------------------------------------- */

static const char *const roles[] = {"Designers", "Engineers", "Mechanics"};

static int wanted_line, wanted_role, wanted_share;

static void set_line_share(int unused)
{
    int bar = 6 + 3 * wanted_role;

    (void)unused;
    page_choice_2 = wanted_line;
    show_research_project_page();
    mouse_x = page_controls[bar].left + 4 + wanted_share;
    use_control(bar);
}

static void share_staff_time(int role)
{
    show_research_projects_page();
    show_staff_time_panel(role);
}

static unsigned int work_of(const struct line_work *work, int role)
{
    return role == 0 ? work->design : role == 1 ? work->engineering : work->mechanics;
}

/* The mechanics finish with a quarter of the others' work (advance_lines). */
static float line_part_done(int line, int role)
{
    float needed = (float)work_of(&own_team()->line_needed[line], role) * (role == 2 ? 0.25f : 1);
    float done = needed <= 0 ? 0 : work_of(&own_team()->line_done[line], role) / needed;

    return done > 1 ? 1 : done;
}

static void research_row(struct area row, int line, const float *widths)
{
    const struct team *team = own_team();
    struct area cells[5], cell;
    int level = team->line_progress[line], role, wanted, is_banned = (rules.banned_driver_aids & 1 << line) != 0;

    fill_round(row, 8, line % 2 == 0 ? theme.panel : blend(theme.back, theme.panel, 0.55f));
    ui_columns(inset(row, 18, 0), widths, 5, 26, cells);
    cell = centred(cells[0], cells[0].w, 38);
    text_in(cut_top(&cell, 21), FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, component_text(COMPONENTS + line));
    text_in(cell, FONT_BODY, 12.5f, is_banned ? theme.warn : theme.soft, ALIGN_LEFT,
            is_banned ? "Banned this season" : level >= 100 ? "Fully developed" : form("Next: level %d", level / 10 + 1));
    ui_rating(area_of(cells[1].x, row.y + row.h / 2 - 4, cells[1].w, 8), level / 10, 10);
    for (role = 0; role < 3; role++) {
        int share = team->line_share[role].line[line], most = share + unshared_line_percent(player_team, role);
        float value = share / 100.0f, done = line_part_done(line, role);
        int is_waiting = role > 0 && line_part_done(line, role - 1) < 0.5f && (role == 1 || line_part_done(line, 1) < 0.5f);

        cell = cells[role + 2];
        if (level >= 100) {
            text_in(cell, FONT_BODY, 13, theme.faint, ALIGN_LEFT, "Complete");
            continue;
        }
        cell = centred(cell, cell.w, 40);
        wanted = share;
        {
            struct area line_1 = cut_top(&cell, 24), number = cut_right(&line_1, 44);

            if (ui_set_slider(line_1, &value)) {
                wanted = (int)(value * 100 + 0.5f);
                wanted = wanted > most ? most : wanted;
                if (wanted != share) {
                    wanted_line = line;
                    wanted_role = role;
                    wanted_share = wanted;
                    stage_call(set_line_share, 0);
                }
            }
            wanted = (int)(value * 100 + 0.5f);
            number_in(number, FONT_BODY_BOLD, 14, wanted > most ? theme.warn : wanted > 0 ? theme.text : theme.faint, ALIGN_RIGHT,
                      form("%d%%", wanted > most ? most : wanted));
        }
        cut_top(&cell, 1);
        text_in(cell, FONT_BODY, 12, done >= 1 ? theme.good : is_waiting && share > 0 ? theme.warn : theme.faint, ALIGN_LEFT,
                done >= 1 ? "Their part is done" : is_waiting ? form("Can start after the %s", role == 1 ? "designers" : "engineers")
                : done <= 0 ? "Not started" : form("%d%% of their part done", (int)(done * 100)));
    }
}

static void research(struct area area)
{
    static const float widths[] = {190, 128, 0, 0, 0};
    struct area head = cut_top(&area, 70), cells[5], list;
    float tall;
    int role, i;

    cut_top(&area, 10);
    ui_columns(inset(head, 18, 0), widths, 5, 26, cells);
    text_wrapped(area_of(cells[0].x - 18, head.y + 2, cells[1].x + cells[1].w - cells[0].x + 18, 66), FONT_BODY, 13.5f, 19, theme.soft,
                 "Every level goes from the designers to the engineers, who can start once half the design is done, and"
                 " then to the mechanics.");
    for (role = 0; role < 3; role++) {
        const struct line_share *share = &own_team()->line_share[role];
        struct area cell = cells[role + 2], line = cut_top(&cell, 26);
        int left = unshared_line_percent(player_team, role);

        if (text_link(cut_right(&line, 60), "Change")) {
            stage_call(share_staff_time, role);
        }
        ui_tip("How much of their time goes to research at all");
        text_in(line, FONT_NARROW_BOLD, 19, theme.text, ALIGN_LEFT, roles[role]);
        text_in(cut_top(&cell, 20), FONT_BODY, 13, theme.soft, ALIGN_LEFT, form("%d%% of their time", share->overall));
        text_in(cut_top(&cell, 20), FONT_BODY_MEDIUM, 13, left > 0 && share->overall > 0 ? theme.warn : theme.soft, ALIGN_LEFT,
                left > 0 ? form("%d%% of it is unused", left) : "All of it is used");
    }
    tall = (area.h + 6) / 9;
    tall = tall < 52 ? 52 : tall > 72 ? 72 : tall;
    list = ui_scroll(area, 9 * tall - 6);
    for (i = 0; i < 9; i++) {
        research_row(area_of(list.x, list.y + i * tall, list.w, tall - 6), i, widths);
    }
    ui_scroll_end();
}

/* Parts of the own factory ----------------------------------------------------------------------------------------------- */

/* The page has the inside of the car or the bodywork; the other half is one press of a button away. */
static int bar_of(int component)
{
    int i;

    for (i = 7; i < (int)control_count; i += 3) {
        if (page_controls[i].value + page_choice_1 == component && page_controls[i].value < 100) {
            return i;
        }
    }
    return -1;
}

static void set_part_share(int unused)
{
    int bar;

    (void)unused;
    if (wanted_line >= PARTS_OF_BODY != (page_choice_1 != 0)) {
        use_control(2);
    }
    bar = bar_of(wanted_line);
    if (bar > 0) {
        mouse_x = page_controls[bar].left + 0x19 + wanted_share;
        use_control(bar);
    }
}

static int is_newest(int component)
{
    int count = part_count[component];

    return count > 0 && count <= 16 && teams[player_team].part_owned[component][count - 1] == count - 1;
}

static int races_until_part(int component)
{
    const struct team *team = own_team();
    int stage = team->part_stage[component], progress = team->part_progress[component], races;
    int work = team->part_allocation[component] * work_with(&team->engineering, 100 - team->line_share[1].overall) / 100;
    int has_facility = team->facility_state[component < PARTS_OF_BODY ? 4 : 2] == 2;

    for (races = 0; stage < team->part_stages_needed[component]; races++) {
        if (races > 98 || work <= 0) {
            return 99;
        }
        progress += work;
        if (progress > team->part_progress_needed[component]) {
            stage += has_facility && (stage == 2 || stage == 5) ? 2 : 1;
            progress = 0;
        }
    }
    return races;
}

static void part_line(struct area row, int number, int component)
{
    const struct team *team = own_team();
    int share = team->part_allocation[component], stage = team->part_stage[component], wanted, free, most, races;
    int needed = team->part_stages_needed[component] > 0 ? team->part_stages_needed[component] : 10;
    int is_done = is_newest(component), next = part_count[component] - 1; /* a team develops the last one of the table */
    float value = share / 100.0f;
    struct area name, number_area;

    if (component == 15 && !is_done && newest_part(player_team, component) != next - 1) {
        next--; /* this one takes two */
    }
    fill_round(inset(row, -10, 0), 6, number % 2 ? blend(theme.panel, theme.raised, 0.6f) : theme.panel);
    row = centred(row, row.w, 40);
    name = cut_left(&row, row.w * 0.44f);
    text_in(cut_top(&name, 21), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, component_text(component));
    text_in(name, FONT_BODY, 12.5f, theme.soft, ALIGN_LEFT,
            is_done || next < 0 ? "The best there is" : form("Next: %s", part_text(component, next)));
    cut_left(&row, 14);
    if (is_done || stage >= 10) {
        draw_icon_in(ICON_CIRCLE_CHECK, cut_left(&row, 20), 17, theme.good);
        cut_left(&row, 8);
        text_in(row, FONT_BODY_MEDIUM, 13.5f, theme.soft, ALIGN_LEFT, is_done ? "Complete" : "Finished for this season");
        return;
    }
    free = 100;
    for (most = 0; most < COMPONENTS; most++) {
        free -= team->part_allocation[most];
    }
    most = share + (free > 0 ? free : 0);
    name = cut_top(&row, 23);
    number_area = cut_right(&name, 44);
    if (ui_set_slider(name, &value)) {
        wanted = (int)(value * 100 + 0.5f);
        wanted = wanted > most ? most : wanted;
        if (wanted != share) {
            wanted_line = component;
            wanted_share = wanted;
            stage_call(set_part_share, 0);
        }
    }
    wanted = (int)(value * 100 + 0.5f);
    number_in(number_area, FONT_BODY_BOLD, 14, wanted > most ? theme.warn : wanted > 0 ? theme.text : theme.faint, ALIGN_RIGHT,
              form("%d%%", wanted > most ? most : wanted));
    races = races_until_part(component);
    text_in(cut_right(&row, 110), FONT_BODY, 12.5f, share == 0 ? theme.faint : races > rules.races_in_season - race_index ? theme.soft : theme.good, ALIGN_RIGHT,
            share == 0 ? stage > 0 ? "On hold" : "Not started" : races >= 99 ? "Takes years" : races == 1 ? "Ready in 1 race"
            : form("Ready in %d races", races));
    ui_rating(area_of(row.x, row.y + 6, row.w - 14, 6), stage > needed ? needed : stage, needed < 1 ? 1 : needed > 12 ? 12 : needed);
}

static void parts_card(struct area area, const char *title, const char *components, int count, int facility, const char *unit)
{
    struct area corner, inside = ui_card_with(area, title, &corner);
    int has_facility = own_team()->facility_state[facility] == 2, i;
    const char *text = has_facility ? "Built in your factory" : form("Without %s: hired per part", unit);
    float tall;

    text_in(corner, FONT_BODY, 13, has_facility ? theme.good : theme.warn, ALIGN_RIGHT, text);
    ui_press(area_of(corner.x + corner.w - 200, corner.y, 200, corner.h));
    ui_tip(has_facility ? "Your own facility also saves two of the steps." : "The first work on a part costs twice its price, for the machines.");
    tall = (inside.h + 4) / count;
    tall = tall < 48 ? 48 : tall > 62 ? 62 : tall;
    inside = ui_scroll(inset(inside, -10, 0), count * tall - 4);
    for (i = 0; i < count; i++) {
        part_line(area_of(inside.x + 10, inside.y + i * tall, inside.w - 20, tall - 4), i, components[i]);
    }
    ui_scroll_end();
}

static void manufacturing(struct area area)
{
    static const char inside_parts[] = {0, 1, 2, 3, 4, 5, 6, 7}, body[] = {11, 12, 13, 14, 15, 17, 18};
    const struct team *team = own_team();
    struct area bar = cut_top(&area, 64), part;
    int share = 100 - team->line_share[1].overall, free = 100, i, change;

    for (i = 0; i < COMPONENTS; i++) {
        free -= team->part_allocation[i];
    }
    cut_top(&area, 16);
    fill_round(bar, 10, theme.panel);
    bar = inset(bar, 20, 12);
    part = cut_left(&bar, 330);
    text_in(cut_top(&part, 20), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, "The engineers' time on new parts");
    text_in(part, FONT_BODY, 13, theme.soft, ALIGN_LEFT, form("The other %d%% goes to research", 100 - share));
    change = ui_stepper(centred(cut_left(&bar, 140), 140, 36), form("%d%%", share), share > 0, share < 100);
    if (change != 0) {
        stage_press(change > 0 ? 3 : 4);
    }
    part = cut_right(&bar, 330);
    text_in(cut_top(&part, 20), FONT_BODY_BOLD, 14.5f, free > 0 ? theme.warn : theme.text, ALIGN_RIGHT,
            free > 0 ? form("%d%% of it has no part to work on", free) : "All of it is given to a part");
    text_in(part, FONT_BODY, 13, theme.soft, ALIGN_RIGHT, "A finished part joins your stock");
    parts_card(column(area, 0, 2, 20), "Internals", inside_parts, sizeof(inside_parts), 4, "a manufacturing unit");
    parts_card(column(area, 1, 2, 20), "Bodywork", body, sizeof(body), 2, "a carbon fibre unit");
}

/* Buildings ------------------------------------------------------------------------------------------------------------ */

static void facilities(struct area area)
{
    static const struct {
        enum ui_icon icon;
        const char *name, *text;
    } buildings[] = {
        {ICON_PENCIL_RULER, "CAD network", "The designers work half as fast again"},
        {ICON_LAPTOP, "CAM network", "The engineers work half as fast again"},
        {ICON_LAYERS, "Carbon fibre unit", "Build new bodywork yourself, and sooner"},
        {ICON_WIND, "Wind tunnel", "Free use for the wings; chassis design is a fifth faster"},
        {ICON_FACTORY, "Manufacturing unit", "Build new internals yourself, and sooner"},
        {ICON_GAUGE, "Testing rig", "New chassis and engines need fewer test laps"}};
    const struct team *team = own_team();
    int i;

    for (i = 0; i < 6; i++) {
        struct area card = column(area_of(area.x, area.y + (i / 3) * ((area.h - 20) / 2 + 20), area.w, (area.h - 20) / 2), i % 3, 3, 20);
        struct area inside, line;
        int state = team->facility_state[i], can_pay = facility_build_costs[i] <= (int)team->cash;

        fill_round(card, 10, state == 2 ? blend(theme.panel, theme.good, 0.07f) : theme.panel);
        inside = inset(card, 22, 20);
        line = cut_top(&inside, 46);
        fill_round(area_of(line.x, line.y, 46, 46), 10, state == 2 ? blend(theme.panel, theme.good, 0.25f) : theme.raised);
        draw_icon_in(buildings[i].icon, cut_left(&line, 46), 24, state == 2 ? theme.good : state == 1 ? theme.warn : theme.soft);
        cut_left(&line, 14);
        text_in(cut_top(&line, 26), FONT_NARROW_BOLD, 21, theme.text, ALIGN_LEFT, buildings[i].name);
        text_in(line, FONT_BODY_MEDIUM, 13, state == 2 ? theme.good : state == 1 ? theme.warn : theme.faint, ALIGN_LEFT,
                state == 2 ? "In use" : state == 1 ? form("Ready in %d %s", team->facility_races_left[i],
                                                           team->facility_races_left[i] == 1 ? "race" : "races") : "Not built");
        cut_top(&inside, 12);
        text_wrapped(cut_top(&inside, 40), FONT_BODY, 14, 19, theme.soft, buildings[i].text);
        line = cut_bottom(&inside, 42);
        if (state == 0) {
            if (ui_button_if(can_pay && stage_can(4 + i), line, BUTTON_PLAIN, ICON_HAMMER, "Build")) {
                stage_press(4 + i);
            }
            ui_tip(can_pay ? "It is ready after 16 races" : "You do not have the money for it");
        } else if (state == 2) {
            if (ui_button(line, BUTTON_QUIET, ICON_BANKNOTE, "Sell")) {
                stage_press(4 + i);
            }
        } else {
            ui_bar(centred(line, line.w, 8), 1 - team->facility_races_left[i] / 16.0f, theme.warn);
        }
        cut_bottom(&inside, 10);
        if (inside.h >= 76) {
            inside = cut_bottom(&inside, 78);
        }
        ui_pair(cut_top(&inside, 26), "Construction", money(facility_build_costs[i]));
        ui_pair(cut_top(&inside, 26), "Maintenance per race", money(facility_running_costs[i]));
        if (inside.h >= 20) {
            ui_pair(cut_top(&inside, 26), "Sells for", money(facility_sale_values[i]));
        }
    }
}

/* What other teams have ------------------------------------------------------------------------------------------------ */

static int chosen_team = -1;

static void investigate(int unused)
{
    (void)unused;
    if (page_choice_1 != chosen_team) {
        int i;

        for (i = 3; i < (int)control_count; i++) {
            if (page_controls[i].value == chosen_team) {
                use_control(i);
                break;
            }
        }
    }
    if (page_choice_1 == chosen_team) {
        use_control(1);
    }
}

static void acquire_technology(struct area area)
{
    static const float widths[] = {0, 220, 150, 140, 150};
    static const char *const heads[] = {"Team", "Manager", "Championship", "", "Fee"};
    struct area cells[5], card = area, inside, list, line;
    int i, count = 0, may_ask = own_team()->technology_enquiries == 0;

    line = cut_top(&card, 44);
    text_in(line, FONT_BODY, 14.5f, theme.soft, ALIGN_LEFT, may_ask
            ? "Your security officer tries to get at the plans of another team. The fee is lost when their security is too tight."
            : "You have the plans of a team already. The next enquiry is possible after the race.");
    fill_round(card, 10, theme.panel);
    inside = inset(card, 14, 14);
    ui_columns(inset(cut_top(&inside, 26), 14, 0), widths, 5, 16, cells);
    for (i = 0; i < 5; i++) {
        text_in(cells[i], FONT_BODY_MEDIUM, 12.5f, theme.soft, i == 4 ? ALIGN_RIGHT : ALIGN_LEFT, heads[i]);
    }
    for (i = 3; i < 16 && i < (int)control_count && page_controls[i].value < PLAYED_TEAMS; i++) {
        count++;
    }
    list = ui_scroll(inside, count * 42.0f);
    for (i = 3; i < 3 + count; i++) {
        int team = page_controls[i].value, has_failed;

        if (team < 0 || team >= PLAYED_TEAMS) {
            continue;
        }
        has_failed = (own_team()->enquiries & 1 << team) != 0;
        line = area_of(list.x, list.y + (i - 3) * 42, list.w, 40);
        if (ui_row(line, i, team == page_choice_1, may_ask)) {
            chosen_team = team;
            stage_call(investigate, 0);
        }
        ui_columns(inset(line, 14, 0), widths, 5, 16, cells);
        fill_round(centred(cut_left(&cells[0], 6), 4, 20), 2, team_colour(team));
        cut_left(&cells[0], 12);
        text_in(cells[0], FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, team_text(team));
        text_in(cells[1], FONT_BODY, 14, theme.soft, ALIGN_LEFT, manager_text(team));
        text_in(cells[2], FONT_BODY, 14, theme.soft, ALIGN_LEFT, race_index == 0 ? "-" : ordinal(teams[team].position + 1));
        if (has_failed) {
            ui_chip(cells[3].x, cells[3].y + 9, "Failed before", theme.warn);
            ui_press(cells[3]);
            ui_tip("Another enquiry into this team fails too, until next season");
        }
        draw_icon_in(ICON_SEARCH, cut_right(&cells[4], 34), 16, may_ask ? theme.accent : theme.faint);
        number_in(cells[4], FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_RIGHT, money((6 - teams[team].security_adviser) * 10000));
    }
    ui_scroll_end();
}

/* How many of their designs beat what the own team has. kind: 0 internals, 1 bodywork, 2 driver aids. */
static int better_designs(int team, int kind)
{
    int i, count = 0;

    if (kind == 2) {
        for (i = 0; i < 9; i++) {
            count += teams[team].line_progress[i] > own_team()->line_progress[i];
        }
        return count;
    }
    for (i = kind == 0 ? 0 : PARTS_OF_BODY; i < (kind == 0 ? PARTS_OF_BODY : COMPONENTS); i++) {
        if (i != 8 && i != 9 && i != 10 && i != 16) {
            count += part_level(team, i, newest_part(team, i)) > part_level(player_team, i, newest_part(player_team, i));
        }
    }
    return count;
}

/* The plans of another team are open. */
static void plans(struct area area)
{
    static const struct {
        enum ui_icon icon;
        const char *title, *text;
    } ways[] = {{ICON_COG, "Internals", "Engine bay, gearbox, suspension, brakes"},
                {ICON_CAR, "Bodywork", "Wings, side pods, floor"},
                {ICON_GAUGE, "Driver aids", "What they have developed, and how far"},
                {ICON_SLIDERS_HORIZONTAL, "Set-up", "Copy it to a car of yours"}};
    struct area foot = foot_of(&area), head = cut_top(&area, 60);
    int team = looked_at_team(), i;

    if (foot_button(&foot, BUTTON_MAIN, ICON_CHECK, "Finish")) {
        stage_press(5);
    }
    draw_logo(team, centred(cut_left(&head, 56), 52, 52));
    cut_left(&head, 16);
    text_wrapped(centred(head, head.w, 44), FONT_BODY, 16, 22, theme.soft,
            form("Here are the plans of the %s cars. Look for designs that are better than yours: you can offer a deal, or take one.",
                 team_text(team)));
    if (area.h > 330) {
        area = centred(area, area.w, 330);
    }
    for (i = 0; i < 4; i++) {
        struct area card = column(area, i, 4, 20), inside;
        int clicked = ui_press(card);

        fill_round(card, 12, ui_is_hot() ? theme.hover : theme.panel);
        if (ui_has_focus()) {
            frame_round(card, 12, 2, theme.text);
        }
        if (clicked) {
            stage_press(1 + i);
        }
        inside = inset(card, 24, 24);
        draw_icon(ways[i].icon, inside.x, inside.y, 40, team_colour(team));
        if (i < 3) {
            int count = better_designs(team, i);
            struct area note = area_of(inside.x, inside.y + 62, inside.w, 80);

            number_in(cut_top(&note, 46), FONT_NARROW_BOLD, 44, count > 0 ? theme.warn : theme.faint, ALIGN_LEFT, form("%d", count));
            text_in(cut_top(&note, 20), FONT_BODY_MEDIUM, 13.5f, theme.soft, ALIGN_LEFT, "better than yours");
        }
        cut_top(&inside, inside.h - 92);
        text_in(cut_top(&inside, 34), FONT_NARROW_BOLD, 26, theme.text, ALIGN_LEFT, ways[i].title);
        text_wrapped(inside, FONT_BODY, 14, 20, theme.soft, ways[i].text);
    }
}

const struct screen factory_screens[] = {
    {draw_car_design_page, SCREEN_PAGE, car_design, "Next car", 21},
    {draw_research_projects_page, SCREEN_PAGE, research, "Research", 20},
    {draw_research_project_page, SCREEN_PAGE, research, "Research", 20},
    {draw_manufacturing_page, SCREEN_PAGE, manufacturing, "Manufacturing", 7},
    {draw_facilities_page, SCREEN_PAGE, facilities, "Facilities", 6},
    {draw_acquire_technology_page, SCREEN_PAGE, acquire_technology, "Other teams' technology", 22},
    {draw_research_menu_page, SCREEN_EVENT, plans, "Their plans"},
    {0}};
