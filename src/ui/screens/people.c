/* The staff: the four departments with their heads and assistants, everybody at a glance, and who is injured. */
#include <string.h>

#include "art.h"
#include "game.h"
#include "people.h"
#include "stage.h"

extern int kept_assistants[5], kept_assistant_salaries[5];
void draw_staff_page(), draw_personnel_summary_page(), draw_injured_drivers_page();

/* Shared ------------------------------------------------------------------------------------------------------------ */

struct person staff_person(int job, int index)
{
    static const struct chief *const tables[] = {designers, engineers, mechanics};
    static char *const names[] = {designer_names, engineer_names, mechanic_names, commercial_manager_names};
    struct person person;

    memset(&person, 0, sizeof(person));
    index = index < 0 || index > 32 ? 0 : index;
    if (job == 3) {
        const struct commercial_manager *record = &commercial_managers[index];

        person.name = trimmed(names[3] + record->id * 0x14);
        person.team = record->team;
        person.age = record->age;
        person.ability = record->ability;
        person.morale = record->morale;
        person.salary = record->salary;
        person.length = record->contract_length;
        person.left = record->contract_left;
        person.commission = record->commission;
        person.assistants = record->assistants;
        person.assistant_salary = record->assistant_salary;
    } else {
        const struct chief *record = &tables[job][index];

        person.name = trimmed(names[job] + record->id * 0x14);
        person.team = record->team;
        person.age = record->age;
        person.ability = record->ability;
        person.morale = record->morale;
        person.salary = record->salary;
        person.length = record->contract_length;
        person.left = record->contract_left;
        person.race_bonus = record->race_bonus;
        person.title_bonus = record->championship_bonus;
        person.assistants = record->assistants;
        person.assistant_salary = record->assistant_salary;
    }
    return person;
}

int job_now(void)
{
    return staff_kind >= 4 && staff_kind <= 7 ? staff_kind - 4 : 0;
}

const char *job_name(int job)
{
    static const char *const names[] = {"Chief designer", "Chief engineer", "Chief mechanic", "Commercial manager"};

    return names[job];
}

const char *morale_word(int morale)
{
    static const char *const words[] = {"Very low", "Low", "Average", "High", "Very high"};

    return words[morale < 0 ? 0 : morale > 4 ? 4 : morale];
}

const char *ability_word(int ability)
{
    static const char *const words[] = {"Fair", "Average", "Reasonable", "Good", "Very good", "Excellent", "Great",
                                        "Superb", "Outstanding", "Ace"};

    return words[ability < 0 ? 0 : ability > 9 ? 9 : ability];
}

int staff_talks_held(int job, int index)
{
    static const int places[] = {0, 2, 1, 3}; /* the record has the mechanic before the engineer */

    return teams[player_team].staff_talks[places[job]][index];
}

const char *plain(const char *text)
{
    char *copy = (char *)trimmed(text), *at;

    for (at = copy; *at != 0; at++) {
        if (*at == '~' || *at == '\n') {
            *at = ' ';
        }
    }
    return trimmed(copy);
}

const char *seat_name(int seat)
{
    return seat == 0 ? "Driver 1" : seat == 1 ? "Driver 2" : "Test driver";
}

const char *absence_text(int driver)
{
    int races = drivers[driver].absence_races;

    if (races == 0) {
        return "";
    }
    if (drivers[driver].absence_cause == 100) {
        return "Injured, will not return";
    }
    return form("%s, out for %d race%s", drivers[driver].absence_cause == 0 ? "Ill" : "Injured", races, races == 1 ? "" : "s");
}

const char *driver_team_text(int driver)
{
    int team = drivers[driver].team;

    if (team >= PLAYED_TEAMS || !is_in_championship(team)) {
        return drivers[driver].age < 21 ? "Karting" : "Formula 3000";
    }
    return team_text(team);
}

int next_driver(int team, int seat)
{
    const struct contract *contract = &teams[team].contracts[seat + 4];

    return contract->is_signed && contract->person < 78 ? contract->person : -1;
}

