/* Accounts, bank loans, insurance, and the advice of the staff that many pages open. */
#include <string.h>

#include "../art.h"
#include "../desk.h"
#include "../game.h"
#include "../stage.h"

extern char advice_number;
extern char text_file_buffer[];

int largest_loan(void);
void draw_finance_page(), draw_bank_loans_page(), draw_loan_amount_panel(), draw_insurance_page(), draw_advice_panel();

/* Accounts ---------------------------------------------------------------------------------------------------------- */

struct entry {
    int category;
    const char *name;
};

struct group {
    const char *name;
    int count;
    struct entry entries[10];
};

static const struct group income[] = {
    {"Commercial", 4, {{3, "Sponsors"}, {4, "One-off deals"}, {30, "Drivers' sponsors"}, {5, "Merchandise"}}},
    {"Racing", 2, {{8, "Prize money"}, {9, "FIA grants"}}},
    {"Financial", 3, {{6, "Loans taken"}, {7, "Insurance paid out"}, {28, "Facilities sold"}}},
};
static const struct group cars_group = {
    "Cars", 10, {{15, "Construction"}, {16, "Engines"}, {17, "Fuel"}, {18, "Tyres"}, {19, "Spare parts"}, {20, "Transport"},
                 {21, "Testing"}, {22, "Research"}, {23, "Security"}, {24, "Fines"}}};
static const struct group staff_group = {
    "Staff", 5, {{14, "Drivers"}, {11, "Design"}, {12, "Engineering"}, {13, "Mechanics"}, {10, "Commercial"}}};
static const struct group other_group = {
    "Other", 4, {{27, "Overheads"}, {26, "Insurance"}, {25, "Loan repayments"}, {29, "Promotional goods"}}};

static int group_total(const struct group *group, const int *ledger)
{
    int i, total = 0;

    for (i = 0; i < group->count; i++) {
        total += ledger[group->entries[i].category];
    }
    return total;
}

/* Bars of one card share their scale, so that the long ones are where the money goes. */
static void draw_group(struct area *area, const struct group *group, const int *ledger, int most, float line, colour of)
{
    struct area head = cut_top(area, line);
    int i;

    text_in(head, FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, group->name);
    number_in(head, FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_RIGHT, money(group_total(group, ledger)));
    fill(area_of(head.x, head.y + head.h - 1, head.w, 1), theme.line);
    cut_top(area, 3);
    for (i = 0; i < group->count; i++) {
        struct area row = cut_top(area, line), value = cut_right(&row, 92);
        int amount = ledger[group->entries[i].category];

        text_in(cut_left(&row, 126), FONT_BODY, 14, amount ? theme.text : theme.soft, ALIGN_LEFT, group->entries[i].name);
        number_in(value, FONT_BODY_MEDIUM, 14, amount ? theme.text : theme.faint, ALIGN_RIGHT, amount ? grouped(amount) : "\x97");
        if (amount > 0 && most > 0) {
            ui_bar(centred(row, row.w, 5), (float)amount / most, of);
        }
    }
    cut_top(area, 10);
}

static int largest_entry(const struct group *group, const int *ledger, int most)
{
    int i;

    for (i = 0; i < group->count; i++) {
        most = ledger[group->entries[i].category] > most ? ledger[group->entries[i].category] : most;
    }
    return most;
}

