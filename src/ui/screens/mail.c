/* The inbox: all letters beside the one that is open. And the news. */
#include <stdlib.h>
#include <string.h>

#include "../art.h"
#include "../desk.h"
#include "../game.h"
#include "../stage.h"

#define MOST_LETTERS 70
#define KIND_DEAL 3
#define KIND_OFFER 4

extern int page_choice_3, page_draw;
extern unsigned char race_days[], race_months[];
extern unsigned char *component_names[], *research_line_names[], *sponsor_names[];
extern unsigned char viewed_mail_team, viewed_mail_message;

unsigned int helmet_number(int driver);
void show_race_news_options_panel(void);
void draw_mail_list_page(), draw_mail_message_page(), draw_mail_from(), draw_news_page(), draw_news_flash_page();

/* What a letter says ----------------------------------------------------------------------------------------------- */

struct letter {
    enum ui_icon icon;
    colour of;
    const char *from, *title, *text;
    int page;              /* where the player can do something about it, or 0 */
    const char *page_name;
};

static const char *name_in(unsigned char **names, int count, int index)
{
    return index >= 0 && index < count && names[index] != NULL ? trimmed((const char *)names[index]) : "";
}

static const char *driver_or(int driver)
{
    return driver >= 0 && driver < 78 ? driver_text(driver) : "Your driver";
}

static const char *races_text(int races)
{
    return races == 1 ? "1 race" : form("%d races", races);
}

static const char *firm_text(const struct supplier *firms, int firm)
{
    return firm >= 0 && firm < 5 ? trimmed(firms[firm].name) : "your supplier";
}

static void designer_letter(struct letter *letter, const int *values, int team)
{
    static const char *const facilities[] = {"CAD network", "CAM network", "carbon fibre unit", "wind tunnel", "manufacturing unit", "testing rig"};

    letter->icon = ICON_PENCIL_RULER;
    letter->of = theme.info;
    letter->from = form("%s, chief designer", chief_text(0, team));
    switch (values[0]) {
    case 0:
        letter->title = form("Project: %s", name_in(research_line_names, 9, values[1]));
        letter->text = (values[2] & 0x20) ? "We've done it! The project is finished. Break out the champagne!" : "This is how far we have come.";
        letter->icon = ICON_FLASK_CONICAL;
        letter->page = 20;
        letter->page_name = "Research";
        break;
    case 1:
        letter->title = "The new car is behind schedule";
        letter->text = "Progress on the new chassis has been slow. We need more people for it, or the design falls further behind.";
        letter->of = theme.warn;
        letter->page = 21;
        letter->page_name = "New chassis";
        break;
    case 2:
        letter->title = "The new car makes progress";
        letter->text = form("The new chassis came %d%% further since the last race. Let us keep up this effort for the rest of the season.", values[1]);
        letter->page = 21;
        letter->page_name = "New chassis";
        break;
    case 3:
        letter->title = "The new chassis is designed";
        letter->text = values[1] ? "The design is finished. You can use the new chassis after the next race." : "The design is finished. The new chassis is ready.";
        letter->of = theme.good;
        break;
    case 4:
        letter->title = "A step forward";
        letter->text = form("We have advanced our technology: %s.", name_in(component_names, 19, values[1]));
        letter->of = theme.good;
        break;
    default:
        letter->icon = ICON_FACTORY;
        letter->title = values[2] ? "A facility is being built" : "A facility is ready";
        letter->text = form(values[2] ? "The %s will be ready in %s." : "The %s has been built.",
                            values[1] >= 0 && values[1] < 6 ? facilities[values[1]] : "facility", races_text(values[2]));
        letter->of = values[2] ? theme.info : theme.good;
        letter->page = 6;
        letter->page_name = "Facilities";
    }
}

