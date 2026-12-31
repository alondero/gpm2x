/* Sponsors: whom the commercial department works on, what has been sold, the space on the car, and merchandise. */
#include "../art.h"
#include "../desk.h"
#include "../game.h"
#include "../stage.h"

#define SPONSORS 26
#define ZONES 22
#define GOODS 20
#define AHEAD 16 /* races that the forecast looks ahead */

extern unsigned char *sponsor_names[];
extern int sponsor_order[], interest_wanted[], zone_class[];
extern unsigned char zone_class_is_open[], offer_sponsors[], offer_races[], chosen_offer, offered_sponsor, offered_zone, deal_races;
extern int offer_amounts[], deal_amount;
extern int page_choice_3;
extern unsigned char goods_wanted[], goods_flags[], goods_licence_races[];

int sponsor_is_available(int team, int sponsor);
unsigned int licence_value(int team, int goods, int races);
void draw_sponsors_time_page(), draw_sponsor_contracts_page(), draw_sponsor_zones_page(), draw_merchandise_page(),
    draw_sponsor_offers_panel(), draw_sponsor_deal_page(), draw_sponsorship_revenue_panel(), draw_race_income_panel();

static const char *sponsor_text(int sponsor)
{
    return sponsor >= 0 && sponsor < SPONSORS ? trimmed((const char *)sponsor_names[sponsor]) : "";
}

static int for_each_race(int value, int races)
{
    return races > 0 ? value / races : 0;
}

static const char *const zone_names[ZONES] = {
    "Visor", "Helmet, chin", "Helmet, top", "Rear wing", "Engine cover", "Side pods", "Helmet, side",
    "Right leg, top", "Right leg, middle", "Right leg, bottom", "Left leg, top", "Left leg, middle", "Left leg, bottom",
    "Right arm", "Right cuff", "Chest, right", "Chest, left", "Left arm", "Left cuff", "Helmet, back",
    "Front wing, left", "Front wing, right"};
static const char *const class_names[] = {"Most costly", "Expensive", "Average", "Cheap", "Cheapest"};

/* The hunt for sponsors --------------------------------------------------------------------------------------------- */

#define PAGE_ROWS 10 /* the page of 1996 shows ten companies at a time */

/* The page's own row of a company, after the presses that bring it into view. */
static int show_row(int place)
{
    int first = place / PAGE_ROWS * PAGE_ROWS, now = page_choice_1;

    while (now != first && now >= 0 && now < SPONSORS) {
        stage_press(now < first ? 6 : 7);
        stage_then();
        now += now < first ? PAGE_ROWS : -PAGE_ROWS;
    }
    return place - first;
}

static void set_time(int place, int part)
{
    int row = show_row(place);

    stage_press_point(part + 3 * row, 0xd2 + 0x46 + 8, row * 0x14 + 0x9b + 8);
}

static int interest_of(int sponsor)
{
    int wanted = interest_wanted[sponsors[sponsor].wealth], interest;

    if (!sponsor_is_available(player_team, sponsor)) {
        return 0;
    }
    interest = wanted != 0 ? teams[player_team].sponsor_interest[sponsor] * 10 / wanted : 9;
    return interest > 9 ? 9 : interest;
}

static int zones_of(int sponsor)
{
    int i, count = 0;

    for (i = 0; i < ZONES; i++) {
        count += teams[player_team].sponsor[i] == sponsor;
    }
    return count;
}