int is_signed_elsewhere(int driver)
{
    int team, seat;

    for (team = 0; team < PLAYED_TEAMS; team++) {
        for (seat = 0; seat < 3; seat++) {
            if (is_in_championship(team) && next_driver(team, seat) == driver) {
                return 1;
            }
        }
    }
    return 0;
}

/* Only the drivers have photographs. */
void draw_initials(struct area area, const char *name, colour of)
{
    const char *last = strrchr(name, ' ');
    float size = area.h * 0.42f;

    fill_round(area, area.h / 7, blend(theme.raised, of, 0.32f));
    text_in(area, FONT_NARROW_BOLD, size, theme.text, ALIGN_CENTRE,
            last != NULL && last[1] != 0 ? form("%c%c", name[0], last[1]) : form("%c", name[0]));
}

void draw_person_head(struct area area, const char *name, const char *text, colour of)
{
    draw_initials(cut_left(&area, area.h), name, of);
    cut_left(&area, 16);
    area = centred(area, area.w, 54);
    text_in(cut_top(&area, 32), FONT_NARROW_BOLD, 27, theme.text, ALIGN_LEFT, name);
    text_in(area, FONT_BODY, 14, theme.soft, ALIGN_LEFT, text);
}

void draw_rating_line(struct area area, const char *label, int value, int most, const char *word)
{
    struct area head = cut_top(&area, 20);

    ui_label(head, label);
    text_in(head, FONT_BODY_BOLD, 13.5f, theme.text, ALIGN_RIGHT, word);
    cut_top(&area, 3);
    ui_rating(cut_top(&area, 8), value, most);
}

int team_strip(struct area area, int team)
{
    int i, clicked = -1;
    float x = area.x;

    for (i = 0; i < PLAYED_TEAMS; i++) {
        struct area tile = area_of(x, area.y, area.h, area.h);

        if (!is_in_championship(i)) {
            continue;
        }
        if (ui_press(tile)) {
            clicked = i;
        }
        ui_tip(team_text(i));
        if (i == team || ui_is_hot() || ui_has_focus()) {
            frame_round(inset(tile, -4, -4), 9, 2, i == team ? theme.accent : theme.faint);
        }
        draw_logo(i, tile);
        x += area.h + 14;
    }
    return clicked;
}

int teams_between(int from, int to)
{
    int steps = 0;

    while (from != to && steps < PLAYED_TEAMS) {
        do {
            from = (from + 1) % PLAYED_TEAMS;
        } while (!is_in_championship(from));
        steps++;
    }
    return steps;
}

void event_continue(struct area *area, const char *label, int control)
{
    struct area foot = cut_bottom(area, 44);

    cut_bottom(area, 18);
    if (ui_button(cut_right(&foot, 220), BUTTON_MAIN, ICON_NONE, label) || ui_key(KEY_RETURN)) {
        stage_press(control);
    }
}

float scroll_bar(struct area area, float content)
{
    return content > area.h ? 18.0f : 0;
}

struct area dialog_buttons(struct area *inside)
{
    struct area foot = cut_bottom(inside, 44);

    cut_bottom(inside, 16);
    return foot;
}

/* A department ------------------------------------------------------------------------------------------------------- */