static void bank_letter(struct letter *letter, const int *values, int team)
{
    int lent = values[0] == 0x14, races = lent ? values[3] : values[4], payment = lent ? values[4] : values[3];

    letter->icon = ICON_LANDMARK;
    letter->of = theme.info;
    letter->from = "The bank";
    letter->title = lent ? form("You borrowed %s", money(values[1])) : form("You repaid %s", money(values[1]));
    letter->text = !lent && teams[team].loan_races_left == 0
        ? "Thank you. The loan is now paid in full."
        : form("You owe %s. There are %d payments left, and the next one is %s.", money(values[2]), races, money(payment));
    letter->page = 29;
    letter->page_name = "Bank loan";
}

static void doctor_letter(struct letter *letter, const int *values)
{
    static const char *const injuries[] = {"a very light injury", "a light injury", "a troublesome injury", "a major injury", "a serious injury"};
    const char *who = driver_or(values[0]);

    letter->icon = ICON_STETHOSCOPE;
    letter->of = theme.bad;
    letter->from = "Dr Karen Walsh";
    letter->page = 12;
    letter->page_name = "Drivers";
    if (values[1] == 0) {
        letter->title = form("%s is ill", who);
        letter->text = form("He cannot drive for the next %s. You must find somebody to take his place.",
                            races_text(values[0] >= 0 && values[0] < 78 ? drivers[values[0]].absence_races : 0));
        letter->of = theme.warn;
    } else if ((unsigned int)values[1] >= 100) {
        letter->title = form("%s will not race again", who);
        letter->text = "After the accident he is no longer fit for Formula One. You must find somebody to replace him for good.";
    } else {
        letter->title = form("%s is injured", who);
        letter->text = form("He had an accident and has %s. You must find somebody to take his place.",
                            values[1] >= 1 && values[1] <= 5 ? injuries[values[1] - 1] : "a very serious injury");
    }
}

static void insurance_letter(struct letter *letter, const int *values, int team)
{
    int seat;
    const char *text = "Your drivers are now insured like this:";
    static const char *const seats[] = {"Driver 1", "Driver 2", "Test driver"};

    letter->icon = ICON_SHIELD_CHECK;
    letter->of = theme.info;
    letter->from = "Mannings insurance";
    letter->page = 31;
    letter->page_name = "Insurance";
    if (values[1] == 0) {
        letter->title = "Your claim is refused";
        letter->text = form("%s had an accident, but you broke the rules of the FIA. We cannot pay you anything.", driver_or(values[0]));
        letter->of = theme.bad;
    } else if (values[0] == 0x14) {
        letter->title = "Your new policy";
        for (seat = 0; seat < 3; seat++) {
            int policy = teams[team].insurance_policy[seat];

            text = form("%s\n%s: third party%s%s", text, seats[seat], policy & 2 ? ", injury" : "", policy & 4 ? ", loss" : "");
        }
        letter->text = text;
    } else {
        letter->title = form("We pay you %s", money(values[1]));
        letter->text = form("This meets your claim for %s. The money is in your account.", driver_or(values[0]));
        letter->of = theme.good;
    }
}

static void personnel_letter(struct letter *letter, const int *values, int team)
{
    static const char *const who[] = {"Chief designer", "Chief engineer", "Chief mechanic", "Commercial manager", "Driver 1", "Driver 2", "Test driver"};
    const char *text = "These contracts end soon. Make sure that somebody fills the places.\n";
    int i;

    letter->icon = ICON_ID_CARD;
    letter->of = theme.warn;
    letter->from = "Linda Roberts, personnel";
    letter->title = "Contracts are ending";
    letter->page = 33;
    letter->page_name = "Staff";
    for (i = 0; i < 7; i++) {
        if ((values[1] >> i & 1) == 0) {
            continue;
        }
        if (i < 4) {
            text = form("%s\n%s", text, who[i]);
        } else {
            int driver = season_driver(team, i - 4), races = driver >= 0 ? drivers[driver].contract_races_left : 0;

            text = form("%s\n%s%s", text, driver >= 0 ? driver_text(driver) : who[i],
                        driver < 0 ? "" : races == 1 ? ": after the next race" : form(": in %d races", races));
        }
    }
    letter->text = text;
}