static void hunt(struct area area)
{
    static const float widths[] = {0, 92, 92, 128, 210, 116};
    static const char *const heads[] = {"Company", "Budget", "Interest", "", "Time spent on them", ""};
    const struct team *team = &teams[player_team];
    struct area top = cut_top(&area, 112), inside, part, cell[6];
    int i, used = 0, change;
    float bar;

    for (i = 0; i < SPONSORS; i++) {
        used += team->sponsor_time[i][0];
    }
    fill_round(top, 10, theme.panel);
    inside = inset(top, 22, 18);
    part = cut_right(&inside, 130);
    if (ui_button(centred(part, 130, 40), BUTTON_PLAIN, ICON_MEGAPHONE, "Advice")) {
        stage_press(1);
    }
    cut_right(&inside, 28);
    part = cut_right(&inside, 250);
    ui_label(cut_top(&part, 18), "Share of the work for merchandise");
    cut_top(&part, 7);
    change = ui_stepper(area_of(part.x, part.y, 150, 34), form("%d%%", team->merchandising_time), team->merchandising_time > 0,
                        team->merchandising_time < 100);
    if (change != 0) {
        stage_press(change > 0 ? 8 : 9);
    }
    cut_right(&inside, 28);
    part = cut_top(&inside, 32);
    text_in(part, FONT_NARROW_BOLD, 26, used < 100 ? theme.text : theme.good, ALIGN_LEFT,
            used < 100 ? form("%d%% of the sponsor hunt is unplanned", 100 - used) : "The sponsor hunt is fully planned");
    cut_top(&inside, 6);
    part = cut_top(&inside, 10);
    fill_round(part, 5, theme.hover);
    bar = part.x;
    for (i = 0; i < SPONSORS; i++) {
        int time = team->sponsor_time[sponsor_order[i] >= 0 && sponsor_order[i] < SPONSORS ? sponsor_order[i] : 0][0];

        if (time > 0) {
            fill_round(area_of(bar, part.y, part.w * time / 100 - 2, part.h), 3, theme.accent);
            bar += part.w * time / 100;
        }
    }
    cut_top(&inside, 6);
    text_in(cut_top(&inside, 20), FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, "Time and good results make a company interested.");

    cut_top(&area, 18);
    inside = ui_card(area, NULL);
    part = cut_top(&inside, 22);
    part = inset(part, 12, 0);
    if (inside.h - 6 < SPONSORS * 46) {
        cut_right(&part, 18);
    }
    ui_columns(part, widths, 6, 16, cell);
    desk_head(cell, heads, 6, "llllll");
    cut_top(&inside, 6);
    inside = ui_scroll(inside, SPONSORS * 46);
    for (i = 0; i < SPONSORS; i++) {
        int sponsor = sponsor_order[i], time, interest, signed_zones;
        struct area line = row_of(inside, i, 46, 0);
        float value;

        if (sponsor < 0 || sponsor >= SPONSORS || !ui_in_sight(line)) {
            continue;
        }
        time = team->sponsor_time[sponsor][0];
        interest = interest_of(sponsor);
        signed_zones = zones_of(sponsor);
        ui_row(line, i, time > 0, 0);
        ui_columns(inset(line, 12, 0), widths, 6, 16, cell);
        draw_flag_of(sponsors[sponsor].country, cell[0].x, cell[0].y + 15, 16);
        cut_left(&cell[0], 36);
        text_in(cell[0], FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, sponsor_text(sponsor));
        ui_rating(centred(cell[1], cell[1].w, 8), 5 - sponsors[sponsor].wealth, 5);
        ui_rating(centred(cell[2], cell[2].w, 8), interest, 9);
        if (interest > 0) {
            ui_chip(cell[3].x, cell[3].y + 12, signed_zones ? "Wants more" : "Ready to sign", theme.good);
        } else if (signed_zones > 0) {
            ui_chip(cell[3].x, cell[3].y + 12, form("%d space%s", signed_zones, signed_zones == 1 ? "" : "s"), theme.info);
        } else if (sponsors[sponsor].team >= 0 && sponsors[sponsor].team < PLAYED_TEAMS && sponsors[sponsor].team != player_team) {
            text_in(cell[3], FONT_BODY, 13, theme.soft, ALIGN_LEFT, form("With %s", team_text(sponsors[sponsor].team)));
        }
        value = time / 100.0f;
        if (ui_slider(centred(cell[4], cell[4].w, 24), &value)) {
            int wanted = (int)(value * 100 + 0.5f), row;

            if (wanted > time + 100 - used) {
                wanted = time + 100 - used;
            }
            if (wanted != time) {
                row = show_row(i);
                stage_press_point(12 + 3 * row, 0xd2 + 0x46 + 0x19 + wanted, row * 0x14 + 0x9b + 8);
            }
        }
        change = ui_stepper(centred(cell[5], cell[5].w, 32), form("%d%%", time), time > 0, used < 100);
        if (change != 0) {
            set_time(i, change > 0 ? 10 : 11);
        }
    }
    ui_scroll_end();
}

/* What is still to come -------------------------------------------------------------------------------------------- */

static int race_income(int ahead, int *goods)
{
    const struct team *team = &teams[player_team];
    int i, total = 0;

    for (i = 0; i < ZONES; i++) {
        if (team->sponsor[i] != NOBODY && team->sponsor_races_left[i] > ahead) {
            total += for_each_race((int)team->sponsor_value[i], team->sponsor_races[i]);
        }
    }
    *goods = 0;
    for (i = 0; i < GOODS; i++) {
        if (team->goods_state[i] == 0 && team->goods_races_left[i] > ahead) {
            *goods += for_each_race((int)team->goods_value[i], team->goods_races[i]);
        }
    }
    return total;
}

static void key_of(struct area *line, colour of, const char *text)
{
    fill_round(area_of(line->x, line->y + line->h / 2 - 5, 10, 10), 3, of);
    cut_left(line, 16);
    cut_left(line, text_in(*line, FONT_BODY, 13, theme.soft, ALIGN_LEFT, text) + 20);
}