static void finance(struct area area)
{
    const float wide = area.w < 1000 ? 156 : 226;
    const char *const periods[] = {wide > 200 ? "Last race" : "Race", wide > 200 ? "This season" : "Season"};
    const struct team *team = &teams[player_team];
    int is_race = page_choice_1 == 1, earned = 0, spent, most = 0, i;
    const int *ledger = is_race ? team->race_ledger : team->year_ledger;
    const char *period = !is_race ? "This season" : race_index == 0 ? "Before the first race" : "Last race";
    struct area top, corner, inside, left, tile;
    float line;

    if (!page_has_icon_bar) {
        shell_continue(&area, 1);
    }
    for (i = 0; i < 3; i++) {
        earned += group_total(&income[i], ledger);
        most = largest_entry(&income[i], ledger, most);
    }
    spent = group_total(&cars_group, ledger) + group_total(&staff_group, ledger) + group_total(&other_group, ledger);
    most = largest_entry(&cars_group, ledger, most);
    most = largest_entry(&staff_group, ledger, most);
    most = largest_entry(&other_group, ledger, most);

    top = cut_top(&area, 104);
    fill_round(top, 10, theme.panel);
    top = inset(top, 22, 18);
    if (desk_page_can(2)) {
        struct area choice = cut_right(&top, wide);

        i = ui_segments(centred(choice, wide, 34), periods, 2, is_race ? 0 : 1);
        if (i >= 0 && i != (is_race ? 0 : 1)) {
            stage_press(2);
        }
        cut_right(&top, 16);
    }
    tile = column(top, 0, 4, 12);
    ui_stat(tile, "Balance", money((int)team->cash),
            is_race ? form(race_index == 0 ? "%s at the start" : "%s after the race", money(team->cash_last_race)) : form("%s last year", money(team->cash_last_season)),
            (int)team->cash < 0 ? theme.bad : 0);
    ui_stat(column(top, 1, 4, 12), "Income", money(earned), period, 0);
    ui_stat(column(top, 2, 4, 12), "Spending", money(spent), period, 0);
    ui_stat(column(top, 3, 4, 12), "Result", money(earned - spent), earned == spent ? NULL : earned > spent ? "Profit" : "Loss",
            earned > spent ? theme.good : earned < spent ? theme.bad : 0);

    cut_top(&area, 18);
    left = cut_left(&area, area.w * 0.36f);
    cut_left(&area, 18);
    /* Income has 12 lines and two gaps, spending 11 in its longer column. */
    line = (left.h - 34 - 32 - 40) / 12;
    line = line > 36 ? 36 : line < 24 ? 24 : line;
    left.h = left.h > 12 * line + 116 ? 12 * line + 116 : left.h;
    area.h = left.h;
    inside = ui_card(left, "Income");
    inside = ui_scroll(inside, 12 * line + 39);
    for (i = 0; i < 3; i++) {
        draw_group(&inside, &income[i], ledger, most, line, theme.good);
    }
    ui_scroll_end();
    inside = ui_card_with(area, "Spending", &corner);
    inside = ui_scroll(inside, 12 * line + 39);
    left = column(inside, 0, 2, 32);
    draw_group(&left, &cars_group, ledger, most, line, theme.warn);
    left = column(inside, 1, 2, 32);
    draw_group(&left, &staff_group, ledger, most, line, theme.warn);
    draw_group(&left, &other_group, ledger, most, line, theme.warn);
    ui_scroll_end();
}

/* Bank loans -------------------------------------------------------------------------------------------------------- */

#define LOAN_RACES 32

static int interest_of(int loan, int rate) /* over all races, as change_loan adds it up */
{
    int i, total = 0;

    for (i = 0; i < LOAN_RACES; i++) {
        total += (int)((float)loan * rate / 1600);
        loan -= loan / LOAN_RACES;
    }
    return total;
}

/* What another loan would cost, for a few amounts. */
static void examples(struct area area, int most)
{
    static const float widths[] = {0, 170, 170, 170};
    static const char *const heads[] = {"If you borrow", "You owe", "After the next race", "Interest in total"};
    static const int parts[] = {10, 25, 50, 100};
    const struct team *team = &teams[player_team];
    struct area inside = ui_card(area, "What it would cost"), cell[4];
    int i, k;

    ui_columns(inset(cut_top(&inside, 22), 12, 0), widths, 4, 16, cell);
    desk_head(cell, heads, 4, "lrrr");
    for (i = 0; i < 4; i++) {
        int amount = most / 100 * parts[i] / 1000 * 1000, owed = team->loan_remaining + amount;
        struct area line = row_of(inside, i, 34, 0);

        ui_row(line, i, 0, 0);
        ui_columns(inset(line, 12, 0), widths, 4, 16, cell);
        number_in(cell[0], FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, money(amount));
        number_in(cell[1], FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_RIGHT, money(owed));
        number_in(cell[2], FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_RIGHT,
                  money((int)((float)owed * team->loan_rate / 1600) + ((int)team->loan + amount) / LOAN_RACES));
        k = interest_of(owed, team->loan_rate);
        number_in(cell[3], FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_RIGHT, money(k));
    }
}