static void security_letter(struct letter *letter, const int *values)
{
    letter->icon = ICON_SHIELD;
    letter->of = theme.info;
    letter->from = "Linda Roberts, personnel";
    letter->page = 41;
    letter->page_name = "Security";
    if (values[0] == 1) {
        letter->from = "Head of security";
        letter->title = "A spy was caught";
        letter->text = "Someone tried to get into our buildings last night. Our security system caught them.";
        letter->of = theme.warn;
    } else if (values[0] == 0) {
        letter->title = "The security contract has ended";
        letter->text = form("%s no longer guards us. You should sign a new contract at once.", firm_text(security_firms, values[1]));
        letter->of = theme.warn;
    } else {
        letter->title = "Security contract signed";
        letter->text = form("%s now guards your buildings.", firm_text(security_firms, values[1]));
    }
}

static void worn_letter(struct letter *letter, const int *values, int team)
{
    const char *text = "A few parts are badly worn. You should have them replaced.\n";
    int seat, part;

    letter->icon = ICON_WRENCH;
    letter->of = theme.warn;
    letter->from = form("%s, chief designer", chief_text(0, team));
    letter->title = "Worn parts";
    letter->page = 1;
    letter->page_name = "The car";
    for (seat = 0; seat < 3; seat++) {
        int driver = season_driver(team, seat), count = 0;
        const char *list = "";

        if (seat == 2 && driver < 0) {
            continue;
        }
        for (part = 0; part < 17; part++) {
            if (values[seat] >> part & 1) {
                list = form("%s%s%s", list, count++ > 0 ? ", " : "", name_in(component_names, 19, part));
            }
        }
        text = form("%s\n%s: %s", text, driver >= 0 ? driver_text(driver) : form("Car %d", seat + 1), count > 0 ? list : "looks fine");
    }
    letter->text = text;
}

static void supplier_letter(struct letter *letter, const int *values, int team)
{
    static const struct {
        const char *what;
        int page, is_end;
    } kinds[] = {{"spare parts", 39, 1}, {"tyres", 38, 1}, {"tyres", 38, 0}, {"fuel", 40, 0}, {"fuel", 40, 1}, {"spare parts", 39, 0}};
    int kind = values[0], engine = values[1] >= 0 && values[1] < 16 ? values[1] : 0;

    letter->icon = ICON_PACKAGE;
    letter->from = "Linda Roberts, personnel";
    letter->page = 37;
    letter->page_name = "Suppliers";
    if (kind >= 0 && kind < 6) {
        const struct supplier *firms = kinds[kind].page == 38 ? tyre_suppliers : kinds[kind].page == 39 ? parts_suppliers : fuel_suppliers;

        letter->title = kinds[kind].is_end ? form("The contract for %s has ended", kinds[kind].what) : form("New contract for %s", kinds[kind].what);
        letter->text = form(kinds[kind].is_end ? "%s no longer supplies you. Sign a new contract before the next race." : "%s now supplies you.",
                            firm_text(firms, values[1]));
        letter->of = kinds[kind].is_end ? theme.bad : theme.good;
        letter->page = kinds[kind].page;
        return;
    }
    letter->icon = ICON_COG;
    letter->from = form("%s, chief engineer", chief_text(1, team));
    if (kind == 6) {
        letter->title = "Engines for next year";
        letter->text = form("%s has agreed to supply you with engines next year.", trimmed(manufacturer_names + engines[engine].manufacturer * 0x14));
        letter->of = theme.good;
    } else {
        letter->title = "The engine contract has ended";
        letter->text = "You should agree on engines for next year as soon as you can.";
        letter->of = theme.bad;
    }
}

static struct letter read_letter(int team, int place)
{
    const struct mail_message *message = &mail[team][place];
    const int *values = message->values;
    struct letter letter = {ICON_MAIL, theme.soft, "", "A letter", ""};
    int kind = abs(message->kind);