/* A column for each race: sponsors below, merchandise on top of them. */
static void forecast(struct area area)
{
    static const int steps[] = {250, 500, 1000, 2500, 5000, 10000, 25000, 50000, 100000, 250000, 500000, 1000000, 2500000, 10000000};
    colour deals = 0xFF3987E5, wares = 0xFFC98500; /* steps apart enough for the colour-blind */
    int sponsors_of[AHEAD], goods_of[AHEAD], i, most = 1, step;
    struct area legend = cut_top(&area, 20), names = cut_bottom(&area, 20), scale;

    for (i = 0; i < AHEAD; i++) {
        sponsors_of[i] = race_income(i, &goods_of[i]);
        most = sponsors_of[i] + goods_of[i] > most ? sponsors_of[i] + goods_of[i] : most;
    }
    key_of(&legend, deals, "Sponsors");
    key_of(&legend, wares, "Merchandise");
    cut_top(&area, 14);
    for (i = 0; i + 1 < (int)(sizeof(steps) / sizeof(steps[0])) && steps[i] * 4 < most; i++) {
    }
    step = steps[i];
    most = step * 4;
    scale = cut_left(&area, 52);
    cut_left(&names, 52);
    for (i = 0; i <= 4; i++) {
        float y = area.y + area.h * (4 - i) / 4;

        fill(area_of(area.x, y, area.w, 1), i == 0 ? theme.faint : theme.line);
        number_in(area_of(scale.x, y - 9, 44, 18), FONT_BODY, 12, theme.soft, ALIGN_RIGHT, short_money(step * i));
    }
    for (i = 0; i < AHEAD; i++) {
        struct area slot = column(area, i, AHEAD, 0);
        float wide = slot.w - 10 > 26 ? 26 : slot.w - 10, low = area.h * sponsors_of[i] / most, high = area.h * goods_of[i] / most;
        int number = race_index + i + 1;

        if (number > rules.races_in_season && rules.races_in_season > 0) {
            number = (number - 1) % rules.races_in_season + 1;
        }
        ui_press(slot);
        if (ui_is_hot()) {
            fill(slot, fade(theme.hover, 0.6f));
        }
        ui_tip(form("Race %d: %s from sponsors, %s from merchandise", number, money(sponsors_of[i]), money(goods_of[i])));
        if (low > 0) {
            fill_round(area_of(slot.x + (slot.w - wide) / 2, area.y + area.h - low, wide, low), low > 8 && high < 1 ? 4.0f : 0.0f, deals);
            fill(area_of(slot.x + (slot.w - wide) / 2, area.y + area.h - (low > 8 ? 5 : 0), wide, low > 8 ? 5.0f : 0), deals);
        }
        if (high > 0) {
            fill_round(area_of(slot.x + (slot.w - wide) / 2, area.y + area.h - low - high - (low > 0 ? 2 : 0), wide, high),
                       high > 8 ? 4.0f : 0.0f, wares);
        }
        number_in(column(names, i, AHEAD, 0), FONT_BODY, 12, theme.soft, ALIGN_CENTRE, grouped(number));
    }
}

static void contracts(struct area area)
{
    static const float widths[] = {0, 190, 110, 150, 110};
    static const char *const heads[] = {"Sponsor", "Space", "Per race", "Races left", "To come"};
    const struct team *team = &teams[player_team];
    struct area top = cut_top(&area, 98), inside, part, cell[5];
    int i, count = 0, to_come = 0, goods, now = race_income(0, &goods), row = 0;
    float rows;

    for (i = 0; i < ZONES; i++) {
        if (team->sponsor[i] != NOBODY) {
            count++;
            to_come += for_each_race((int)team->sponsor_value[i], team->sponsor_races[i]) * team->sponsor_races_left[i];
        }
    }
    fill_round(top, 10, theme.panel);
    inside = inset(top, 22, 18);
    part = cut_right(&inside, 330);
    if (ui_button(centred(cut_right(&part, 170), 170, 42), BUTTON_MAIN, ICON_HANDSHAKE, count == ZONES ? "View the car" : "Sell space")) {
        stage_call(desk_open, 25);
    }
    cut_right(&part, 12);
    if (ui_button_if(desk_page_can(4), centred(cut_right(&part, 140), 140, 42), BUTTON_PLAIN, ICON_CLIPBOARD_LIST, "Reports")) {
        stage_press(4);
    }
    if (!desk_page_can(4)) {
        ui_tip("There is no income to report yet");
    }
    ui_stat(column(inside, 0, 3, 14), "Next race", money(now), "From sponsors", 0);
    ui_stat(column(inside, 1, 3, 14), "Still to come", money(to_come), "All contracts", 0);
    ui_stat(column(inside, 2, 3, 14), "Spaces sold", form("%d of %d", count, ZONES), count == ZONES ? "The car is full" : "On car, helmet and suit", 0);
    cut_top(&area, 18);
    if (count == 0) {
        ui_empty(ui_card(area, "Contracts"), ICON_HANDSHAKE, "No sponsors yet", "Sell space on the car as soon as a company is interested.");
        return;
    }
    rows = area.h - 18 - 250;
    rows = rows > count * 40 + 96 ? count * 40 + 96 : rows;
    inside = ui_card(cut_top(&area, rows), "Contracts");
    part = inset(cut_top(&inside, 22), 12, 0);
    if (inside.h - 4 < count * 40) {
        cut_right(&part, 18);
    }
    ui_columns(part, widths, 5, 26, cell);
    desk_head(cell, heads, 5, "llrlr");
    cut_top(&inside, 4);
    inside = ui_scroll(inside, count * 40);
    for (i = 0; i < ZONES; i++) {
        struct area line;
        int each = for_each_race((int)team->sponsor_value[i], team->sponsor_races[i]), left = team->sponsor_races_left[i];

        if (team->sponsor[i] == NOBODY) {
            continue;
        }
        line = row_of(inside, row, 40, 0);
        ui_row(line, row++, 0, 0);
        line = inset(line, 12, 0);
        ui_columns(line, widths, 5, 26, cell);
        text_in(cell[0], FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, sponsor_text(team->sponsor[i]));
        text_in(cell[1], FONT_BODY, 14, theme.text, ALIGN_LEFT, zone_names[i]);
        number_in(cell[2], FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_RIGHT, money(each));
        number_in(cut_left(&cell[3], 28), FONT_BODY_BOLD, 14.5f, left <= 2 ? theme.warn : theme.text, ALIGN_LEFT, grouped(left));
        ui_bar(centred(cell[3], cell[3].w, 6), team->sponsor_races[i] > 0 ? (float)left / team->sponsor_races[i] : 0,
               left <= 2 ? theme.warn : theme.accent);
        number_in(cell[4], FONT_BODY_MEDIUM, 14.5f, theme.soft, ALIGN_RIGHT, money(each * left));
    }
    ui_scroll_end();
    cut_top(&area, 18);
    area.h = area.h > 340 ? 340 : area.h;
    forecast(ui_card(area, "Income in the next 16 races"));
}