static void loans(struct area area)
{
    const struct team *team = &teams[player_team];
    struct area card, inside, bar, tile, below;
    int has_loan = team->loan != 0, most = largest_loan();
    float width = area.w > 1200 ? 1200 : area.w;

    area.w = width;
    below = area;
    area = cut_top(&below, below.h > 630 ? 380 : below.h > 580 ? below.h - 250 : below.h > 380 ? 380 : below.h);
    cut_top(&below, 18);
    if (most > 0 && below.h >= 228) {
        below.h = 228;
        examples(below, most);
    }
    card = cut_left(&area, area.w * 0.6f);
    cut_left(&area, 18);
    card.h = card.h > 380 ? 380 : card.h;
    area.h = card.h;

    inside = ui_card(card, "Your loan");
    if (!has_loan) {
        ui_empty(inside, ICON_CIRCLE_CHECK, "You owe the bank nothing", "New loans start at 10% a year.");
    } else {
        int paid = (int)team->loan - team->loan_remaining;

        cut_top(&inside, 4);
        ui_label(cut_top(&inside, 18), "Still to repay");
        text_in(cut_top(&inside, 48), FONT_NARROW_BOLD, 42, theme.text, ALIGN_LEFT, money(team->loan_remaining));
        cut_top(&inside, 10);
        bar = cut_top(&inside, 8);
        ui_bar(bar, (float)paid / team->loan, theme.accent);
        cut_top(&inside, 8);
        bar = cut_top(&inside, 18);
        text_in(bar, FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, form("%s repaid", money(paid)));
        text_in(bar, FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, form("of %s borrowed", money((int)team->loan)));
        cut_top(&inside, 22);
        bar = cut_top(&inside, 72);
        tile = column(bar, 0, 3, 14);
        ui_stat(tile, "After the next race", money(team->loan_instalment), "Including interest", 0);
        ui_stat(column(bar, 1, 3, 14), "Races left", grouped((int)team->loan_races_left), "One payment each", 0);
        ui_stat(column(bar, 2, 3, 14), "Interest rate", form("%d%%", team->loan_rate), "A year", team->loan_rate > 10 ? theme.warn : 0);
        cut_top(&inside, 6);
        ui_pair(cut_top(&inside, 26), "Interest over the whole loan", money(team->loan_interest));
        ui_pair(cut_top(&inside, 26), "Loan and interest together", money(team->total_debt));
    }

    inside = ui_card(area, "The bank offers");
    cut_top(&inside, 4);
    ui_label(cut_top(&inside, 18), has_loan ? "You can borrow another" : "You can borrow up to");
    text_in(cut_top(&inside, 48), FONT_NARROW_BOLD, 42, most > 0 ? theme.text : theme.faint, ALIGN_LEFT, most > 0 ? money(most) : "Nothing");
    cut_top(&inside, 8);
    text_wrapped(cut_top(&inside, 80), FONT_BODY, 14, 20, theme.soft,
                 most <= 0 ? "The bank lends no more while the debt is this high beside your balance."
                 : has_loan ? "Borrowing more on top of a loan raises the interest on everything you owe by 5 points."
                            : form("Repaid over %d races, with interest. The limit follows your balance.", LOAN_RACES));
    if (ui_button_if(has_loan && desk_page_can(2), cut_bottom(&inside, 44), most > 0 ? BUTTON_PLAIN : BUTTON_MAIN, ICON_BANKNOTE, "Repay early")) {
        stage_press(2);
    }
    if (!has_loan) {
        ui_tip("There is no loan to repay");
    }
    cut_bottom(&inside, 10);
    if (ui_button_if(most > 0, cut_bottom(&inside, 44), BUTTON_MAIN, ICON_LANDMARK, "Borrow money")) {
        stage_press(3);
    }
    if (most <= 0) {
        ui_tip("The bank lends you nothing at the moment");
    }
}

