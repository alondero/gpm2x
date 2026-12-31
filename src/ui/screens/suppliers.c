/* Contracts for engines, tyres, spare parts, fuel and security. */
#include "../art.h"
#include "../desk.h"
#include "../game.h"
#include "../stage.h"

#define ENGINES 16
#define FIRMS 5
#define NO_ENGINE 4    /* engine_seasons without a contract */
#define FUEL_TEAMS 4   /* that a fuel company supplies, five with the last */

enum supply { SUPPLY_TYRES = 1, SUPPLY_FUEL, SUPPLY_PARTS, SUPPLY_SECURITY }; /* as show_supplier_offer_panel counts them */

extern char engine_names[];
extern unsigned char *nationality_names[];
extern int page_choice_3;
extern int supplier_kind;

unsigned int tyre_price(int supplier, int races);
unsigned int fuel_price(int supplier, int races);
unsigned int spares_price(int supplier, int races);
unsigned int security_price(int supplier, int races);
int engine_for_page(int team);
int count_fuel_teams(unsigned char supplier);
void draw_engine_contract_page(), draw_engine_suppliers_panel(), draw_next_engine_panel(), draw_engine_terms_panel(),
    draw_engine_reply_panel(), draw_tyre_contract_page(), draw_spares_contract_page(), draw_fuel_contract_page(),
    draw_security_contract_page(), draw_supplier_offer_panel();

/* Engines ----------------------------------------------------------------------------------------------------------- */

static const char *engine_text(int engine)
{
    return trimmed(engine_names + engines[engine].name * 0x14);
}

static const char *maker_text(int engine)
{
    return trimmed(manufacturer_names + engines[engine].manufacturer * 0x14);
}

static const char *teams_with(int engine, int *count)
{
    const char *text = "";
    int i;

    for (i = *count = 0; i < PLAYED_TEAMS; i++) {
        if (teams[i].control != 2 && teams[i].engine == engine && teams[i].engine_seasons != NO_ENGINE) {
            text = (*count)++ == 0 ? team_text(i) : form("%s, %s", text, team_text(i));
        }
    }
    return text;
}

/* A line for each engine. Returns the one that was clicked, or -1. */
static int engine_table(struct area area, int chosen, int has_teams)
{
    static const float widths[] = {0, 74, 74, 54, 104, 92, 190};
    static const char *const heads[] = {"Engine", "Power", "Weight", "Age", "Quality", "Price", "Teams"};
    struct area head = cut_top(&area, 24), cell[7];
    int i, clicked = -1, count, columns = has_teams ? 7 : 6;

    head = inset(head, 12, 0);
    cut_right(&head, 18);
    if (area.h >= ENGINES * 38) {
        head.w += 18; /* there is no scroll bar */
    }
    ui_columns(head, widths, columns, 16, cell);
    desk_head(cell, heads, columns, "lrrrlrl");
    area = ui_scroll(area, ENGINES * 38);
    for (i = 0; i < ENGINES; i++) {
        const struct engine *engine = &engines[i];
        struct area line = row_of(area, i, 38, 0);
        int is_own = teams[player_team].engine == i && teams[player_team].engine_seasons != NO_ENGINE;
        const char *who;

        if (!ui_in_sight(line)) {
            continue;
        }
        if (ui_row(line, i, i == chosen, 1)) {
            clicked = i;
        }
        who = teams_with(i, &count);
        ui_columns(inset(line, 12, 0), widths, columns, 16, cell);
        draw_flag_of(engine->country, cell[0].x, cell[0].y + 11, 16);
        cut_left(&cell[0], 36);
        text_in(cell[0], FONT_BODY_BOLD, 15, is_own ? blend(theme.accent, 0xFFFFFFFF, 0.35f) : theme.text, ALIGN_LEFT, engine_text(i));
        number_in(cell[1], FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_RIGHT, form("%d hp", engine->horsepower));
        number_in(cell[2], FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_RIGHT, form("%d kg", engine->weight));
        number_in(cell[3], FONT_BODY_MEDIUM, 14.5f, engine->age > 2 ? theme.warn : theme.text, ALIGN_RIGHT, grouped(engine->age));
        ui_rating(centred(cell[4], cell[4].w, 8), engine->quality + 1, 10);
        number_in(cell[5], FONT_BODY_MEDIUM, 14.5f, engine->price == 0 ? theme.good : theme.text, ALIGN_RIGHT,
                  engine->price == 0 ? "Free" : short_money(engine->price));
        if (has_teams) {
            text_in(cell[6], FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT,
                    count == 0 ? "\x97" : count > 2 ? form("%d teams", count) : who);
            if (count > 2) {
                ui_press(cell[6]);
                ui_tip(who);
            }
        }
    }
    ui_scroll_end();
    return clicked;
}