static void head_card(struct area area, int job, const struct person *head)
{
    const struct contract *next = &teams[player_team].contracts[job];
    int has_next = next->person != NO_CONTRACT, year = current_year + 1;
    struct area inside, foot;

    fill_round(area, 10, theme.panel);
    inside = inset(area, 22, 22);
    draw_person_head(cut_top(&inside, 68), head->name, form("%s \xB7 Age %d", job_name(job), head->age), theme.accent);
    cut_top(&inside, 20);
    draw_rating_line(cut_top(&inside, 32), "Ability", head->ability + 1, 10, ability_word(head->ability));
    cut_top(&inside, 12);
    draw_rating_line(cut_top(&inside, 32), "Department morale", head->morale + 1, 5, morale_word(head->morale));
    cut_top(&inside, 18);
    fill(cut_top(&inside, 1), theme.line);
    cut_top(&inside, 10);
    ui_pair(cut_top(&inside, 26), "Salary per season", money(head->salary));
    if (job == 3) {
        ui_pair(cut_top(&inside, 26), "Share of the sponsors' money", form("%d%%", head->commission));
    } else {
        ui_pair(cut_top(&inside, 26), "Bonus for a win", money(head->race_bonus));
        ui_pair(cut_top(&inside, 26), "Bonus for the championship", money(head->title_bonus));
    }
    ui_pair(cut_top(&inside, 26), "Contract",
            head->left > 1 ? form("Until the end of %d", current_year + head->left - 1) : "Ends after this season");

    foot = cut_bottom(&inside, 44);
    if (ui_button_if(!has_next, foot, BUTTON_MAIN, ICON_HANDSHAKE, form("Find a head for %d", year))) {
        stage_press(18);
    }
    ui_tip(form("Talk to %s, or to somebody else", head->name));
    cut_bottom(&inside, 12);
    if (inside.h >= 40) {
        struct area note = cut_bottom(&inside, 40);

        draw_icon_in(has_next ? ICON_CIRCLE_CHECK : ICON_CLOCK, cut_left(&note, 30), 20, has_next ? theme.good : theme.warn);
        text_in(cut_top(&note, 20), FONT_BODY_BOLD, 14, theme.text, ALIGN_LEFT,
                has_next ? form("%s has signed for %d", trimmed(next->name), year) : form("Nobody has signed for %d", year));
        text_in(note, FONT_BODY, 13, theme.soft, ALIGN_LEFT,
                has_next ? form("%s a season", money(next->salary)) : "The best assistant would take over");
    }
}

static void open_department(int job)
{
    icon_bar_choice(8 + job);
}

static int assistants_of(const struct person *head)
{
    int i, count = 0;

    for (i = 0; i < 5; i++) {
        count += head->assistants[i];
    }
    return count;
}

static int wages_of(const struct person *head)
{
    int i, wages = 0;

    for (i = 0; i < 5; i++) {
        wages += head->assistants[i] * head->assistant_salary[i];
    }
    return wages;
}

static void assistants_card(struct area area, int job, const struct person *head)
{
    static const char *const qualities[] = {"Trainee", "Average", "Good", "Very good", "Excellent"};
    static const char *const heads[] = {"Quality", "Employed", "Salary each", "Together"};
    float widths[] = {0, 150, 120, 120}, gap = area.w < 640 ? 10.0f : 20.0f;
    static const int fewest[] = {1, 2, 3, 1}; /* as staff_page_action */
    struct area corner, inside = ui_card_with(area, "Assistants", &corner), cells[4], line;
    int count = assistants_of(head), i, k, is_changed = 0;
    float height;

    for (i = 0; i < 5; i++) {
        is_changed |= kept_assistants[i] != head->assistants[i];
    }
    if (is_changed && ui_button(centred(cut_right(&corner, 140), 140, 32), BUTTON_QUIET, ICON_HISTORY, "Undo changes")) {
        stage_queue_press(17); /* the original's Cancel, which also leaves the page */
        stage_call(open_department, job);
    }
    if (area.w < 640) {
        widths[1] = 130;
        widths[2] = 84;
        widths[3] = 84;
    }
    line = cut_top(&inside, 22);
    ui_columns(inset(line, 12, 0), widths, 4, gap, cells);
    for (k = 0; k < 4; k++) {
        text_in(cells[k], FONT_BODY_MEDIUM, 12.5f, theme.soft, k == 0 ? ALIGN_LEFT : k == 1 ? ALIGN_CENTRE : ALIGN_RIGHT, heads[k]);
    }
    cut_top(&inside, 4);
    height = (inside.h - 40) / 5;
    height = height > 54 ? 54 : height;
    for (i = 0; i < 5; i++) {
        int level = 4 - i, number = head->assistants[level], change;

        line = cut_top(&inside, height);
        ui_row(line, i, 0, 0);
        ui_columns(inset(line, 12, 0), widths, 4, gap, cells);
        ui_rating(centred(cut_left(&cells[0], 64), 64, 8), level + 1, 5);
        cut_left(&cells[0], 16);
        text_in(cells[0], FONT_BODY_MEDIUM, 15, theme.text, ALIGN_LEFT, qualities[level]);
        change = ui_stepper(centred(cells[1], widths[1], 32), grouped(number), number > 0 && count > fewest[job], number < 50);
        if (change != 0) {
            stage_press((change > 0 ? 6 : 11) + i);
        }
        number_in(cells[2], FONT_BODY_MEDIUM, 14.5f, theme.soft, ALIGN_RIGHT, money(head->assistant_salary[level]));
        number_in(cells[3], FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_RIGHT, money(number * head->assistant_salary[level]));
    }
    text_in(cut_bottom(&inside, 22), FONT_BODY, 13, theme.soft, ALIGN_LEFT,
            form("At least %d in all, at most 50 of each quality. Changes apply at once.", fewest[job]));
}