static void revenue(struct area area)
{
    struct area inside = ui_modal(ui.width - 120 > 900 ? 900 : ui.width - 120, 500, "Income in the next 16 races");
    int i, has_income = 0;

    (void)area;
    desk_foot(&inside, 0, "Close", -1, ICON_NONE, NULL);
    for (i = 0; i < ZONES; i++) {
        has_income |= teams[player_team].sponsor[i] != NOBODY;
    }
    for (i = 0; i < GOODS; i++) {
        has_income |= teams[player_team].goods_state[i] == 0;
    }
    if (!has_income) {
        ui_empty(inside, ICON_HANDSHAKE, "No income to come", "Sponsors and licences for merchandise fill this chart.");
        return;
    }
    forecast(inside);
}

static void reports(struct area area)
{
    const struct team *team = &teams[player_team];
    struct area inside = ui_modal(ui.width - 120 > 860 ? 860 : ui.width - 120, 520, "Sponsor reports"), left, line;
    int i, count = 0, races, row = 0;

    (void)area;
    if (stage_can(1)) {
        desk_foot(&inside, 0, "Close", 1, ICON_CHART_COLUMN, "Income forecast");
    } else {
        desk_foot(&inside, 0, "Close", -1, ICON_NONE, NULL);
    }
    left = cut_left(&inside, inside.w * 0.5f - 14);
    cut_left(&inside, 28);
    line = cut_top(&left, 26);
    text_in(line, FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, form("At home in %s", country_text(current_track.country)));
    text_wrapped(cut_top(&left, 46), FONT_BODY, 13.5f, 18, theme.soft, "The next race is in the country of these companies. A good result there impresses them.");
    for (i = 0; i < SPONSORS; i++) {
        if (sponsors[i].country == current_track.country) {
            line = row_of(left, count, 34, 0);
            ui_row(line, count++, sponsors[i].team == player_team, 0);
            line = inset(line, 12, 0);
            if (sponsors[i].team == player_team) {
                text_in(line, FONT_BODY_BOLD, 13, theme.good, ALIGN_RIGHT, "Your sponsor");
            }
            text_in(line, FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT, sponsor_text(i));
        }
    }
    if (count == 0) {
        text_in(cut_top(&left, 30), FONT_BODY, 14, theme.soft, ALIGN_LEFT, "None of the companies is from there.");
    }
    text_in(cut_top(&inside, 26), FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, "Contracts by races left");
    cut_top(&inside, 6);
    for (i = count = 0; i < ZONES; i++) {
        count += team->sponsor[i] != NOBODY;
    }
    if (count == 0) {
        text_in(cut_top(&inside, 30), FONT_BODY, 14, theme.soft, ALIGN_LEFT, "You have no sponsors.");
        return;
    }
    inside = ui_scroll(inside, count * 34);
    for (races = 0; races < 256; races++) {
        for (i = 0; i < ZONES; i++) {
            if (team->sponsor[i] != NOBODY && team->sponsor_races_left[i] == races) {
                line = row_of(inside, row, 34, 0);
                ui_row(line, row++, 0, 0);
                line = inset(line, 12, 0);
                number_in(cut_right(&line, 70), FONT_BODY_BOLD, 14, races <= 2 ? theme.warn : theme.text, ALIGN_RIGHT,
                          form("%d race%s", races, races == 1 ? "" : "s"));
                text_in(line, FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT, sponsor_text(team->sponsor[i]));
            }
        }
    }
    ui_scroll_end();
}

/* The space on the car --------------------------------------------------------------------------------------------- */

enum zone_state { ZONE_CLOSED, ZONE_OPEN, ZONE_SOLD };

static int pointed_zone = -1;

static int zone_control(int zone)
{
    int i;

    for (i = 2; i < (int)control_count; i++) {
        if (page_controls[i].value == zone + 20) {
            return i;
        }
    }
    return -1;
}

static enum zone_state state_of(int zone)
{
    return teams[player_team].sponsor[zone] != NOBODY ? ZONE_SOLD : desk_page_can(zone_control(zone)) ? ZONE_OPEN : ZONE_CLOSED;
}