    switch (kind) {
    case 1:
        designer_letter(&letter, values, team);
        break;
    case KIND_DEAL:
        letter.icon = ICON_HANDSHAKE;
        letter.of = theme.good;
        letter.from = name_in(sponsor_names, 26, values[0]);
        letter.title = "Our sponsorship is agreed";
        letter.text = form("We are delighted to sponsor your team. We pay you %s over the next %s, and wish you every success!",
                           money(values[2]), races_text(values[3] & 0xFFFF));
        letter.page = 24;
        letter.page_name = "Contracts";
        break;
    case KIND_OFFER:
        letter.icon = ICON_HANDSHAKE;
        letter.from = name_in(sponsor_names, 26, values[1]);
        letter.of = values[0] == 0 ? theme.good : theme.soft;
        letter.title = values[0] == 0 ? "We would like to sponsor you" : "No agreement this time";
        letter.text = values[0] == 0 ? form("We offer you %s for a place on your car in the next race. Tell us what you think of it!", money(values[3]))
                                     : "We are sorry that we could not come to an arrangement. Maybe we can work together in the future.";
        break;
    case 5:
        bank_letter(&letter, values, team);
        break;
    case 6:
        letter.icon = ICON_SHOPPING_BAG;
        letter.of = theme.good;
        letter.from = form("%s, commercial manager", chief_text(3, team));
        letter.title = form("%s: %s", values[0] == 1 ? "New licence" : "New promotion", trimmed(txt(0x901 + values[1])));
        letter.text = values[0] == 1
            ? form("A maker puts our name on the product for the next %s and pays us %s.", races_text(values[3]), money(values[2]))
            : form("We pay %s to have it made for the next %s. It costs us money, but sponsors will notice us.", money(values[2]), races_text(values[3]));
        letter.page = 26;
        letter.page_name = "Merchandise";
        break;
    case 7:
        personnel_letter(&letter, values, team);
        break;
    case 8:
        security_letter(&letter, values);
        break;
    case 9:
        doctor_letter(&letter, values);
        break;
    case 10:
        insurance_letter(&letter, values, team);
        break;
    case 11:
        letter.icon = ICON_TROPHY;
        letter.of = theme.good;
        letter.from = "Herbert Bartoli, FIA";
        letter.title = form("Prize money: %s", money(values[0]));
        letter.text = form("We have paid it into your account for your result in %s.", trimmed(tracks[values[1] >= 0 && values[1] < 20 ? values[1] : 0].name));
        letter.page = 30;
        letter.page_name = "Accounts";
        break;
    case 12:
        worn_letter(&letter, values, team);
        break;
    case 14:
        supplier_letter(&letter, values, team);
        break;
    }
    return letter;
}

/* The state of a research project: design, then engineering, then the work of the mechanics. */
static void draw_project(struct area area, const int *values)
{
    static const char *const names[] = {"Design", "Engineering", "Mechanics"};
    static const char *const missing[] = {"", "designers", "engineers", "designers or engineers", "mechanics", "designers or mechanics",
                                          "mechanics or engineers", "people"};
    int flags = values[2], needed = values[7] > 0 ? values[7] : 1, part[3], i, level;

    part[0] = values[4] * 100 / needed;
    part[1] = part[0] > 50 ? values[5] * 100 / needed : 0;
    part[2] = part[1] > 50 && (flags & 0x40) ? values[6] * 400 / needed : 0;
    for (i = 0; i < 3; i++) {
        struct area line = cut_top(&area, 30), value = cut_right(&line, 60);
        int is_done = (flags & 0x20) || (i == 0 && !(flags & 2)) || (i == 1 && (flags & 4)), percent = is_done ? 100 : part[i] > 99 ? 99 : part[i];

        text_in(cut_left(&line, 110), FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT, names[i]);
        ui_bar(centred(line, line.w, 8), percent / 100.0f, percent == 100 ? theme.good : theme.accent);
        number_in(value, FONT_BODY_BOLD, 14, percent == 100 ? theme.good : theme.text, ALIGN_RIGHT, percent == 100 ? "Done" : form("%d%%", percent));
    }
    cut_top(&area, 8);
    if ((flags & 0x380) != 0) {
        const char *text = form("Part of the project stands still, because no %s work on it.", missing[(flags & 0x380) >> 7]);

        desk_note(area, ICON_TRIANGLE_ALERT, theme.warn, text);
        cut_top(&area, desk_note_height(area.w, text) + 8);
    }
    level = values[1] >= 0 && values[1] < 9 ? teams[player_team].line_progress[values[1]] / 10 : 0;
    if (level > 0) {
        text_in(cut_top(&area, 24), FONT_BODY, 14, theme.soft, ALIGN_LEFT, form("Our technology is at level %d.", level));
    }
}