static void costs_card(struct area area, const struct person *head)
{
    int wages = wages_of(head), whole = wages + head->salary, all = 0, i;
    struct area inside = ui_card(area, "What it costs"), line, bar, part;

    for (i = 0; i < 4; i++) {
        int chief = chief_of(i, player_team);

        if (chief >= 0) {
            struct person other = staff_person(i, chief);

            all += other.salary + wages_of(&other);
        }
    }
    part = cut_left(&inside, inside.w * 0.36f);
    ui_stat(cut_top(&part, 70), "Per season", money(whole),
            form("%s after each race", money(whole / (rules.races_in_season ? rules.races_in_season : 16))), 0);
    cut_left(&inside, 24);
    line = cut_top(&inside, 24);
    ui_pair(line, "Head of the department", money(head->salary));
    line = cut_top(&inside, 24);
    ui_pair(line, form("%d assistant%s", assistants_of(head), assistants_of(head) == 1 ? "" : "s"), money(wages));
    cut_top(&inside, 8);
    bar = cut_top(&inside, 8);
    ui_bar(bar, all > 0 ? (float)whole / all : 0, theme.accent);
    text_in(cut_top(&inside, 24), FONT_BODY, 13, theme.soft, ALIGN_LEFT,
            form("%d%% of the wages of all four departments, %s", all > 0 ? (int)(100.0f * whole / all + 0.5f) : 0, money(all)));
}

static void department(struct area area)
{
    int job = job_now(), chief = chief_of(job, player_team);
    struct person head;
    struct area left;

    if (chief < 0) {
        ui_empty(area, ICON_USERS, form("No %s", job_name(job)), "The department has no head.");
        return;
    }
    head = staff_person(job, chief);
    left = cut_left(&area, area.w * 0.36f);
    cut_left(&area, 20);
    left.h = left.h > 640 ? 640 : left.h;
    head_card(left, job, &head);
    assistants_card(cut_top(&area, left.h - 180), job, &head);
    cut_top(&area, 20);
    costs_card(cut_top(&area, 160), &head);
}

/* Everybody ---------------------------------------------------------------------------------------------------------- */

struct post {
    const char *role, *now, *text, *next;
    int is_open; /* nobody for the next season */
    int page;
    enum ui_icon icon;
};

static struct post staff_post(int team, int job)
{
    static const enum ui_icon icons[] = {ICON_PENCIL_RULER, ICON_COG, ICON_WRENCH, ICON_BRIEFCASE};
    const struct contract *contract = &teams[team].contracts[job];
    int chief = chief_of(job, team);
    struct post post;

    memset(&post, 0, sizeof(post));
    post.role = job_name(job);
    post.page = 8 + job;
    post.icon = icons[job];
    post.now = post.next = "Nobody";
    post.text = "";
    post.is_open = 1;
    if (chief >= 0) {
        struct person head = staff_person(job, chief);

        post.now = head.name;
        post.text = form("%s, age %d", ability_word(head.ability), head.age);
        if (contract->person != NO_CONTRACT) {
            post.next = contract->person == ASSISTANT ? trimmed(contract->name) : staff_person(job, contract->person).name;
            post.is_open = 0;
        } else if (head.left != 1) {
            post.next = head.name;
            post.is_open = 0;
        }
    }
    return post;
}

static struct post driver_post(int team, int seat)
{
    int driver = season_driver(team, seat), next = next_driver(team, seat);
    struct post post;