static int engine_races(void)
{
    const struct team *team = &teams[player_team];
    int races = rules.races_in_season - race_index;

    if (team->engine == team->engine_races_left) { /* agreed again with the same maker */
        races += (team->engine_seasons - 1) * 16;
    }
    return races;
}

static void ask_for_engine(int engine)
{
    stage_press(2);
    if (engine >= 0 && teams[player_team].engine_races_left >= ENGINES) {
        stage_then();
        stage_press_point(engine + 2, 320, 60 + engine * 18);
    }
}

static void engine_page(struct area area)
{
    const struct team *team = &teams[player_team];
    int own = team->engine < ENGINES ? team->engine : 0, has_contract = team->engine_seasons != NO_ENGINE;
    int next = team->engine_races_left, clicked;
    struct area top, inside, part, corner;

    if (!page_has_icon_bar) {
        shell_continue(&area, 3);
    }
    top = cut_top(&area, 184);
    fill_round(top, 10, theme.panel);
    inside = inset(top, 24, 20);
    part = cut_right(&inside, 288);
    if (has_contract) {
        ui_label(cut_top(&inside, 18), form("Your engine in %d", current_year));
        text_in(cut_top(&inside, 42), FONT_DISPLAY, 36, theme.text, ALIGN_LEFT, engine_text(own));
        corner = cut_top(&inside, 22);
        draw_flag_of(engines[own].country, corner.x, corner.y + 3, 16);
        cut_left(&corner, 34);
        text_in(corner, FONT_BODY_MEDIUM, 14, theme.soft, ALIGN_LEFT,
                form("%s \xB7 %s", text_is(maker_text(own), engine_text(own)) ? country_text(engines[own].country) : maker_text(own),
                     engine_races() == 1 ? "1 race left" : form("%d races left", engine_races())));
        cut_top(&inside, 14);
        ui_stat(column(inside, 0, 4, 12), "Power", form("%d hp", engines[own].horsepower), NULL, 0);
        ui_stat(column(inside, 1, 4, 12), "Weight", form("%d kg", engines[own].weight), NULL, 0);
        ui_stat(column(inside, 2, 4, 12), "Age", engines[own].age == 0 ? "New" : engines[own].age == 1 ? "1 year" : form("%d years", engines[own].age), NULL, 0);
        corner = column(inside, 3, 4, 12);
        ui_label(cut_top(&corner, 18), "Quality");
        ui_rating(centred(cut_top(&corner, 32), corner.w, 10), engines[own].quality + 1, 10);
    } else {
        ui_empty(inside, ICON_TRIANGLE_ALERT, "No engine", "You cannot race without an engine contract.");
    }
    cut_left(&part, 24);
    fill(area_of(part.x - 12, part.y, 1, part.h), theme.line);
    cut_left(&part, 12);
    ui_label(cut_top(&part, 18), form("Your engine in %d", current_year + 1));
    if (next < ENGINES) {
        text_in(cut_top(&part, 42), FONT_DISPLAY, 28, theme.text, ALIGN_LEFT, engine_text(next));
        corner = cut_top(&part, 24);
        draw_icon_in(ICON_CIRCLE_CHECK, cut_left(&corner, 20), 16, theme.good);
        cut_left(&corner, 6);
        text_in(corner, FONT_BODY_MEDIUM, 14, theme.good, ALIGN_LEFT, "Agreed");
    } else {
        text_in(cut_top(&part, 42), FONT_DISPLAY, 28, theme.warn, ALIGN_LEFT, "Not agreed yet");
        text_wrapped(cut_top(&part, 40), FONT_BODY, 13.5f, 18, theme.soft, "Good makers look at your results before they say yes.");
        if (ui_button_if(desk_page_can(2), cut_bottom(&part, 42), BUTTON_MAIN, ICON_HANDSHAKE, "Ask a maker")) {
            ask_for_engine(-1);
        }
    }
    cut_top(&area, 18);
    area.h = area.h > ENGINES * 38 + 92 ? ENGINES * 38 + 92 : area.h;
    inside = ui_card_with(area, "All engines", &corner);
    text_in(corner, FONT_BODY, 13.5f, theme.soft, ALIGN_RIGHT, next < ENGINES ? "" : "Choose one to ask for next year");
    clicked = engine_table(inside, has_contract ? own : -1, 1);
    if (clicked >= 0) {
        ask_for_engine(clicked);
    }
}