/* Getting the game to a letter ------------------------------------------------------------------------------------- */

/* On the pages of 1996 a letter is reached through its kind, then with Next. The numbers are those of the buttons. */
enum { LIST_DELETE_ALL = 1, LIST_KINDS = 2, LETTER_DELETE = 1, LETTER_BACK, LETTER_NEXT, LETTER_PREVIOUS, LETTER_REPLY = 5 };
enum { NEW_NEXT = 1, NEW_PREVIOUS, NEW_REPLY, NEW_DELETE_ALL, NEW_CONTINUE };

static int same_kind(int place, int until) /* letters of the same kind before this place */
{
    int i, count = 0;

    for (i = 0; i < until; i++) {
        count += abs(mail[player_team][i].kind) == abs(mail[player_team][place].kind);
    }
    return count;
}

static void press_often(int control, int times)
{
    while (times-- > 0) {
        stage_press(control);
        stage_then();
    }
}

static void open_letter(int place)
{
    int is_letter = page_draw == (int)draw_mail_message_page, now = page_choice_3;

    if (!page_has_icon_bar) {
        press_often(place > now ? NEW_NEXT : NEW_PREVIOUS, abs(place - now));
    } else if (is_letter && now >= 0 && now < mail_count[player_team] && abs(mail[player_team][now].kind) == abs(mail[player_team][place].kind)) {
        int steps = same_kind(place, place) - same_kind(place, now);

        press_often(steps > 0 ? LETTER_NEXT : LETTER_PREVIOUS, abs(steps));
    } else {
        if (is_letter) {
            stage_press(LETTER_BACK);
            stage_then();
        }
        stage_press(LIST_KINDS + abs(mail[player_team][place].kind));
        stage_then();
        press_often(LETTER_NEXT, same_kind(place, place));
    }
}

static void delete_letter(int place)
{
    if (page_draw != (int)draw_mail_message_page || page_choice_3 != place) {
        open_letter(place);
    }
    stage_press(LETTER_DELETE);
    if (same_kind(place, mail_count[player_team]) > same_kind(place, place) + 1) { /* else the game goes back itself */
        stage_then();
        stage_press(LETTER_BACK);
    }
}

static void reply_to(int place)
{
    if (!page_has_icon_bar) {
        stage_press(NEW_REPLY);
        return;
    }
    if (page_draw != (int)draw_mail_message_page || page_choice_3 != place) {
        open_letter(place);
    }
    stage_press(same_kind(place, mail_count[player_team]) > 1 ? LETTER_REPLY : LETTER_NEXT); /* alone, it has no Next */
}

/* The page --------------------------------------------------------------------------------------------------------- */