static void loan_amount(struct area area)
{
    const struct team *team = &teams[player_team];
    int borrows = page_choice_1 == 1, owed = team->loan_remaining;
    int most = borrows ? largest_loan() : owed < (int)team->cash ? owed : (int)team->cash, amount = desk_number(2), is_good;
    struct area inside = ui_modal(520, 372, borrows ? "Borrow money" : "Repay the loan"), line;
    float place = most > 0 ? (float)amount / most : 0;

    (void)area;
    is_good = amount > 0 && amount <= most && (borrows ? amount % 1000 == 0 : owed == amount || owed - amount >= 1000);
    desk_foot(&inside, 0, "Cancel", is_good ? 1 : -1, borrows ? ICON_LANDMARK : ICON_BANKNOTE, borrows ? "Borrow" : "Repay");
    line = cut_top(&inside, 42);
    desk_number_field(cut_left(&line, 190), 2, 9);
    cut_left(&line, 16);
    text_in(line, FONT_BODY, 14, theme.soft, ALIGN_LEFT, form("of %s at most", money(most)));
    cut_top(&inside, 12);
    place = place > 1 ? 1 : place;
    if (ui_slider(cut_top(&inside, 28), &place)) {
        amount = place > 0.995f ? most : (int)(place * most / 1000 + 0.5f) * 1000;
        if (!borrows && owed - amount > 0 && owed - amount < 1000) {
            amount = most < owed ? most - 1000 : most;
        }
        desk_set_number(2, amount > 0 ? amount : 1000 < most ? 1000 : most);
    }
    cut_top(&inside, 10);
    if (!is_good && most > 0) {
        text_in(cut_top(&inside, 26), FONT_BODY_MEDIUM, 14, theme.warn, ALIGN_LEFT,
                amount > most ? "That is too much." : borrows ? "The bank lends whole thousands." : "Repay all of it, or leave 1,000 or more.");
    } else if (is_good && borrows) {
        ui_pair(cut_top(&inside, 26), "You will owe", money(owed + amount));
        ui_pair(cut_top(&inside, 26), "Interest rate afterwards", form("%d%% a year", team->loan_rate + (team->loan_races_left > 0 ? 5 : 0)));
        ui_pair(cut_top(&inside, 26), "After the next race", /* as change_loan works it out */
                money((int)((float)(owed + amount) * team->loan_rate / 1600) + ((int)team->loan + amount) / LOAN_RACES));
    } else if (is_good) {
        ui_pair(cut_top(&inside, 26), "You will still owe", money(owed - amount));
        ui_pair(cut_top(&inside, 26), "Balance afterwards", money((int)team->cash - amount));
    }
}

/* Insurance --------------------------------------------------------------------------------------------------------- */

#define COVER_INJURY 2
#define COVER_LOSS 4

static int cover(struct area area, int control, enum ui_icon icon, const char *name, const char *text, int is_on, const char *locked)
{
    struct area rest = area;
    int is_used = locked == NULL && ui_press(area);

    fill_round(area, 8, locked == NULL && ui_is_hot() ? theme.hover : theme.raised);
    if (locked != NULL) {
        ui_press(area);
        ui_tip(locked);
    }
    draw_icon_in(icon, cut_left(&rest, 50), 20, is_on ? theme.accent : theme.soft);
    {
        struct area mark = centred(cut_right(&rest, 66), 38, 22);

        fill_round(mark, 11, fade(is_on ? theme.accent : theme.line, locked ? 0.45f : 1));
        fill_circle(mark.x + (is_on ? 27 : 11), mark.y + 11, 8, is_on ? theme.on_accent : theme.soft);
    }
    rest = inset(rest, 0, 10);
    text_in(cut_top(&rest, 20), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, name);
    text_wrapped(rest, FONT_BODY, 13, 17, theme.soft, text);
    if (is_used) {
        stage_press(control);
    }
    return is_used;
}

static void insurance(struct area area)
{
    static const char *const seats[] = {"Driver 1", "Driver 2", "Test driver"};
    const struct team *team = &teams[player_team];
    struct area strip, inside, part;
    int seat, base = team->insurance_cost;
    float height;

    for (seat = 0; seat < 3; seat++) {
        base -= (int)team->insurance_premium[seat];
    }
    strip = cut_top(&area, 104);
    fill_round(strip, 10, theme.panel);
    strip = inset(strip, 22, 18);
    ui_stat(cut_left(&strip, 220), "You pay for each race", money(team->insurance_cost), "All cover together", 0);
    part = cut_left(&strip, 220);
    ui_stat(part, "Third party", money(base), "The FIA demands it", 0);
    text_wrapped(area_of(strip.x, strip.y + 5, strip.w, strip.h), FONT_BODY, 13.5f, 19, theme.soft,
                 "Injury cover pays the bills and the wages while a driver recovers. Loss cover pays a large sum if he never drives for you again.");
    cut_top(&area, 18);
    height = area.h > 348 ? 348 : area.h;
    for (seat = 0; seat < 3; seat++) {
        int driver = season_driver(player_team, seat), policy = team->insurance_policy[seat];
        const char *locked = NULL;

        inside = column(area_of(area.x, area.y, area.w, height), seat, 3, 18);
        fill_round(inside, 10, theme.panel);
        inside = inset(inside, 18, 18);
        if (driver < 0) {
            ui_empty(inside, ICON_USER_ROUND, form("%s: nobody", seats[seat]), "Sign somebody first.");
            continue;
        }
        if (drivers[driver].absence_races != 0) {
            locked = "The policy cannot change while he is away";
        }
        part = cut_top(&inside, 76);
        draw_portrait(driver, cut_left(&part, 76), 8);
        cut_left(&part, 14);
        cut_top(&part, 8);
        ui_label(cut_top(&part, 18), seats[seat]);
        text_in(cut_top(&part, 28), FONT_NARROW_BOLD, 21, theme.text, ALIGN_LEFT, driver_text(driver));
        if (locked != NULL) {
            text_in(part, FONT_BODY_MEDIUM, 13, theme.warn, ALIGN_LEFT, "Away from racing");
        }
        cut_top(&inside, 16);
        part = cut_bottom(&inside, 30);
        ui_pair(part, "Premium for each race", team->insurance_premium[seat] ? money((int)team->insurance_premium[seat]) : "None");
        cut_bottom(&inside, 8);
        part = area_of(inside.x, inside.y, inside.w, (inside.h - 10) / 2);
        cover(part, 3 + 3 * seat, ICON_HEART_PULSE, "Injury", "Hospital and wages", (policy & COVER_INJURY) != 0, locked);
        part.y += part.h + 10;
        cover(part, 4 + 3 * seat, ICON_SHIELD_CHECK, "Loss", "A sum for the contract", (policy & COVER_LOSS) != 0, locked);
    }
}