static struct area engine_choice(const char *title, int cancel, int agree, enum ui_icon icon, const char *label)
{
    struct area inside = ui_modal(ui.width - 80 > 1020 ? 1020 : ui.width - 80, ui.height - 60 > 760 ? 760 : ui.height - 60, title);
    int clicked;

    desk_foot(&inside, cancel, "Cancel", agree, icon, label);
    clicked = engine_table(inside, page_subject, 1);
    if (clicked >= 0) {
        stage_press(clicked + 2);
    }
    return inside;
}

static void engine_suppliers(struct area area)
{
    (void)area;
    engine_choice("Engine makers", 1, 0, ICON_EYE, "Look at it");
}

static void next_engine(struct area area)
{
    (void)area;
    engine_choice(form("Engine for %d", current_year + 1), 0, 1, ICON_HANDSHAKE, "Ask for a deal");
}

static void engine_terms(struct area area)
{
    int engine = page_subject >= 0 && page_subject < ENGINES ? page_subject : 0;
    struct area inside = ui_modal(520, 348, form("%s says yes", maker_text(engine)));

    (void)area;
    desk_foot(&inside, 1, "Back", 0, ICON_HANDSHAKE, "Accept");
    text_wrapped(cut_top(&inside, 48), FONT_BODY, 15, 22, theme.text,
                 engines[engine].price == 0 ? "They supply you for a whole year and ask no money for it."
                                            : "They supply you for a whole year at the price below.");
    ui_pair(cut_top(&inside, 30), "Engine", engine_text(engine));
    ui_pair(cut_top(&inside, 30), "Power", form("%d hp", engines[engine].horsepower));
    ui_pair(cut_top(&inside, 30), "Price of an engine", engines[engine].price == 0 ? "Free" : money(engines[engine].price));
    ui_pair(cut_top(&inside, 30), "Three engines together", engines[engine].price == 0 ? "Free" : money(engines[engine].price * 3));
}

static void engine_reply(struct area area)
{
    int engine = page_subject >= 0 && page_subject < ENGINES ? page_subject : 0, i, reply = page_choice_3 > 0 ? page_choice_3 : 0;
    struct area inside = ui_modal(520, 262, maker_text(engine));
    const char *text = "";

    (void)area;
    desk_foot(&inside, 0, "Close", -1, ICON_NONE, NULL);
    for (i = 0; i < 3; i++) { /* the reply is broken into three texts */
        const char *part = trimmed(form(txt(reply * 3 + 0x8c6 + i), nationality_names[engines[engine].country]));

        if (part[0] != 0) {
            text = text[0] == 0 ? part : form("%s %s", text, part);
        }
    }
    {
        char flat[320];

        for (i = 0; text[i] != 0 && i < 319; i++) {
            flat[i] = text[i] == '~' ? ' ' : text[i];
        }
        flat[i] = 0;
        text_wrapped(inside, FONT_BODY, 16, 24, theme.text, flat);
    }
}

/* The other suppliers ----------------------------------------------------------------------------------------------- */

struct deal {
    enum supply kind;
    const struct supplier *firms;
    int supplier, cost, races, races_left;
};

static struct deal deal_for(enum supply kind)
{
    const struct team *team = &teams[player_team];
    struct deal deal = {kind, tyre_suppliers, team->tyre_supplier, team->tyre_cost, team->tyre_races, team->tyre_races_left};

    if (kind == SUPPLY_FUEL) {
        deal.firms = fuel_suppliers;
        deal.supplier = team->fuel_supplier;
        deal.cost = team->fuel_cost;
        deal.races = team->fuel_races;
        deal.races_left = team->fuel_races_left;
    } else if (kind == SUPPLY_PARTS) {
        deal.firms = parts_suppliers;
        deal.supplier = team->parts_supplier;
        deal.cost = team->parts_cost;
        deal.races = team->parts_races;
        deal.races_left = team->parts_races_left;
    } else if (kind == SUPPLY_SECURITY) {
        deal.firms = security_firms;
        deal.supplier = team->security_adviser;
        deal.cost = team->security_cost;
        deal.races = team->security_races;
        deal.races_left = team->security_races_left;
    }
    return deal;
}