static void draw_letter(struct area area, int team, int place)
{
    struct letter letter = read_letter(team, place);
    const struct mail_message *message = &mail[team][place];
    struct area head = cut_top(&area, 56), tile = cut_left(&head, 56);
    float width = area.w > 640 ? 640 : area.w;

    fill_round(tile, 28, blend(theme.panel, letter.of, 0.18f));
    draw_icon_in(letter.icon, tile, 26, letter.of);
    cut_left(&head, 16);
    text_in(cut_top(&head, 34), FONT_NARROW_BOLD, 25, theme.text, ALIGN_LEFT, letter.title);
    text_in(cut_top(&head, 20), FONT_BODY, 14, theme.soft, ALIGN_LEFT, letter.from);
    cut_top(&area, 18);
    fill(cut_top(&area, 1), theme.line);
    cut_top(&area, 20);
    area.w = width;
    cut_top(&area, text_wrapped(area, FONT_BODY, 16, 25, theme.text, letter.text) + 20);
    if (abs(message->kind) == 1 && message->values[0] == 0 && !(message->values[2] & 0x20)) {
        draw_project(area, message->values);
    }
}

static void ask_what_to_show(int unused)
{
    (void)unused;
    show_race_news_options_panel();
}

/* Letters and news can also open by themselves after a race. */
static void options_button(struct area *corner)
{
    if (page_has_icon_bar && ui_icon_button(cut_right(corner, 26), ICON_SETTINGS, "What to show after a race")) {
        stage_call(ask_what_to_show, 0);
    }
    cut_right(corner, 8);
}

static void inbox(struct area area)
{
    int places[MOST_LETTERS], count = 0, i, all = mail_count[player_team], shown = -1, is_event = !page_has_icon_bar;
    struct area list, corner, inside, foot;

    for (i = (all > MOST_LETTERS ? MOST_LETTERS : all) - 1; i >= 0; i--) { /* the latest first */
        if (mail[player_team][i].kind > 0) {
            places[count++] = i;
        }
    }
    if (is_event) {
        shell_continue(&area, NEW_CONTINUE);
    }
    if (page_draw == (int)draw_mail_message_page && page_choice_3 >= 0 && page_choice_3 < all) {
        shown = page_choice_3;
    } else if (count > 0) {
        shown = places[0];
    }
    if (count == 0) {
        area.h = area.h > 420 ? 420 : area.h;
        inside = ui_card_with(area, "No letters", &corner);
        options_button(&corner);
        ui_empty(inside, ICON_MAIL_OPEN, "Your inbox is empty", "Letters arrive after each race and when you sign something.");
        return;
    }
    list = cut_left(&area, area.w * 0.4f > 460 ? 460 : area.w * 0.4f);
    cut_left(&area, 18);
    inside = ui_card_with(list, form("%d letter%s", count, count == 1 ? "" : "s"), &corner);
    options_button(&corner);
    i = is_event ? NEW_DELETE_ALL : LIST_DELETE_ALL;
    if ((is_event || page_draw == (int)draw_mail_list_page) && stage_can(i)) {
        if (ui_icon_button(cut_right(&corner, 26), ICON_TRASH_2, "Delete all letters")) {
            stage_press(i);
        }
    } else if (!is_event && ui_icon_button(cut_right(&corner, 26), ICON_TRASH_2, "Delete all letters")) {
        stage_press(LETTER_BACK);
        stage_then();
        stage_press(LIST_DELETE_ALL);
    }
    inside = ui_scroll(inside, count * 64);
    for (i = 0; i < count; i++) {
        struct area line = row_of(inside, i, 60, 4);
        struct letter letter;

        if (!ui_in_sight(line)) {
            continue;
        }
        if (ui_row(line, 0, places[i] == shown, 1) && places[i] != shown) {
            open_letter(places[i]);
        }
        letter = read_letter(player_team, places[i]);
        draw_icon_in(letter.icon, cut_left(&line, 50), 20, letter.of);
        cut_right(&line, 10);
        line = inset(line, 0, 10);
        text_in(cut_top(&line, 21), FONT_BODY_BOLD, 14.5f, theme.text, ALIGN_LEFT, letter.title);
        text_in(line, FONT_BODY, 13, theme.soft, ALIGN_LEFT, letter.from);
    }
    ui_scroll_end();

    fill_round(area, 10, theme.panel);
    inside = inset(area, 28, 26);
    if (shown < 0) {
        return;
    }
    foot = cut_bottom(&inside, 44);
    cut_bottom(&inside, 16);
    draw_letter(inside, player_team, shown);
    if (abs(mail[player_team][shown].kind) == KIND_OFFER && mail[player_team][shown].values[0] == 0) {
        if (ui_button_if(!is_event || stage_can(NEW_REPLY), cut_left(&foot, 190), BUTTON_MAIN, ICON_REPLY, "See the offer")) {
            reply_to(shown);
        }
    } else if (!is_event) {
        struct letter letter = read_letter(player_team, shown);

        if (letter.page > 0 && ui_button(cut_left(&foot, 190), BUTTON_PLAIN, ICON_CHEVRON_RIGHT, letter.page_name)) {
            stage_call(desk_open, letter.page);
        }
    }
    if (!is_event && ui_button(cut_right(&foot, 120), BUTTON_QUIET, ICON_TRASH_2, "Delete")) {
        delete_letter(shown);
    }
}

