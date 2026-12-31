/* Contracts: whom the agency has, the talks with somebody, and the letters and questions that come of them. */
#include <stdlib.h>
#include <string.h>

#include "../../port/talk.h"
#include "art.h"
#include "event.h"
#include "game.h"
#include "people.h"
#include "stage.h"

#define STAFF_TALKS 3
#define DRIVER_TALKS 5
#define SEASONS_AT_MOST 5 /* staff_reply refuses more */

extern int page_choice_3, asking_price, offered_driver, replaced_driver, panel_control_count, letter_subject;
extern char *contract_person_name;
extern unsigned int illegal_letter_number;
extern unsigned char event_index;
extern unsigned char *component_names[], *research_line_names[];
int driver_can_be_approached(int driver);
int driver_is_known(int driver);
int next_contract_salary(int team, int seat);
int team_with_next_staff(int kind, int person);
void draw_recruitment_panel(), draw_staff_offer_page(), draw_driver_offer_page(), draw_signing_panel(), draw_join_now_panel(),
    draw_termination_panel(), draw_contract_expired_panel(), draw_vacancy_panel(), draw_letter_page(),
    draw_illegal_car_letter_page();

/* The agency ---------------------------------------------------------------------------------------------------------- */

static const char *employer(const struct person *person)
{
    return person->team < PLAYED_TEAMS && is_in_championship(person->team) ? team_text(person->team) : "Unemployed";
}

static void agency_row(struct area line, const struct area *cells, const struct person *person, int is_assistant, int is_taken)
{
    colour of = is_taken ? theme.faint : theme.text;

    (void)line;
    if (is_assistant) {
        text_in(cells[0], FONT_BODY_BOLD, 14.5f, of, ALIGN_LEFT, "Your best assistant");
        text_in(cells[1], FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, team_text(player_team));
        text_in(cells[3], FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, "Not known");
        return;
    }
    text_in(cells[0], FONT_BODY_BOLD, 14.5f, of, ALIGN_LEFT, person->name);
    text_in(cells[1], FONT_BODY, 13.5f, is_player(person->team) ? theme.accent : theme.soft, ALIGN_LEFT, employer(person));
    number_in(cells[2], FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, form("%d", person->age));
    ui_rating(centred(cells[3], cells[3].w, 7), person->ability + 1, 10);
    number_in(cells[4], FONT_BODY_MEDIUM, 13.5f, of, ALIGN_RIGHT, money(person->salary));
    if (is_taken) {
        draw_icon_in(ICON_LOCK, cells[5], 14, theme.faint);
    }
}

/* The original has two pages of rows: persons 0 to 14 below the assistant, then 15 to 30. */
static void choose_person(int person)
{
    int page = person == ASSISTANT || person < 15 ? 0 : 1;

    if (page != (page_choice_1 != 0)) {
        stage_queue_press(1);
    }
    stage_queue_press(person == ASSISTANT ? 3 : page == 0 ? person + 4 : person - 12);
}