static int firm_of(int team, enum supply kind)
{
    return kind == SUPPLY_TYRES ? teams[team].tyre_supplier : kind == SUPPLY_FUEL ? teams[team].fuel_supplier
         : kind == SUPPLY_PARTS ? teams[team].parts_supplier : teams[team].security_adviser;
}

static const char *customers(enum supply kind, int firm, int *count)
{
    const char *text = "";
    int i;

    for (i = *count = 0; i < PLAYED_TEAMS; i++) {
        if (teams[i].control != 2 && firm_of(i, kind) == firm) {
            text = (*count)++ == 0 ? team_text(i) : form("%s, %s", text, team_text(i));
        }
    }
    return text;
}

/* The button of a firm; the button that leaves the page has the value of the first firm. */
static int firm_control(int firm)
{
    int i;

    for (i = 2; i < (int)control_count && i < 8; i++) {
        if (page_controls[i].value == firm) {
            return i;
        }
    }
    return -1;
}

static const char *engine_for_fuel(int firm, int *is_own)
{
    int i, own = engine_for_page(player_team);

    *is_own = own >= 0 && own < ENGINES && engines[own].fuel_supplier == firm;
    if (*is_own) {
        return engine_text(own);
    }
    for (i = 0; i < ENGINES; i++) {
        if (engines[i].fuel_supplier == firm) {
            return engine_text(i);
        }
    }
    return "\x97";
}