static colour zone_colour(int zone, enum zone_state state)
{
    if (state == ZONE_SOLD) {
        return theme.good;
    }
    return state == ZONE_CLOSED ? theme.line : blend(theme.line, 0xFFFFFFFF, 0.92f - 0.13f * zone_class[zone]);
}

/* Shapes on a drawing of 100 by 100 units; the drawing looks down on the car, and at the driver from the front. */
#define SHAPE 14
struct shape {
    int zone;          /* -1: only drawn */
    float points[SHAPE * 2];
    int count;
};

static const struct shape car_shapes[] = {
    {-1, {26, 31, 74, 31, 74, 33, 26, 33}, 4},                      /* front suspension */
    {-1, {24, 80, 76, 80, 76, 82.5f, 24, 82.5f}, 4},                /* rear suspension */
    {-1, {43, 6, 57, 6, 61, 34, 63, 44, 37, 44, 39, 34}, 6},        /* nose */
    {-1, {37, 44, 63, 44, 66, 80, 57, 94, 43, 94, 34, 80}, 6},      /* body */
    {20, {12, 5, 45, 2, 45, 9, 28, 11, 12, 13}, 5},
    {21, {55, 2, 88, 5, 88, 13, 72, 11, 55, 9}, 5},
    {5, {21, 47, 35, 44, 35, 69, 25, 69, 19, 63, 19, 51}, 6},
    {5, {65, 44, 79, 47, 81, 51, 81, 63, 75, 69, 65, 69}, 6},
    {4, {42, 58, 58, 58, 55, 88, 45, 88}, 4},
    {3, {20, 91, 80, 91, 80, 98.5f, 20, 98.5f}, 4},
};
static const struct shape helmet_shapes[] = { /* from the side, looking to the left */
    {-1, {12, 58, 9, 40, 14, 25, 26, 13, 42, 7, 58, 7, 74, 13, 86, 25, 92, 42, 92, 60, 87, 76, 76, 88, 34, 92, 17, 82}, 14},
    {2, {30, 14, 43, 9.5f, 57, 9.5f, 70, 14, 78, 21, 72, 27, 26, 27, 23, 20}, 8},
    {0, {14, 31, 58, 31, 63, 36, 63, 47, 57, 52, 12.5f, 52, 11.5f, 41}, 7},
    {1, {15, 58, 44, 58, 41, 87, 34, 88, 20, 80}, 5},
    {6, {50, 58, 70, 58, 73, 62, 71, 84, 47, 87}, 5},
    {19, {70, 32, 82, 30, 88, 43, 88, 59, 84, 73, 78, 79, 77, 56, 70, 50}, 8},
};
static const struct shape suit_shapes[] = {
    {-1, {36, 3, 64, 3, 76, 9, 70, 48, 72, 97, 28, 97, 30, 48, 24, 9}, 8}, /* trunk and legs */
    {-1, {24, 9, 32, 14, 24, 47, 11, 44}, 4},
    {-1, {76, 9, 68, 14, 76, 47, 89, 44}, 4},
    {15, {33, 13, 48, 13, 48, 24, 33, 24}, 4},
    {16, {52, 13, 67, 13, 67, 24, 52, 24}, 4},
    {13, {21, 15, 28, 17, 25, 28, 17.5f, 26}, 4},
    {14, {16.5f, 30, 24, 32, 21.5f, 42, 13.5f, 40}, 4},
    {17, {79, 15, 72, 17, 75, 28, 82.5f, 26}, 4},
    {18, {83.5f, 30, 76, 32, 78.5f, 42, 86.5f, 40}, 4},
    {7, {33, 52, 47, 52, 47, 63, 33, 63}, 4},
    {8, {33, 66, 47, 66, 47, 77, 33, 77}, 4},
    {9, {33, 80, 47, 80, 47, 91, 33, 91}, 4},
    {10, {53, 52, 67, 52, 67, 63, 53, 63}, 4},
    {11, {53, 66, 67, 66, 67, 77, 53, 77}, 4},
    {12, {53, 80, 67, 80, 67, 91, 53, 91}, 4},
};

static void draw_wheel(struct area area, float x, float y, float w, float h)
{
    fill_round(area_of(area.x + area.w * x / 100, area.y + area.h * y / 100, area.w * w / 100, area.h * h / 100), 6, 0xFF07080A);
}