/* The letter that an offer came from, once more. */
static void letter_again(struct area area)
{
    int team = viewed_mail_team < PLAYED_TEAMS ? viewed_mail_team : 0;
    struct area inside = centred(area, area.w > 820 ? 820 : area.w, area.h > 480 ? 480 : area.h), foot;

    fill_round(inside, 12, theme.panel);
    inside = inset(inside, 32, 30);
    foot = cut_bottom(&inside, 44);
    if (ui_button(cut_right(&foot, 170), BUTTON_MAIN, ICON_NONE, "Back to the inbox")) {
        stage_press(2);
    }
    if (ui_button(cut_left(&foot, 120), BUTTON_QUIET, ICON_TRASH_2, "Delete")) {
        stage_press(1);
    }
    draw_letter(inside, team, viewed_mail_message < MOST_LETTERS ? viewed_mail_message : 0);
}

/* News -------------------------------------------------------------------------------------------------------------- */

static const char *story_text(const struct news_story *story)
{
    char text[201];
    int i;

    for (i = 0; i < 200 && story->text[i] != 0; i++) {
        text[i] = story->text[i] == '~' || story->text[i] == '\n' ? ' ' : story->text[i];
    }
    text[i] = 0;
    return trimmed(text);
}

static const struct image *story_picture(const struct news_story *story)
{
    const struct image *picture = NULL;

    if ((story->flags & 3) == 3) { /* the helmet of the driver that it is about */
        picture = art_picture(form("news\\df%d.pcx", helmet_number(story->subject >= 0 && story->subject < 78 ? story->subject : 0)));
    }
    return picture != NULL ? picture : art_picture(form("news\\%.20s", story->picture));
}

static const char *news_date(void) /* three days before the race */
{
    static const char *const months[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September",
                                         "October", "November", "December"};
    int race = race_index >= 0 && race_index < 17 ? race_index : 0, day = race_days[race] - 3, month = race_months[race];

    if (!page_has_icon_bar) {
        return form("%d", current_year); /* also shown in the winter */
    }
    if (day <= 0) {
        day += 31;
        month--;
    }
    return form("%d %s %d", day, months[month >= 0 && month < 12 ? month : 0], current_year);
}