/* Advice ------------------------------------------------------------------------------------------------------------ */

static const char *adviser(int *job)
{
    *job = -1;
    switch (advice_number) {
    case 0x24:
        return "Insurance broker";
    case 0x1b:
        return "Security consultant";
    case 0x14:
        return "Your best driver";
    case 0x1a:
    case 0x23:
        *job = 2;
        return "Chief mechanic";
    case 0x15:
    case 0x1c:
    case 0x20:
    case 0x22:
    case 0x25:
        *job = 3;
        return "Commercial manager";
    case 0x17:
    case 0x18:
    case 0x1d:
    case 0x21:
    case 0x27:
    case 0x28:
    case 0x29:
        *job = 0;
        return "Chief designer";
    }
    *job = 1;
    return "Chief engineer";
}

/* The files break their lines for the panel of 1996; an empty line starts a paragraph. */
static void flow(char *out, int size)
{
    const char *from = text_file_buffer;
    int count = 0, breaks = 0;

    for (; *from != 0 && count + 3 < size; from++) {
        if (*from == '~' || *from == '\n' || *from == '\r' || *from == ' ') {
            breaks += *from == '~' || *from == '\n';
            continue;
        }
        if (count > 0 && (from[-1] == '~' || from[-1] == '\n' || from[-1] == '\r' || from[-1] == ' ')) {
            out[count++] = breaks > 1 ? '\n' : ' ';
            if (breaks > 1) {
                out[count++] = '\n';
            }
        }
        breaks = 0;
        out[count++] = *from;
    }
    out[count] = 0;
}

static void advice(struct area area)
{
    char text[4000];
    int job;
    const char *who = adviser(&job);
    float height;
    struct area inside, head;

    (void)area;
    flow(text, sizeof(text));
    height = text_wrapped(area_of(0, 0, 556, 0), FONT_BODY, 15.5f, 24, 0, text);
    height = height > ui.height - 300 ? ui.height - 300 : height;
    inside = ui_modal(620, height + 206, NULL);
    head = cut_top(&inside, 52);
    fill_round(cut_left(&head, 52), 26, blend(theme.panel, theme.accent, 0.22f));
    draw_icon_in(ICON_MEGAPHONE, area_of(inside.x, head.y, 52, 52), 24, theme.accent);
    cut_left(&head, 16);
    cut_top(&head, 3);
    text_in(cut_top(&head, 26), FONT_NARROW_BOLD, 21, theme.text, ALIGN_LEFT, job >= 0 && chief_of(job, player_team) >= 0 ? chief_text(job, player_team) : who);
    text_in(cut_top(&head, 19), FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, job >= 0 && chief_of(job, player_team) >= 0 ? who : "Has some advice for you");
    cut_top(&inside, 20);
    desk_foot(&inside, 0, "Got it", -1, ICON_NONE, NULL);
    text_wrapped(inside, FONT_BODY, 15.5f, 24, theme.text, text);
}

const struct screen money_screens[] = {
    {draw_finance_page, SCREEN_EITHER, finance, "Accounts", 30},
    {draw_bank_loans_page, SCREEN_EITHER, loans, "Bank loans", 29},
    {draw_loan_amount_panel, SCREEN_PANEL, loan_amount},
    {draw_insurance_page, SCREEN_EITHER, insurance, "Insurance", 31},
    {draw_advice_panel, SCREEN_PANEL, advice},
    {0},
};