/* only: the one zone that is of interest, or -1. Returns the zone that was clicked, or -1. */
static int draw_shapes(struct area area, const struct shape *shapes, int count, int only)
{
    int i, k, clicked = -1;

    for (i = 0; i < count; i++) {
        const struct shape *shape = &shapes[i];
        float points[SHAPE * 2], left = 1e9f, right = -1e9f, top = 1e9f, bottom = -1e9f;
        colour of = blend(theme.panel, theme.accent, 0.38f);

        for (k = 0; k < shape->count; k++) {
            float x = points[k * 2] = area.x + area.w * shape->points[k * 2] / 100;
            float y = points[k * 2 + 1] = area.y + area.h * shape->points[k * 2 + 1] / 100;

            left = x < left ? x : left;
            right = x > right ? x : right;
            top = y < top ? y : top;
            bottom = y > bottom ? y : bottom;
        }
        if (shape->zone >= 0) {
            int zone = shape->zone;

            of = theme.line;
            if (only < 0) {
                enum zone_state state = state_of(zone);

                of = zone_colour(zone, state);
                if (ui_press(area_of(left, top, right - left, bottom - top)) && state == ZONE_OPEN) {
                    clicked = zone;
                }
                if (ui_is_hot()) {
                    pointed_zone = zone;
                }
                ui_tip(form("%s: %s", zone_names[zone], state == ZONE_SOLD ? sponsor_text(teams[player_team].sponsor[zone])
                                                        : state == ZONE_OPEN ? class_names[zone_class[zone]] : "no bidder now"));
            } else if (only == zone) {
                of = theme.good;
            }
        }
        fill_path(points, shape->count, of);
        if (shape->zone >= 0 && only < 0 && shape->zone == pointed_zone) {
            draw_path(points, shape->count, 1, 3, theme.accent);
        }
    }
    return clicked;
}

static int draw_places(struct area area, int only)
{
    struct area car = cut_left(&area, area.w * 0.5f), helmet, suit;
    int clicked = -1, hit;
    float height = car.h > car.w * 2.1f ? car.w * 2.1f : car.h;

    car = centred(car, height * 0.5f, height);
    draw_wheel(car, 8, 22, 17, 20);
    draw_wheel(car, 75, 22, 17, 20);
    draw_wheel(car, 4, 72, 21, 21);
    draw_wheel(car, 75, 72, 21, 21);
    hit = draw_shapes(car, car_shapes, sizeof(car_shapes) / sizeof(car_shapes[0]), only);
    clicked = hit >= 0 ? hit : clicked;
    fill_round(area_of(car.x + car.w * 0.43f, car.y + car.h * 0.46f, car.w * 0.14f, car.h * 0.1f), 12, 0xFF07080A);
    helmet = cut_top(&area, area.h * 0.36f);
    height = helmet.h < helmet.w ? helmet.h : helmet.w;
    hit = draw_shapes(centred(helmet, height, height), helmet_shapes, sizeof(helmet_shapes) / sizeof(helmet_shapes[0]), only);
    clicked = hit >= 0 ? hit : clicked;
    cut_top(&area, 14);
    suit = area;
    height = suit.h < suit.w * 1.5f ? suit.h : suit.w * 1.5f;
    hit = draw_shapes(centred(suit, height * 0.72f, height), suit_shapes, sizeof(suit_shapes) / sizeof(suit_shapes[0]), only);
    return hit >= 0 ? hit : clicked;
}

static void spaces(struct area area)
{
    const struct team *team = &teams[player_team];
    struct area drawing = cut_left(&area, area.w * 0.54f), inside, legend, corner, line;
    int zone, group, clicked, sold = 0, open = 0, row = 0, was_pointed = pointed_zone;
    float y;

    for (zone = 0; zone < ZONES; zone++) {
        sold += state_of(zone) == ZONE_SOLD;
        open += state_of(zone) == ZONE_OPEN;
    }
    cut_left(&area, 18);
    fill_round(drawing, 10, theme.panel);
    inside = inset(drawing, 20, 18);
    legend = cut_bottom(&inside, 20);
    key_of(&legend, blend(theme.line, 0xFFFFFFFF, 0.8f), "For sale: the brighter, the dearer");
    key_of(&legend, theme.good, "Sold");
    key_of(&legend, theme.line, "No bidder now");
    cut_bottom(&inside, 14);
    pointed_zone = -1;
    clicked = draw_places(inside, -1);

    inside = ui_card_with(area, "Space to sell", &corner);
    text_in(corner, FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, form("%d for sale, %d sold", open, sold));
    inside = ui_scroll(inside, 5 * 34 + ZONES * 36);
    y = inside.y;
    for (group = 0; group < 5; group++) {
        ui_label(area_of(inside.x, y + 8, inside.w, 20), class_names[group]);
        y += 34;
        for (zone = 0; zone < ZONES; zone++) {
            enum zone_state state = state_of(zone);

            if (zone_class[zone] != group) {
                continue;
            }
            line = area_of(inside.x, y, inside.w, 36);
            y += 36;
            if (!ui_in_sight(line)) {
                continue;
            }
            if (ui_row(line, row++, zone == was_pointed, state == ZONE_OPEN)) {
                clicked = zone;
            }
            if (state == ZONE_OPEN && ui_is_hot()) {
                pointed_zone = zone;
            }
            line = inset(line, 12, 0);
            fill_round(centred(cut_left(&line, 14), 10, 10), 3, zone_colour(zone, state));
            cut_left(&line, 10);
            if (state == ZONE_OPEN) {
                draw_icon_in(ICON_CHEVRON_RIGHT, cut_right(&line, 18), 15, theme.soft);
                text_in(cut_right(&line, 90), FONT_BODY_BOLD, 13.5f, theme.text, ALIGN_RIGHT, "See offers");
            } else if (state == ZONE_SOLD) {
                number_in(cut_right(&line, 64), FONT_BODY, 13, theme.soft, ALIGN_RIGHT,
                          form("%d race%s", team->sponsor_races_left[zone], team->sponsor_races_left[zone] == 1 ? "" : "s"));
                text_in(cut_right(&line, 130), FONT_BODY_BOLD, 13.5f, theme.good, ALIGN_RIGHT, sponsor_text(team->sponsor[zone]));
            } else {
                text_in(cut_right(&line, 100), FONT_BODY, 13, theme.faint, ALIGN_RIGHT, "No bidder");
            }
            text_in(line, FONT_BODY_MEDIUM, 14.5f, state == ZONE_CLOSED ? theme.soft : theme.text, ALIGN_LEFT, zone_names[zone]);
        }
    }
    ui_scroll_end();
    if (pointed_zone != was_pointed) {
        ui.wants_frame = 1; /* the list and the drawing show each other's */
    }
    if (clicked >= 0) {
        stage_press(zone_control(clicked));
    }
}