    memset(&post, 0, sizeof(post));
    post.role = seat_name(seat);
    post.page = 12;
    post.icon = ICON_USER_ROUND;
    post.now = driver >= 0 ? driver_text(driver) : "Nobody";
    post.text = "";
    if (driver >= 0) {
        int left = drivers[driver].contract_races_left;

        post.text = form("%d more race%s", left, left == 1 ? "" : "s");
        post.is_open = left <= rules.races_in_season - race_index;
    }
    post.next = next >= 0 ? form("%s, %d races", driver_text(next), teams[team].contracts[seat + 4].races) : "Nobody";
    post.is_open = next < 0 && (driver < 0 || post.is_open);
    if (!post.is_open && next < 0) {
        post.next = driver_text(driver);
    }
    return post;
}

static void summary(struct area area)
{
    static const float widths[] = {200, 0, 0, 40};
    int team = page_choice_1 >= 0 && page_choice_1 < PLAYED_TEAMS ? page_choice_1 : player_team, clicked, i, k;
    struct area strip = cut_top(&area, 44), cells[4], inside, line, side, head;
    const struct team *record = &teams[team];
    float height;

    clicked = team_strip(strip, team);
    if (clicked >= 0 && clicked != team) {
        for (i = teams_between(team, clicked); i > 0; i--) {
            stage_queue_press(2);
        }
    }
    cut_top(&area, 20);
    area.h = area.h > 620 ? 620 : area.h;
    side = cut_right(&area, area.w * 0.3f);
    cut_right(&area, 20);

    fill_round(area, 10, theme.panel);
    inside = inset(area, 20, 14);
    line = cut_top(&inside, 28);
    ui_columns(inset(line, 12, 0), widths, 4, 16, cells);
    ui_label(cells[1], form("In %d", current_year));
    ui_label(cells[2], "Next contract");
    height = inside.h / 7;
    for (i = 0; i < 7; i++) {
        struct post post = i < 3 ? driver_post(team, i) : staff_post(team, i - 3);

        line = inset(cut_top(&inside, height), 0, 1);
        if (ui_row(line, i, 0, team == player_team)) {
            stage_call(icon_bar_choice, post.page);
        }
        ui_columns(inset(line, 12, 0), widths, 4, 16, cells);
        draw_icon_in(post.icon, cut_left(&cells[0], 26), 18, theme.faint);
        cut_left(&cells[0], 6);
        text_in(cells[0], FONT_BODY_MEDIUM, 14, theme.soft, ALIGN_LEFT, post.role);
        head = centred(cells[1], cells[1].w, 40);
        text_in(cut_top(&head, 22), FONT_BODY_BOLD, 15.5f, theme.text, ALIGN_LEFT, post.now);
        text_in(head, FONT_BODY, 13, theme.soft, ALIGN_LEFT, post.text);
        if (post.is_open) {
            draw_icon_in(ICON_CIRCLE_ALERT, cut_left(&cells[2], 24), 16, theme.warn);
        }
        text_in(cells[2], FONT_BODY_MEDIUM, 14.5f, post.is_open ? theme.warn : theme.text, ALIGN_LEFT,
                post.is_open ? "Still open" : post.next);
        if (team == player_team) {
            draw_icon_in(ICON_CHEVRON_RIGHT, cells[3], 16, theme.faint);
        }
    }

    fill_round(side, 10, theme.panel);
    fill_round(area_of(side.x, side.y, side.w, 5), 2.5f, team_colour(team));
    side = inset(side, 22, 22);
    head = cut_top(&side, 60);
    draw_logo(team, cut_left(&head, 60));
    cut_left(&head, 16);
    head = centred(head, head.w, 54);
    text_in(cut_top(&head, 32), FONT_NARROW_BOLD, 26, theme.text, ALIGN_LEFT, team_text(team));
    text_in(head, FONT_BODY, 14, theme.soft, ALIGN_LEFT, manager_text(team));
    cut_top(&side, 18);
    ui_pair(cut_top(&side, 27), "Home circuit", trimmed(tracks[record->home_circuit].name));
    ui_pair(cut_top(&side, 27), "Country", country_text(tracks[record->home_circuit].country));
    ui_pair(cut_top(&side, 27), "Engine", trimmed(manufacturer_names + engines[record->engine].manufacturer * 0x14));
    if (record->engine_races_left != 16 && record->engine_races_left < 16) {
        ui_pair(cut_top(&side, 27), "Next engine", trimmed(manufacturer_names + record->engine_races_left * 0x14));
    } else {
        ui_pair(cut_top(&side, 27), "Engine contract",
                record->engine_seasons == 4 ? "None" : form("%d season%s", record->engine_seasons, record->engine_seasons == 1 ? "" : "s"));
    }
    cut_top(&side, 12);
    fill(cut_top(&side, 1), theme.line);
    cut_top(&side, 16);
    line = cut_top(&side, 56);
    ui_stat(column(line, 0, 2, 12), "Championship", race_index == 0 ? "\x97" : ordinal(record->position + 1), NULL, 0);
    ui_stat(column(line, 1, 2, 12), "Points", grouped(record->points), NULL, 0);
    line = cut_top(&side, 56);
    for (k = 0; k < 3; k++) {
        static const char *const labels[] = {"Wins", "2nd places", "3rd places"};

        ui_stat(column(line, k, 3, 8), labels[k],
                grouped(k == 0 ? record->season_wins : k == 1 ? record->season_seconds : record->season_thirds), NULL, 0);
    }
}