static void agency(struct area area)
{
    static const float widths[] = {0, 130, 40, 130, 100, 20};
    static const char *const heads[] = {"Name", "Works for", "Age", "Ability", "Salary", ""};
    float height = ui.height - 40 > 690 ? 690 : ui.height - 40;
    int job = job_now(), order[31], count = 0, i, k, is_taken,
        chosen = page_choice_1 == 0 && page_choice_2 == -1 ? ASSISTANT : page_choice_1 + page_choice_2;
    struct area inside = ui_modal(820, height, form("Find a %s", job == 3 ? "commercial manager" : job == 0 ? "chief designer"
                                                    : job == 1 ? "chief engineer" : "chief mechanic")),
                foot = dialog_buttons(&inside), cells[6], list, line;

    (void)area;
    text_in(cut_top(&inside, 22), FONT_BODY, 14, theme.soft, ALIGN_LEFT,
            form("For the season of %d. A lock means: already signed for it.", current_year + 1));
    cut_top(&inside, 8);
    line = cut_top(&inside, 22);
    cut_right(&line, scroll_bar(inside, 32 * 38.0f));
    ui_columns(inset(line, 12, 0), widths, 6, 16, cells);
    for (k = 0; k < 5; k++) {
        text_in(cells[k], FONT_BODY_MEDIUM, 12.5f, theme.soft, k == 2 || k == 4 ? ALIGN_RIGHT : ALIGN_LEFT, heads[k]);
    }
    for (i = 0; i < 31; i++) { /* the best first */
        int ability = staff_person(job, i).ability;

        for (k = count++; k > 0 && staff_person(job, order[k - 1]).ability < ability; k--) {
            order[k] = order[k - 1];
        }
        order[k] = i;
    }
    list = ui_scroll(inside, 32 * 38.0f);
    for (i = 0; i < 32; i++) {
        int index = i == 0 ? ASSISTANT : order[i - 1];
        struct person person = staff_person(job, index);

        line = inset(row_of(list, i, 38, 0), 0, 1);
        if (!ui_in_sight(line)) {
            continue;
        }
        if (ui_row(line, i, index == chosen, 1)) {
            choose_person(index);
        }
        ui_columns(inset(line, 12, 0), widths, 6, 16, cells);
        agency_row(line, cells, &person, i == 0, i > 0 && team_with_next_staff(job + 4, index) != 14);
    }
    ui_scroll_end();
    is_taken = chosen != ASSISTANT && chosen >= 0 && chosen < 32 && team_with_next_staff(job + 4, chosen) != 14;
    if (ui_button_if(!is_taken, cut_right(&foot, 200), BUTTON_MAIN, ICON_HANDSHAKE, "Start talks")) {
        stage_press(2);
    }
    ui_tip(is_taken ? "Has already signed for that season" : "Nothing is agreed before both sides say yes");
    if (ui_button(cut_left(&foot, 120), BUTTON_QUIET, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_press(0);
    }
}

/* The offer ----------------------------------------------------------------------------------------------------------- */

/* What the player has typed goes to the page only with the offer: the page has something to say about each number, and
 * would say it after every key. */
static char typed[4][10];
static unsigned int typed_for = ~0u;

static void keep_offer(int first)
{
    int i;

    if (typed_for == stage_visit() || ui_mode == 10) {
        return;
    }
    typed_for = stage_visit();
    for (i = 0; i < 4; i++) {
        const char *text = trimmed(stage_field(first + i));

        memcpy(typed[i], text, strlen(text) < 9 ? strlen(text) + 1 : 9);
        typed[i][9] = 0;
    }
}

static void set_number(int field, int number)
{
    const char *text = form("%d", number < 0 ? 0 : number > 99999999 ? 99999999 : number);

    memcpy(typed[field], text, strlen(text) + 1);
}

static int step_for(int number)
{
    return number >= 2000000 ? 100000 : number >= 200000 ? 10000 : number >= 20000 ? 1000 : number >= 2000 ? 500 : 50;
}

/* A number with its buttons; is_money 0 counts by one. */
static void offer_field(struct area *inside, int field, const char *label, const char *meaning, int is_money, int most)
{
    struct area head = cut_top(inside, 20), line = cut_top(inside, 36), button;
    int number = atoi(typed[field]), step = is_money ? step_for(number) : 1;

    text_in(head, FONT_BODY_MEDIUM, 13.5f, theme.text, ALIGN_LEFT, label);
    text_in(head, FONT_BODY, 13, theme.soft, ALIGN_RIGHT, meaning);
    cut_top(inside, 12);
    button = cut_left(&line, 36);
    if (ui_icon_button_if(number > (is_money ? 0 : 1), button, ICON_MINUS, NULL)) {
        set_number(field, number - step < (is_money ? 0 : 1) ? (is_money ? 0 : 1) : number - step);
    }
    button = cut_right(&line, 36);
    if (ui_icon_button_if(number < most, button, ICON_PLUS, NULL)) {
        set_number(field, number + step);
    }
    if (ui_text_field(inset(line, 8, 0), typed[field], is_money ? 9 : 3)) {
        char *from = typed[field], *to = typed[field];

        for (; *from != 0; from++) {
            if (*from >= '0' && *from <= '9') {
                *to++ = *from;
            }
        }
        *to = 0;
    }
}

static void send_offer(int first, int count, int lowest_salary, int button)
{
    int i;

    if (atoi(typed[0]) < lowest_salary) {
        set_number(0, lowest_salary);
    }
    if (atoi(typed[1]) < 1) {
        set_number(1, 1);
    }
    for (i = 0; i < count; i++) {
        stage_queue_text(first + i, typed[i][0] != 0 ? typed[i] : "0");
    }
    stage_queue_press(button);
}

/* The latest words at the bottom, like messages. */
static void conversation(struct area area, const char *name, const char *hint)
{
    const struct talk_line *lines;
    int count = talk_lines(&lines), i;
    float heights[32], whole = 0, y;
    struct area inside = ui_card(area, form("Talks with %s", name)), list;

    if (count == 0) {
        struct area middle = centred(inside, inside.w - 40, 130);

        draw_icon_in(ICON_HANDSHAKE, cut_top(&middle, 54), 34, theme.faint);
        text_in(cut_top(&middle, 26), FONT_NARROW_BOLD, 20, theme.text, ALIGN_CENTRE, "No offer yet");
        text_wrapped(middle, FONT_BODY, 14, 20, theme.soft, hint);
        return;
    }
    for (i = 0; i < count; i++) {
        struct area box = area_of(0, 0, (inside.w - 12) * 0.84f - 28, 0);

        heights[i] = text_wrapped(box, FONT_BODY, 14, 20, 0, plain(lines[i].text)) + 20;
        whole += heights[i] + (i + 1 < count && lines[i + 1].is_answer == lines[i].is_answer ? 4 : 12);
    }
    list = ui_scroll(inside, whole);
    y = list.y;
    for (i = 0; i < count; i++) {
        float width = (inside.w - 12) * 0.84f;
        int is_answer = lines[i].is_answer;
        struct area box;

        if (heights[i] < 42) { /* one line: only as wide as the words */
            float needed = text_wide(FONT_BODY, 14, plain(lines[i].text)) + 30;

            width = needed < width ? needed : width;
        }
        box = area_of(is_answer ? list.x : list.x + inside.w - 12 - width, y, width, heights[i]);
        fill_round(box, 10, is_answer ? theme.raised : blend(theme.panel, theme.accent, 0.3f));
        text_wrapped(inset(box, 14, 10), FONT_BODY, 14, 20, theme.text, plain(lines[i].text));
        y += heights[i] + (i + 1 < count && lines[i + 1].is_answer == is_answer ? 4 : 12);
    }
    ui_scroll_end();
}

static void patience(struct area *inside, int held, int most, const char *last)
{
    struct area line = cut_top(inside, 22);
    int left = most - held < 0 ? 0 : most - held, i;

    for (i = 0; i < most; i++) {
        fill_circle(line.x + line.w - 6 - (most - 1 - i) * 16, line.y + 11, 4.5f, i < left ? theme.good : theme.hover);
    }
    text_in(line, FONT_BODY_MEDIUM, 13.5f, left > 1 ? theme.soft : theme.warn, ALIGN_LEFT,
            left == 0 ? last : left == 1 ? "One more offer" : form("%d more offers", left));
    cut_top(inside, 12);
}

static void compare(struct area *inside, const char *title, const struct person *person, int job, int is_named)
{
    ui_label(cut_top(inside, 20), title);
    if (is_named) {
        text_in(cut_top(inside, 26), FONT_NARROW_BOLD, 20, theme.text, ALIGN_LEFT, person->name);
        cut_top(inside, 4);
    }
    draw_rating_line(cut_top(inside, 32), "Ability", person->ability + 1, 10, ability_word(person->ability));
    cut_top(inside, 8);
    ui_pair(cut_top(inside, 23), "Salary", money(person->salary));
    ui_pair(cut_top(inside, 23), "Contract", person->length == 0 ? "None" : form("%d season%s", person->length, person->length == 1 ? "" : "s"));
    if (job == 3) {
        ui_pair(cut_top(inside, 23), "Share of the sponsors' money", form("%d%%", person->commission));
    } else {
        ui_pair(cut_top(inside, 23), "Bonus for a win", money(person->race_bonus));
        ui_pair(cut_top(inside, 23), "For the championship", money(person->title_bonus));
    }
}

static void staff_offer(struct area area)
{
    int job = job_now(), index = page_choice_1 >= 0 && page_choice_1 <= ASSISTANT ? page_choice_1 : 0,
        held = staff_talks_held(job, index), can = held < STAFF_TALKS;
    struct person person = staff_person(job, index), today = staff_person(job, page_subject);
    struct area left, form_card, inside;

    keep_offer(2);
    area.h = area.h > 640 ? 640 : area.h;
    left = cut_left(&area, 310);
    cut_left(&area, 16);
    form_card = cut_right(&area, 310);
    cut_right(&area, 16);

    fill_round(left, 10, theme.panel);
    inside = inset(left, 20, 20);
    draw_person_head(cut_top(&inside, 60), person.name,
                     index == ASSISTANT ? form("Your best assistant, %d", person.age) : form("%s, %d", employer(&person), person.age),
                     theme.accent);
    cut_top(&inside, 16);
    draw_rating_line(cut_top(&inside, 32), "Morale", person.morale + 1, 5, morale_word(person.morale));
    cut_top(&inside, 14);
    compare(&inside, "Has now", &person, job, 0);
    if (index != page_subject && inside.h > 212) {
        cut_top(&inside, 14);
        fill(cut_top(&inside, 1), theme.line);
        cut_top(&inside, 12);
        compare(&inside, form("Your %s today", job == 3 ? "manager" : "chief"), &today, job, 1);
    }

    conversation(area, person.name, "Your offer and the answer appear here. Three refusals end the talks until after the next race.");

    inside = ui_card(form_card, form("Your offer for %d", current_year + 1));
    patience(&inside, held, STAFF_TALKS, "No more talks before the next race");
    offer_field(&inside, 0, "Salary for a season", money(atoi(typed[0])), 1, 99999999);
    offer_field(&inside, 1, "Seasons", form("at most %d", SEASONS_AT_MOST), 0, SEASONS_AT_MOST);
    if (job == 3) {
        offer_field(&inside, 2, "Share of the sponsors' money", form("%s%%", typed[2]), 0, 99);
    } else {
        offer_field(&inside, 2, "Bonus for a win", money(atoi(typed[2])), 1, 9999999);
        offer_field(&inside, 3, "Bonus for the championship", money(atoi(typed[3])), 1, 9999999);
    }
    text_in(cut_top(&inside, 20), FONT_BODY, 13, theme.soft, ALIGN_LEFT,
            form("Not less than %s, as an assistant earns", money(person.assistant_salary[4])));
    form_card = cut_bottom(&inside, 44);
    if (ui_button(cut_left(&form_card, 90), BUTTON_PLAIN, ICON_NONE, "Back") || ui_key(KEY_ESCAPE)) {
        stage_press(1);
    }
    cut_left(&form_card, 10);
    if (ui_button_if(can, form_card, BUTTON_MAIN, ICON_SEND, "Make offer")) {
        send_offer(2, job == 3 ? 3 : 4, person.assistant_salary[4], 6);
    }
}

static void driver_offer(struct area area)
{
    int driver = page_choice_1 >= 0 && page_choice_1 < 78 ? page_choice_1 : 0,
        seat = page_choice_3 >= 0 && page_choice_3 < 3 ? page_choice_3 : 0,
        held = teams[player_team].driver_talks[driver], can = held < DRIVER_TALKS, now = season_driver(player_team, seat);
    const struct driver *record = &drivers[driver];
    struct area left, form_card, inside, line;
    int amount, races;

    keep_offer(1);
    amount = atoi(typed[0]);
    races = atoi(typed[1]);
    area.h = area.h > 640 ? 640 : area.h;
    left = cut_left(&area, 310);
    cut_left(&area, 16);
    form_card = cut_right(&area, 310);
    cut_right(&area, 16);

    fill_round(left, 10, theme.panel);
    inside = inset(left, 20, 20);
    line = cut_top(&inside, 84);
    draw_portrait(driver, cut_left(&line, 84), 6);
    cut_left(&line, 14);
    text_in(cut_top(&line, 32), FONT_NARROW_BOLD, 23, theme.text, ALIGN_LEFT, driver_text(driver));
    draw_flag_of(record->country, line.x, line.y + 4, 14);
    text_in(area_of(line.x + 28, line.y, line.w - 28, 22), FONT_BODY, 14, theme.soft, ALIGN_LEFT,
            form("%s, %d", country_text(record->country), record->age));
    text_in(area_of(line.x, line.y + 26, line.w, 20), FONT_BODY, 14, theme.soft, ALIGN_LEFT, driver_team_text(driver));
    if (record->absence_races != 0) {
        cut_top(&inside, 8);
        text_in(cut_top(&inside, 22), FONT_BODY_MEDIUM, 14, theme.bad, ALIGN_LEFT, absence_text(driver));
    }
    cut_top(&inside, 16);
    ui_label(cut_top(&inside, 20), "Has now");
    ui_pair(cut_top(&inside, 24), record->pays_to_drive ? "Pays the team" : "Salary", money(record->salary));
    ui_pair(cut_top(&inside, 24), "Contract", form("%d of %d races left", record->contract_races_left, record->contract_races));
    if (!record->pays_to_drive) {
        ui_pair(cut_top(&inside, 24), "Bonus for a win", record->race_bonus ? money(record->race_bonus) : "None");
        ui_pair(cut_top(&inside, 24), "For the championship", record->championship_bonus ? money(record->championship_bonus) : "None");
    }
    cut_top(&inside, 14);
    fill(cut_top(&inside, 1), theme.line);
    cut_top(&inside, 12);
    ui_label(cut_top(&inside, 20), seat_name(seat));
    if (now < 0) {
        text_in(cut_top(&inside, 24), FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT, "The seat is empty");
    } else if (now == driver) {
        text_in(cut_top(&inside, 24), FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT, "A new contract for the same seat");
    } else {
        ui_pair(cut_top(&inside, 24), "In it today", driver_text(now));
        ui_pair(cut_top(&inside, 24), "Contract", form("%d races left", drivers[now].contract_races_left));
    }

    conversation(area, driver_text(driver), "Your offer and the answer appear here. A driver listens to five offers, then you have to wait for the next race.");

    inside = ui_card(form_card, "Your offer");
    patience(&inside, held, DRIVER_TALKS, "No more talks before the next race");
    offer_field(&inside, 0, record->pays_to_drive ? "The driver pays" : "Salary for the contract", money(amount), 1, 99999999);
    offer_field(&inside, 1, "Races", races > 0 ? form("%s a race", money(amount / races)) : "", 0, 99);
    if (!record->pays_to_drive) {
        offer_field(&inside, 2, "Bonus for a win", money(atoi(typed[2])), 1, 9999999);
        offer_field(&inside, 3, "Bonus for the championship", money(atoi(typed[3])), 1, 9999999);
    }
    line = cut_bottom(&inside, 44);
    if (ui_button(cut_left(&line, 90), BUTTON_PLAIN, ICON_NONE, "Back") || ui_key(KEY_ESCAPE)) {
        stage_press_value(2);
    }
    cut_left(&line, 10);
    if (ui_button_if(can && stage_can_value(1), line, BUTTON_MAIN, ICON_SEND, "Make offer")) {
        send_offer(1, record->pays_to_drive ? 2 : 4, 0, stage_control(1));
    }
    if (stage_can_value(4)) {
        cut_bottom(&inside, 10);
        if (ui_button(cut_bottom(&inside, 38), BUTTON_DANGER, ICON_USER_MINUS, "End the contract now")) {
            stage_press_value(4);
        }
    }
}

/* Questions ------------------------------------------------------------------------------------------------------------ */

static void question(struct area *inside, enum ui_icon icon, colour of, const char *text)
{
    struct area picture = cut_left(inside, 60);

    draw_icon_in(icon, cut_top(&picture, 44), 34, of);
    cut_top(inside, 4);
    cut_top(inside, text_wrapped(*inside, FONT_BODY, 16, 23, theme.text, text));
}

static void answers(struct area foot, const char *yes, const char *no, const char *leave)
{
    if (ui_button(cut_right(&foot, 190), BUTTON_MAIN, ICON_NONE, yes)) {
        stage_press(0);
    }
    cut_right(&foot, 10);
    if (ui_button(cut_right(&foot, 170), BUTTON_PLAIN, ICON_NONE, no) || (leave == NULL && ui_key(KEY_ESCAPE))) {
        stage_press(1);
    }
    if (leave != NULL && (ui_button(cut_left(&foot, 110), BUTTON_QUIET, ICON_NONE, leave) || ui_key(KEY_ESCAPE))) {
        stage_press(2);
    }
}

/* What it costs to have the new driver at once, as draw_signing_panel says it. */
static void signing(struct area area)
{
    int driver = offered_driver >= 0 && offered_driver < 78 ? offered_driver : 0,
        now = replaced_driver >= 0 && replaced_driver < 78 ? replaced_driver : -1, is_waiting = !driver_can_be_approached(driver),
        has_cancel = panel_control_count > 2, seat = now >= 0 ? drivers[now].seat : 0,
        next = now >= 0 && drivers[now].team == player_team ? next_driver(player_team, seat) : -1,
        broken = next >= 0 ? next_contract_salary(player_team, seat) : 0;
    const char *name = driver_text(driver);
    struct area inside = ui_modal(620, 250 + 26 * (is_waiting ? 0 : (asking_price != 0 && now >= 0) + (broken != 0)), is_waiting ? "A contract for later" : "Start at once?"), foot = dialog_buttons(&inside), costs;

    (void)area;
    if (is_waiting) {
        question(&inside, ICON_CALENDAR, theme.info,
                 form("%s is under contract with %s and can come only when that has ended. Sign %s as your next driver?", name,
                      driver_team_text(driver), name));
    } else if (page_subject == FREE_AGENT) {
        question(&inside, ICON_ZAP, theme.warn, form("%s wants to start at once or not at all. Agreed?", name));
    } else if (now >= 0 && drivers[now].contract_races_left > 0) {
        question(&inside, ICON_CLOCK, theme.info,
                 form("%s can join in %d race%s, when the contract of %s ends, but would like to start at once. Agreed?", name,
                      drivers[now].contract_races_left, drivers[now].contract_races_left == 1 ? "" : "s", driver_text(now)));
    } else {
        question(&inside, ICON_CLOCK, theme.info, form("Should %s start at once?", name));
    }
    cut_top(&inside, 16);
    costs = cut_top(&inside, 60);
    if (!is_waiting && asking_price != 0 && now >= 0) {
        ui_pair(cut_top(&costs, 26), form("To end the contract of %s", driver_text(now)), money(asking_price));
    }
    if (!is_waiting && broken != 0) {
        ui_pair(cut_top(&costs, 26), form("To break the one with %s", driver_text(next)), money(broken));
    }
    if (is_waiting) {
        answers(foot, "Sign", "No", NULL);
    } else {
        answers(foot, "Start at once", page_subject == FREE_AGENT ? "No" : "Join later", has_cancel ? "Cancel" : NULL);
    }
}

static void join_now(struct area area)
{
    struct area inside = ui_modal(560, 230, "Start at once?"), foot = dialog_buttons(&inside);

    (void)area;
    question(&inside, ICON_ZAP, theme.warn, plain(txt(0x267a)));
    answers(foot, "Agreed", "No", NULL);
}

static void termination(struct area area)
{
    struct area inside = ui_modal(560, 260, "End the contract"), foot = dialog_buttons(&inside);
    const char *name = page_choice_1 >= 0 && page_choice_1 < 78 ? driver_text(page_choice_1) : "";

    (void)area;
    question(&inside, ICON_USER_MINUS, theme.bad, form("%s leaves the team today, and you pay %s for the rest of the contract.",
                                                       name, money(asking_price)));
    if (ui_button(cut_right(&foot, 190), BUTTON_DANGER, ICON_NONE, "End the contract")) {
        stage_press(0);
    }
    cut_right(&foot, 10);
    if (ui_button(cut_right(&foot, 130), BUTTON_PLAIN, ICON_NONE, "Cancel") || ui_key(KEY_ESCAPE)) {
        stage_press(1);
    }
}

static const char *vacant_post(void)
{
    int kind = events[event_index].kind, seat = events[event_index].values[1];

    if (kind == 0x11) {
        return seat == 0 ? "first driver" : seat == 1 ? "second driver" : "test driver";
    }
    return kind == 0xd ? "chief designer" : kind == 0xe ? "chief engineer" : kind == 0xf ? "chief mechanic" : "commercial manager";
}

static void contract_expired(struct area area)
{
    struct area inside = ui_modal(580, 250, "A contract has ended"), foot = dialog_buttons(&inside);

    (void)area;
    question(&inside, ICON_FILE_TEXT, theme.warn,
             form("The contract of your %s has just ended. Agree on a new one, or hire somebody else.", vacant_post()));
    if (ui_button(cut_right(&foot, 190), BUTTON_MAIN, ICON_NONE, "Continue") || ui_key(KEY_RETURN)) {
        stage_press(0);
    }
}

static void vacancy(struct area area)
{
    struct area inside = ui_modal(600, 270, form("No %s", vacant_post())), foot = dialog_buttons(&inside);
    int is_driver = events[event_index].kind == 0x11;

    (void)area;
    question(&inside, ICON_USER_PLUS, theme.warn,
             is_driver ? "The seat is empty. Shall a rookie drive for the team?"
                       : "No work can go on without one. You can promote your best assistant, or hire somebody from outside.");
    answers(foot, is_driver ? "Take a rookie" : "Promote assistant", is_driver ? "Choose a driver" : "Look outside", NULL);
}

/* Letters ------------------------------------------------------------------------------------------------------------- */

static struct area letter_sheet(struct area *area)
{
    struct area sheet = centred(*area, area->w > 720 ? 720 : area->w, area->h > 470 ? 470 : area->h);

    shadow(sheet, 6, 30, 0.4f);
    fill_round(sheet, 6, 0xFFF4F1EA);
    fill(area_of(sheet.x, sheet.y + 28, 4, 50), theme.accent);
    return inset(sheet, 56, 40);
}

static void paragraph(struct area *sheet, const char *text)
{
    cut_top(sheet, text_wrapped(*sheet, FONT_BODY, 17, 26, 0xFF25262B, text) + 14);
}

static void sign_letter(struct area *sheet, const char *name, const char *role)
{
    struct area foot = cut_bottom(sheet, 86);

    text_in(cut_top(&foot, 24), FONT_BODY, 16, 0xFF5B5D66, ALIGN_LEFT, "Yours sincerely,");
    text_in(cut_top(&foot, 36), FONT_DISPLAY, 28, 0xFF25262B, ALIGN_LEFT, name);
    text_in(foot, FONT_BODY, 14, 0xFF5B5D66, ALIGN_LEFT, role);
}

/* Several texts of the game that were the lines of one. */
static const char *joined(int first, int count)
{
    const char *text = "";
    int i;

    for (i = 0; i < count; i++) {
        const char *line = plain(txt(first + i));

        text = line[0] == 0 ? text : form("%s%s%s", text, text[0] != 0 ? " " : "", line);
    }
    return text;
}

static void acceptance(struct area area)
{
    static const struct { int first, count; } texts[] = {{0x36f, 5}, {0x368, 4}, {0x360, 2}, {0x35a, 3}, {0x353, 4}};
    int job = job_now();
    const struct contract *contract = &teams[player_team].contracts[job];
    int kind = contract->ability > 9 ? 0 : contract->ability / 2;
    struct area sheet;

    event_continue(&area, "Continue", 1);
    sheet = letter_sheet(&area);
    paragraph(&sheet, form("Dear %s,", manager_text(player_team)));
    paragraph(&sheet, form(joined(texts[kind].first, texts[kind].count), team_text(player_team)));
    sign_letter(&sheet, trimmed(contract->name), form("%s from %d", job_name(job), page_context == 10 ? current_year : current_year + 1));
}

static const char *subject_name(void)
{
    if (staff_kind == 8) {
        return letter_subject >= 0 && letter_subject < 78 ? driver_text(letter_subject) : "";
    }
    return staff_person(job_now(), letter_subject).name;
}

static void illegal_car(struct area *area)
{
    int parts = events[event_index].values[2], driver = season_driver(player_team, events[event_index].values[1]), i, count = 0,
        mechanic = chief_of(2, player_team);
    struct area sheet, foot = cut_bottom(area, 44);

    cut_bottom(area, 18);
    if (ui_button(cut_right(&foot, 230), BUTTON_MAIN, ICON_WRENCH, "Remove illegal parts")) {
        stage_press(2);
    }
    cut_right(&foot, 10);
    if (ui_button(cut_right(&foot, 190), BUTTON_PLAIN, ICON_NONE, "Leave as it is")) {
        stage_press(1);
    }
    sheet = letter_sheet(area);
    paragraph(&sheet, form("Dear %s,", manager_text(player_team)));
    paragraph(&sheet, form("The car of %s does not comply with the rules:", driver >= 0 ? driver_text(driver) : "the test driver"));
    for (i = 0; i < 28 && count < 6; i++) {
        if ((parts & 1 << i) != 0) {
            struct area line = cut_top(&sheet, 25);

            draw_icon_in(ICON_CIRCLE_X, cut_left(&line, 30), 16, 0xFFB3261E);
            text_in(line, FONT_BODY_BOLD, 16, 0xFF25262B, ALIGN_LEFT,
                    trimmed((const char *)(i < 9 ? research_line_names[i] : component_names[i - 9])));
            count++;
        }
    }
    if ((parts & 1 << 28) != 0) {
        cut_top(&sheet, count > 0 ? 8 : 0);
        paragraph(&sheet, "It is too light. We would have to add ballast.");
    }
    cut_top(&sheet, 12);
    paragraph(&sheet, "Shall we remove what is illegal?");
    sign_letter(&sheet, mechanic >= 0 ? staff_person(2, mechanic).name : "", job_name(2));
}

static void letter(struct area area)
{
    struct area sheet;
    int number = (int)illegal_letter_number, driver = offered_driver >= 0 && offered_driver < 78 ? offered_driver : 0, team;

    if (number == 10) {
        illegal_car(&area);
        return;
    }
    event_continue(&area, "Continue", 1);
    sheet = letter_sheet(&area);
    paragraph(&sheet, form("Dear %s,", manager_text(player_team)));
    if (number == 0x49 || number == 0x4a) {
        int races = drivers[driver].contract_races_left;

        if (number == 0x4a) {
            paragraph(&sheet, form(plain(txt(0x2437)), races));
            sign_letter(&sheet, driver_text(driver), "Driver");
            return;
        }
        team = drivers[driver].team;
        paragraph(&sheet, form(plain(txt(0x2436)), races, driver_text(driver)));
        sign_letter(&sheet, team < PLAYED_TEAMS ? manager_text(team) : "", team < PLAYED_TEAMS ? form("Manager of %s", team_text(team)) : "");
    } else if (number == 0x47) {
        int job = job_now(), head = chief_of(job, player_team), morale = 2;
        const char *name = "", *role = "Driver";

        if (staff_kind == 8) {
            int leaver = page_choice_1 >= 0 && page_choice_1 < 78 ? page_choice_1 : 0;

            name = driver_text(leaver);
            morale = drivers[leaver].morale;
        } else if (head >= 0) {
            struct person person = staff_person(job, head);

            name = person.name;
            role = job_name(job);
            morale = person.morale;
        }
        morale = morale < 0 ? 0 : morale > 4 ? 4 : morale;
        paragraph(&sheet, plain(txt(0x19a3)));
        paragraph(&sheet, joined(morale * 2 + 0x226, 2));
        sign_letter(&sheet, name, form("%s until now", role));
    } else {
        team = staff_kind == 8 ? drivers[letter_subject >= 0 && letter_subject < 78 ? letter_subject : 0].team : letter_subject;
        team = team >= 0 && team < PLAYED_TEAMS ? team : 0;
        paragraph(&sheet, form("I manage %s, and I will not let %s out of the contract. Our valued employee will not be joining your team.",
                               team_text(team), subject_name()));
        sign_letter(&sheet, manager_text(team), form("Manager of %s", team_text(team)));
    }
}

const struct screen talk_screens[] = {
    {draw_recruitment_panel, SCREEN_PANEL, agency, NULL, 0},
    {draw_staff_offer_page, SCREEN_PAGE, staff_offer, "Contract talks", 8},
    {draw_driver_offer_page, SCREEN_PAGE, driver_offer, "Contract talks", 12},
    {draw_signing_panel, SCREEN_PANEL, signing, NULL, 0},
    {draw_join_now_panel, SCREEN_PANEL, join_now, NULL, 0},
    {draw_termination_panel, SCREEN_PANEL, termination, NULL, 0},
    {draw_contract_expired_panel, SCREEN_PANEL, contract_expired, NULL, 0},
    {draw_vacancy_panel, SCREEN_PANEL, vacancy, NULL, 0},
    {draw_letter_page, SCREEN_EVENT, acceptance, "A letter for you", 0},
    {draw_illegal_car_letter_page, SCREEN_EVENT, letter, "A letter for you", 0},
    {0}};