static void offers(struct area area)
{
    static const float widths[] = {0, 92, 120, 80, 120};
    static const char *const heads[] = {"Company", "Budget", "Worth", "Races", "Per race"};
    int zone = page_choice_3 >= 0 && page_choice_3 < ZONES ? page_choice_3 : 0, i, count = 0;
    struct area inside, cell[5];

    (void)area;
    for (i = 0; i < 10; i++) {
        count += offer_sponsors[i] != NOBODY;
    }
    inside = ui_modal(720, 212 + (count > 0 ? count : 1) * 42.0f, form("Offers for: %s", zone_names[zone]));
    desk_foot(&inside, 1, "Not now", 0, ICON_HANDSHAKE, "Sign this offer");
    ui_columns(inset(cut_top(&inside, 24), 12, 0), widths, 5, 16, cell);
    desk_head(cell, heads, 5, "llrrr");
    for (i = 0; i < 10; i++) {
        int sponsor = offer_sponsors[i];
        struct area line = row_of(inside, i, 42, 0);

        if (sponsor >= SPONSORS) {
            continue;
        }
        if (ui_row(line, i, chosen_offer == i, 1)) {
            stage_press(i + 2);
        }
        ui_columns(inset(line, 12, 0), widths, 5, 16, cell);
        draw_flag_of(sponsors[sponsor].country, cell[0].x, cell[0].y + 13, 16);
        cut_left(&cell[0], 36);
        text_in(cell[0], FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, sponsor_text(sponsor));
        ui_rating(centred(cell[1], cell[1].w, 8), 5 - sponsors[sponsor].wealth, 5);
        number_in(cell[2], FONT_BODY_BOLD, 15, theme.text, ALIGN_RIGHT, money(offer_amounts[i]));
        number_in(cell[3], FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_RIGHT, grouped(offer_races[i]));
        number_in(cell[4], FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_RIGHT, money(for_each_race(offer_amounts[i], offer_races[i])));
    }
}

/* A company that wants a place for one race, from a letter. */
static void one_off(struct area area)
{
    int zone = offered_zone < ZONES ? offered_zone : 0;
    struct area card = centred(area, area.w > 980 ? 980 : area.w, area.h > 540 ? 540 : area.h), inside, picture;

    fill_round(card, 12, theme.panel);
    inside = inset(card, 32, 28);
    picture = cut_left(&inside, inside.w * 0.5f);
    draw_places(picture, zone);
    cut_left(&inside, 32);
    ui_label(cut_top(&inside, 20), "One-off offer");
    text_in(cut_top(&inside, 48), FONT_NARROW_BOLD, 38, theme.text, ALIGN_LEFT, sponsor_text(offered_sponsor));
    cut_top(&inside, 16);
    ui_stat(cut_top(&inside, 74), "They pay", money(deal_amount), NULL, theme.good);
    ui_pair(cut_top(&inside, 30), "For this space", zone_names[zone]);
    ui_pair(cut_top(&inside, 30), "Next race", trimmed(current_track.name));
    ui_pair(cut_top(&inside, 30), "Races", grouped(deal_races));
    if (ui_button_if(stage_can(2), cut_bottom(&inside, 44), BUTTON_PLAIN, ICON_X, "Decline")) {
        stage_press(2);
    }
    cut_bottom(&inside, 10);
    if (ui_button_if(stage_can(1), cut_bottom(&inside, 44), BUTTON_MAIN, ICON_HANDSHAKE, "Accept the offer")) {
        stage_press(1);
    }
}

/* Merchandise ------------------------------------------------------------------------------------------------------- */

static const enum ui_icon goods_icons[GOODS] = {
    ICON_CAR, ICON_DISC, ICON_PAW_PRINT, ICON_GIFT, ICON_BOOK_OPEN, ICON_PUZZLE, ICON_SPADE, ICON_TV, ICON_FLAG_TRIANGLE_RIGHT,
    ICON_GAMEPAD_2, ICON_BASEBALL_CAP, ICON_FLAG, ICON_SHIRT, ICON_SHIRT, ICON_IMAGE, ICON_IMAGE, ICON_CALENDAR, ICON_CAMERA,
    ICON_KEY_ROUND, ICON_BADGE};