/* Injured ------------------------------------------------------------------------------------------------------------- */

static void injured(struct area area)
{
    int list[78], count = 0, i;
    struct area inside, rows;

    for (i = 0; i < 78; i++) {
        if (drivers[i].absence_races != 0 && drivers[i].team < PLAYED_TEAMS) {
            list[count++] = i;
        }
    }
    if (count == 0) {
        ui_empty(area, ICON_HEART_PULSE, "Everybody is fit", "Drivers who cannot race are listed here.");
        return;
    }
    area.w = area.w > 860 ? 860 : area.w;
    if (area.h > count * 72.0f + 62) {
        area.h = count * 72.0f + 62;
    }
    inside = ui_card(area, count == 1 ? "One driver cannot race" : form("%d drivers cannot race", count));
    rows = ui_scroll(inside, count * 72.0f);
    for (i = 0; i < count; i++) {
        int driver = list[i], races = drivers[driver].absence_races, is_over = drivers[driver].absence_cause == 100;
        struct area line = inset(cut_top(&rows, 72), 0, 2), text;

        ui_row(line, i, is_player(drivers[driver].team), 0);
        line = inset(line, 12, 6);
        draw_portrait(driver, cut_left(&line, 56), 6);
        cut_left(&line, 16);
        text = centred(cut_right(&line, 190), 190, 44);
        text_in(cut_top(&text, 26), FONT_NARROW_BOLD, 21, is_over ? theme.bad : theme.warn, ALIGN_RIGHT,
                is_over ? "For good" : form("%d race%s", races, races == 1 ? "" : "s"));
        text_in(text, FONT_BODY, 13, theme.soft, ALIGN_RIGHT, is_over ? "Will not race again" : "Still to miss");
        draw_icon_in(drivers[driver].absence_cause == 0 ? ICON_THERMOMETER : ICON_STETHOSCOPE, cut_right(&line, 40), 18, theme.soft);
        text_in(cut_right(&line, 70), FONT_BODY_MEDIUM, 14, theme.soft, ALIGN_RIGHT,
                drivers[driver].absence_cause == 0 ? "Illness" : "Injury");
        text = centred(line, line.w, 44);
        text_in(cut_top(&text, 24), FONT_BODY_BOLD, 16, theme.text, ALIGN_LEFT, driver_text(driver));
        text_in(text, FONT_BODY, 13, theme.soft, ALIGN_LEFT,
                form("%s \xB7 %s", team_text(drivers[driver].team), seat_name(drivers[driver].seat)));
    }
    ui_scroll_end();
}

const struct screen people_screens[] = {
    {draw_staff_page, SCREEN_PAGE, department, "Staff", 8},
    {draw_personnel_summary_page, SCREEN_PAGE, summary, "Staff", 33},
    {draw_injured_drivers_page, SCREEN_PAGE, injured, "Injured drivers", 13},
    {0}};