static void draw_story(struct area area, const struct news_story *story)
{
    const struct image *picture = story_picture(story);
    int is_tall = (story->flags & 1) != 0;
    float size, height;
    struct area text;

    fill_round(area, 12, theme.panel);
    if (is_tall) {
        struct area frame = inset(cut_right(&area, area.w * 0.48f), 24, 24);

        if (picture != NULL) {
            draw_image(picture, frame, 10, 1);
        }
        text = inset(area, 32, 32);
    } else {
        struct area frame = cut_top(&area, area.h * 0.66f);

        if (picture != NULL) {
            draw_image(picture, frame, 12, 1);
            fill(area_of(frame.x, frame.y + frame.h - 12, frame.w, 12), theme.panel);
            clip_push(area_of(frame.x, frame.y + frame.h - 14, frame.w, 14));
            draw_image(picture, area_of(frame.x, frame.y, frame.w, frame.h), 0, 1);
            clip_pop();
        }
        text = inset(area, 32, 24);
    }
    fill(area_of(text.x, text.y + 3, 4, 14), theme.accent);
    text_in(area_of(text.x + 14, text.y, text.w - 14, 20), FONT_BODY_BOLD, 13, theme.soft, ALIGN_LEFT, form("Racing News \xB7 %s", news_date()));
    cut_top(&text, 32);
    for (size = is_tall ? 46.0f : 42.0f; size > 20; size -= 2) {
        height = text_wrapped(text, FONT_DISPLAY, size, size * 1.12f, 0, story_text(story));
        if (height <= text.h) {
            break;
        }
    }
    text_wrapped(text, FONT_DISPLAY, size, size * 1.12f, theme.text, story_text(story));
}

static void news(struct area area)
{
    int count = shown_news != NULL ? shown_news->count : 0, now = page_choice_1, i;
    struct area list, inside, corner;

    count = count > 58 ? 58 : count;
    if (!page_has_icon_bar) {
        shell_continue(&area, 1);
    }
    if (count <= 0) {
        area.h = area.h > 420 ? 420 : area.h;
        ui_empty(ui_card(area, NULL), ICON_NEWSPAPER, "No news today", NULL);
        return;
    }
    now = now < 0 || now >= count ? 0 : now;
    area.h = area.h > area.w * 0.6f ? area.w * 0.6f : area.h;
    if (count > 1) {
        list = cut_right(&area, area.w * 0.32f > 380 ? 380 : area.w * 0.32f);
        cut_right(&area, 18);
        inside = ui_card_with(list, "Headlines", &corner);
        options_button(&corner);
        inside = ui_scroll(inside, count * 80);
        for (i = 0; i < count; i++) {
            struct area line = row_of(inside, i, 76, 4), tile;
            const struct image *picture;
            float high;

            if (!ui_in_sight(line)) {
                continue;
            }
            if (ui_row(line, 0, i == now, 1) && i != now) {
                press_often(i > now ? 2 : 3, abs(i - now));
            }
            line = inset(line, 10, 9);
            tile = centred(cut_left(&line, 64), 64, 46);
            picture = story_picture(&shown_news->stories[i]);
            if (picture != NULL) {
                draw_image(picture, tile, 5, i == now ? 1.0f : 0.75f);
            }
            cut_left(&line, 12);
            clip_push(line);
            high = text_wrapped(line, FONT_BODY_MEDIUM, 13.5f, 18, 0, story_text(&shown_news->stories[i]));
            text_wrapped(area_of(line.x, line.y + (high < line.h ? (line.h - high) / 2 : 4), line.w, line.h), FONT_BODY_MEDIUM, 13.5f, 18,
                         i == now ? theme.text : theme.soft, story_text(&shown_news->stories[i]));
            clip_pop();
        }
        ui_scroll_end();
    }
    draw_story(area, &shown_news->stories[now]);
}

static void news_flash_page(struct area area)
{
    shell_continue(&area, 1);
    draw_story(centred(area, area.w > 1100 ? 1100 : area.w, area.h > 720 ? 720 : area.h), &news_flash.stories[0]);
}

const struct screen mail_screens[] = {
    {draw_mail_list_page, SCREEN_EITHER, inbox, "Inbox", 36},
    {draw_mail_message_page, SCREEN_EITHER, inbox, "Inbox", 36},
    {draw_mail_from, SCREEN_EVENT, letter_again, "Letter"},
    {draw_news_page, SCREEN_EITHER, news, "News", 27},
    {draw_news_flash_page, SCREEN_EVENT, news_flash_page, "News flash"},
    {0},
};