static void supply_page(struct area area, enum supply kind, const char *what, const char *why, enum ui_icon icon)
{
    const float is_wide = area.w >= 1000, widths[] = {0, is_wide ? 150.0f : 100.0f, is_wide ? 110.0f : 92.0f, is_wide ? 200.0f : 120.0f,
                                                     kind != SUPPLY_FUEL ? 1.0f : is_wide ? 150.0f : 104.0f, 104};
    const char *const heads[] = {"Company", "Quality", "Price per race", "Teams supplied", kind == SUPPLY_FUEL ? "Made for" : "", ""};
    struct deal deal = deal_for(kind);
    int has_deal = deal.supplier >= 0 && deal.supplier < FIRMS, i, k, order[FIRMS], count, columns = 6;
    float rows = (FIRMS + (kind == SUPPLY_SECURITY)) * 58.0f, tall = rows + 96;
    struct area top, inside, part, cell[6];

    if (!page_has_icon_bar) {
        shell_continue(&area, 1);
    }
    area.w = area.w > 1240 ? 1240 : area.w;
    for (i = 0; i < FIRMS; i++) { /* the best first */
        for (k = i; k > 0 && deal.firms[order[k - 1]].quality < deal.firms[i].quality; k--) {
            order[k] = order[k - 1];
        }
        order[k] = i;
    }
    top = cut_top(&area, 116);
    fill_round(top, 10, theme.panel);
    inside = inset(top, 24, 20);
    part = cut_left(&inside, 76);
    fill_round(area_of(part.x, part.y + 8, 60, 60), 12, blend(theme.panel, has_deal ? theme.accent : theme.warn, 0.2f));
    draw_icon_in(has_deal ? icon : ICON_TRIANGLE_ALERT, area_of(part.x, part.y + 8, 60, 60), 28, has_deal ? theme.accent : theme.warn);
    if (has_deal) {
        ui_stat(cut_left(&inside, inside.w * 0.32f), "Your supplier", trimmed(deal.firms[deal.supplier].name), what, 0);
        ui_stat(cut_left(&inside, inside.w * 0.33f), "Cost", money(deal.cost), "For each race", 0);
        ui_label(cut_top(&inside, 18), "Contract");
        text_in(cut_top(&inside, 32), FONT_NARROW_BOLD, 28, deal.races_left <= 2 ? theme.warn : theme.text, ALIGN_LEFT,
                form("%d race%s left", deal.races_left, deal.races_left == 1 ? "" : "s"));
        cut_top(&inside, 6);
        ui_bar(cut_top(&inside, 6), deal.races > 0 ? (float)deal.races_left / deal.races : 0,
               deal.races_left <= 2 ? theme.warn : theme.accent);
    } else {
        cut_top(&inside, 8);
        text_in(cut_top(&inside, 34), FONT_NARROW_BOLD, 28, theme.text, ALIGN_LEFT, "No contract");
        text_in(cut_top(&inside, 24), FONT_BODY, 14.5f, kind == SUPPLY_SECURITY ? theme.soft : theme.warn, ALIGN_LEFT,
                kind == SUPPLY_SECURITY ? "Nobody guards your designs." : "You cannot race before you have signed one.");
    }
    cut_top(&area, 18);
    part = area;
    part.h = part.h > tall ? tall : part.h;
    inside = ui_card(part, "Companies");
    part = inset(cut_top(&inside, 22), 14, 0);
    part.w -= inside.h - 4 < rows ? 18 : 0;
    ui_columns(part, widths, columns, 18, cell);
    desk_head(cell, heads, columns, "llrlll");
    cut_top(&inside, 4);
    inside = ui_scroll(inside, rows);
    for (i = 0; i < FIRMS; i++) {
        int firm = order[i], is_own = 0, control = firm_control(firm), is_full = kind == SUPPLY_FUEL && count_fuel_teams((unsigned char)firm) > FUEL_TEAMS;
        struct area line = row_of(inside, i, 54, 4);
        const char *who = customers(kind, firm, &count);

        ui_row(line, 1, deal.supplier == firm, 0);
        ui_columns(inset(line, 14, 0), widths, columns, 18, cell);
        text_in(cell[0], FONT_BODY_BOLD, 16, theme.text, ALIGN_LEFT, trimmed(deal.firms[firm].name));
        ui_rating(centred(cell[1], cell[1].w, 9), deal.firms[firm].quality + 1, 10);
        number_in(cell[2], FONT_BODY_BOLD, 15, theme.text, ALIGN_RIGHT, money(deal.firms[firm].price));
        text_in(cell[3], FONT_BODY, 13.5f, is_full ? theme.warn : theme.soft, ALIGN_LEFT,
                count == 0 ? "None" : count > 2 ? form("%d teams%s", count, is_full ? ", no room" : "") : who);
        if (count > 2) {
            ui_press(cell[3]);
            ui_tip(who);
        }
        if (kind == SUPPLY_FUEL) {
            const char *name = engine_for_fuel(firm, &is_own);

            text_in(cell[4], is_own ? FONT_BODY_BOLD : FONT_BODY, 14, is_own ? theme.good : theme.soft, ALIGN_LEFT,
                    is_own ? form("%s (yours)", name) : name);
        }
        if (ui_button_if(desk_page_can(control), centred(cell[5], cell[5].w, 38), BUTTON_PLAIN, ICON_NONE,
                         deal.supplier == firm ? "Renew" : "Negotiate")) {
            stage_press(control);
        }
        if (deal.supplier == firm) {
            frame_round(centred(cell[5], cell[5].w, 38), 6, 1.5f, fade(theme.soft, 0.6f));
        }
    }
    if (kind == SUPPLY_SECURITY) {
        struct area line = row_of(inside, FIRMS, 54, 4);

        ui_row(line, 1, !has_deal, 0);
        ui_columns(inset(line, 14, 0), widths, columns, 18, cell);
        text_in(cell[0], FONT_BODY_BOLD, 16, theme.soft, ALIGN_LEFT, "Nobody");
        if (ui_button_if(has_deal && firm_control(FIRMS) > 0, centred(cell[5], cell[5].w, 38), BUTTON_PLAIN, ICON_NONE, "End contract")) {
            stage_press(firm_control(FIRMS));
        }
    }
    ui_scroll_end();
    cut_top(&area, tall + 18);
    if (area.h >= desk_note_height(area.w, why)) {
        desk_note(area, ICON_INFO, theme.info, why);
    }
}

static void tyres(struct area area)
{
    supply_page(area, SUPPLY_TYRES, "Tyres", "The quality of tyres changes from year to year, so a contract for one season is often long enough.",
                ICON_CIRCLE_DOT);
}

static void spares(struct area area)
{
    supply_page(area, SUPPLY_PARTS, "Spare parts", "Good spare parts break less often in a race.", ICON_WRENCH);
}

static void fuel(struct area area)
{
    supply_page(area, SUPPLY_FUEL, "Fuel", "Fuel made for your engine suits it best. Without it, take the best fuel that you can pay.", ICON_FUEL);
}

static void security(struct area area)
{
    supply_page(area, SUPPLY_SECURITY, "Security", "A good firm keeps spies away from your designs, and helps when you look into other teams.",
                ICON_SHIELD);
}

/* Terms of a contract ----------------------------------------------------------------------------------------------- */