static void goods_tile(struct area area, int goods)
{
    const struct team *team = &teams[player_team];
    int state = team->goods_state[goods], costs = (goods_flags[goods] & 8) != 0, is_signed = state != NOBODY;
    int is_open = !is_signed && goods_wanted[goods] != 0, races = is_signed ? team->goods_races[goods] : goods_licence_races[goods];
    int amount = is_signed ? (int)team->goods_value[goods] : (int)licence_value(player_team, goods, races);
    struct area inside = inset(area, 14, 12), line;

    if (is_open && ui_press(area)) {
        stage_point_and_press(goods + 2);
    }
    fill_round(area, 8, is_open && ui_is_hot() ? theme.hover : is_open || is_signed ? theme.raised : fade(theme.raised, 0.45f));
    if (is_signed) {
        frame_round(area, 8, 1.5f, fade(theme.good, 0.7f));
    }
    line = cut_top(&inside, 22);
    draw_icon_in(goods_icons[goods], cut_left(&line, 22), 20, is_signed ? theme.good : is_open ? theme.text : theme.faint);
    cut_left(&line, 10);
    text_in(line, FONT_BODY_BOLD, 14.5f, is_open || is_signed ? theme.text : theme.soft, ALIGN_LEFT, trimmed(txt(0x901 + goods)));
    line = cut_bottom(&inside, 22);
    if (is_signed || is_open) {
        cut_left(&line, number_in(line, FONT_NARROW_BOLD, 19, theme.text, ALIGN_LEFT, short_money(amount)) + 8);
    }
    if (is_signed) {
        text_in(line, FONT_BODY_MEDIUM, 13, theme.good, ALIGN_LEFT,
                form("%d race%s left", team->goods_races_left[goods], team->goods_races_left[goods] == 1 ? "" : "s"));
    } else {
        text_in(line, FONT_BODY, 13, is_open ? theme.soft : theme.faint, ALIGN_LEFT,
                is_open ? form("for %d race%s", races, races == 1 ? "" : "s") : costs ? "Not at the moment" : "Nobody wants it now");
    }
}

static void merchandise(struct area area)
{
    static const char *const names[] = {"Licences", "Promotional goods"};
    static const char *const texts[] = {"Others make it and pay for your name", "You pay for it, and sponsors take notice"};
    const struct team *team = &teams[player_team];
    struct area top = cut_top(&area, 98), inside, card, corner;
    int i, k, earns = 0, costs = 0, left = rules.races_in_season - race_index;
    float height;

    for (i = 0; i < GOODS; i++) {
        int races = team->goods_races_left[i] < left ? team->goods_races_left[i] : left;

        if (team->goods_state[i] == 0) {
            earns += for_each_race((int)team->goods_value[i], team->goods_races[i]) * races;
        } else if (team->goods_state[i] == 0x1a) {
            costs += for_each_race((int)team->goods_value[i], team->goods_races[i]) * races;
        }
    }
    fill_round(top, 10, theme.panel);
    inside = inset(top, 22, 18);
    card = cut_right(&inside, inside.w * 0.42f);
    ui_stat(column(inside, 0, 2, 14), "Licences earn", money(earns), "Until the end of the season", earns > 0 ? theme.good : 0);
    ui_stat(column(inside, 1, 2, 14), "Promotion costs", money(costs), "Until the end of the season", 0);
    ui_label(cut_top(&card, 18), "Commercial department");
    cut_top(&card, 4);
    text_wrapped(card, FONT_BODY, 13.5f, 19, theme.text,
                 form("%d%% of the work goes into merchandise. More of it brings more licences.", team->merchandising_time));
    cut_top(&area, 18);
    height = (area.h - 18) / 2;
    height = height > 300 ? 300 : height;
    for (k = 0; k < 2; k++) {
        card = area_of(area.x, area.y + k * (height + 18), area.w, height);
        inside = ui_card_with(card, names[k], &corner);
        text_in(corner, FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, texts[k]);
        for (i = 0; i < 10; i++) {
            struct area shelf = area_of(inside.x, inside.y + i / 5 * (inside.h + 10) / 2, inside.w, (inside.h - 10) / 2);

            goods_tile(column(shelf, i % 5, 5, 10), k * 10 + i);
        }
    }
}

const struct screen sponsor_screens[] = {
    {draw_sponsors_time_page, SCREEN_EITHER, hunt, "Sponsor hunt", 23},
    {draw_sponsor_contracts_page, SCREEN_EITHER, contracts, "Sponsor contracts", 24},
    {draw_sponsorship_revenue_panel, SCREEN_PANEL, revenue},
    {draw_race_income_panel, SCREEN_PANEL, reports},
    {draw_sponsor_zones_page, SCREEN_EITHER, spaces, "Car space", 25},
    {draw_sponsor_offers_panel, SCREEN_PANEL, offers},
    {draw_sponsor_deal_page, SCREEN_EVENT, one_off, "An offer from a sponsor"},
    {draw_merchandise_page, SCREEN_EITHER, merchandise, "Merchandise", 26},
    {0},
};