static void supplier_offer(struct area area)
{
    enum supply kind = supplier_kind >= SUPPLY_TYRES && supplier_kind <= SUPPLY_SECURITY ? (enum supply)supplier_kind : SUPPLY_TYRES;
    struct deal deal = deal_for(kind);
    int firm = page_choice_2 >= 0 && page_choice_2 < FIRMS ? page_choice_2 : 0, races = desk_number(4), price = desk_number(5), usual, count, change;
    int least = kind == SUPPLY_SECURITY ? 1 : kind == SUPPLY_PARTS ? 16 : 8, most = kind == SUPPLY_SECURITY ? 16 : 48;
    int has_deal = deal.supplier >= 0 && deal.supplier < FIRMS, ends = has_deal ? deal.races_left * deal.cost : 0;
    struct area inside = ui_modal(620, ends > 0 ? 440 : 392, trimmed(deal.firms[firm].name)), line;
    const char *who = customers(kind, firm, &count);
    float place;

    (void)area;
    usual = (int)(kind == SUPPLY_TYRES ? tyre_price(firm, races) : kind == SUPPLY_FUEL ? fuel_price(firm, races)
                  : kind == SUPPLY_PARTS ? spares_price(firm, races) : security_price(firm, races));
    desk_foot(&inside, 0, "Cancel", races >= least && races <= most && price > 0 ? 1 : -1, ICON_HANDSHAKE, "Make the offer");
    text_in(cut_top(&inside, 22), FONT_BODY, 14, theme.soft, ALIGN_LEFT, count == 0 ? "Supplies no team at the moment" : count > 4 ? form("Supplies %d teams", count) : form("Supplies %s", who));
    cut_top(&inside, 18);

    line = cut_top(&inside, 40);
    text_in(cut_left(&line, 150), FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, "Length");
    change = ui_stepper(area_of(line.x, line.y + 2, 170, 36), form("%d race%s", races, races == 1 ? "" : "s"), races > least, races < most);
    if (change != 0) {
        stage_press(change > 0 ? 2 : 3);
    }
    cut_left(&line, 190);
    place = most > least ? (float)(races - least) / (most - least) : 0;
    place = place < 0 ? 0 : place > 1 ? 1 : place;
    if (ui_slider(centred(line, line.w, 26), &place)) {
        change = least + (int)(place * (most - least) + 0.5f);
        if (change != races) {
            desk_set_number(4, change);
        }
    }
    cut_top(&inside, 12);
    line = cut_top(&inside, 40);
    text_in(cut_left(&line, 150), FONT_BODY_BOLD, 15, theme.text, ALIGN_LEFT, "Price per race");
    desk_number_field(cut_left(&line, 170), 5, 7);
    cut_left(&line, 20);
    text_in(cut_left(&line, 128), FONT_BODY, 13.5f, price < usual ? theme.warn : theme.soft, ALIGN_LEFT, form("Usual: %s", money(usual)));
    if (ui_button_if(price != usual, cut_right(&line, 84), BUTTON_PLAIN, ICON_NONE, "Use it")) {
        desk_set_number(5, usual);
    }
    cut_top(&inside, 18);
    fill(cut_top(&inside, 1), theme.line);
    cut_top(&inside, 10);
    if (races < least || races > most) {
        text_in(cut_top(&inside, 28), FONT_BODY_MEDIUM, 14, theme.warn, ALIGN_LEFT, form("They sign for %d to %d races.", least, most));
    } else {
        ui_pair(cut_top(&inside, 28), "Over the whole contract", money(price * races));
    }
    text_in(cut_top(&inside, 26), FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, "A longer contract costs less for each race. A low offer can be refused.");
    if (ends > 0) {
        cut_top(&inside, 8);
        desk_note(inside, ICON_TRIANGLE_ALERT, theme.warn,
                  form("Ending the contract with %s costs %s.", trimmed(deal.firms[deal.supplier].name), money(ends)));
    }
}

const struct screen supplier_screens[] = {
    {draw_engine_contract_page, SCREEN_EITHER, engine_page, "Engine", 37},
    {draw_engine_suppliers_panel, SCREEN_PANEL, engine_suppliers},
    {draw_next_engine_panel, SCREEN_PANEL, next_engine},
    {draw_engine_terms_panel, SCREEN_PANEL, engine_terms},
    {draw_engine_reply_panel, SCREEN_PANEL, engine_reply},
    {draw_tyre_contract_page, SCREEN_EITHER, tyres, "Tyres", 38},
    {draw_spares_contract_page, SCREEN_EITHER, spares, "Spare parts", 39},
    {draw_fuel_contract_page, SCREEN_EITHER, fuel, "Fuel", 40},
    {draw_security_contract_page, SCREEN_EITHER, security, "Security", 41},
    {draw_supplier_offer_panel, SCREEN_PANEL, supplier_offer},
    {0},
};
