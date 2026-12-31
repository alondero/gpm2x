/* What is around a page: the navigation on the left, the title with the next race and the money above it, and the menu
 * that keeps the save games. Going somewhere is icon_bar_choice, as when an icon of the original was clicked. */
#include <string.h>

#include "art.h"
#include "game.h"
#include "stage.h"

#define RAIL 212
#define HEAD 76

void show_main_page(void);
void ask_to_save_or_load(int mode);
void load_saved_game(char *name);
void ask_to_restart(void);
void ask_to_leave_race(void);
void show_customise_game_panel(void);
int next_player_team(void);
int count_human_teams(void);
void start_time_limit(void);
void show_options_page(void *owner);
extern int main_window, active_control, page_handler;

/* A place has pages beside each other, as tabs. The number is what icon_bar_choice takes; -1 is the first page. */
struct place {
    const char *name;
    enum ui_icon icon;
    int group;
    int pages[7];
};

static const struct place places[] = {
    {"Headquarters", ICON_LAYOUT_DASHBOARD, 0, {-1}},
    {"Inbox", ICON_MAIL, 0, {36, 27}},
    {"Calendar", ICON_CALENDAR, 0, {35, 34}},
    {"Drivers", ICON_USER_ROUND, 1, {12, 13}},
    {"Staff", ICON_USERS, 1, {33, 8, 9, 10, 11}},
    {"Car", ICON_CAR, 1, {4, 1, 2, 3, 5}},
    {"Factory", ICON_FACTORY, 1, {20, 21, 7, 6, 22, 28}},
    {"Sponsors", ICON_HANDSHAKE, 2, {23, 24, 25, 26}},
    {"Suppliers", ICON_PACKAGE, 2, {37, 38, 39, 40, 41}},
    {"Finance", ICON_LANDMARK, 2, {30, 29, 31}},
    {"Standings", ICON_TROPHY, 3, {14, 15, 16, 18, 19, 17}},
};
#define PLACES ((int)(sizeof(places) / sizeof(places[0])))

static const char *page_name(int icon)
{
    static const char *const names[] = {
        "", "Internals", "Bodywork", "Driver aids", "Set-up", "Seat & car", "Facilities", "Manufacturing",
        "Design", "Engineering", "Mechanics", "Commercial", "Race drivers", "Injured",
        "Drivers", "Constructors", "Points by race", "Career history", "Last race", "Past winners",
        "Research", "New chassis", "Acquire technology", "Sponsor hunt", "Contracts", "Car space", "Merchandise",
        "News", "Testing", "Bank loan", "Profit & loss", "Insurance", "Race", "Overview", "Rules", "Season", "Messages",
        "Engine", "Tyres", "Spare parts", "Fuel", "Security"};

    return icon > 0 && icon < (int)(sizeof(names) / sizeof(names[0])) ? names[icon] : "";
}

static int opened; /* the last page the player went to from here */

/* Pages that share a function for drawing are told apart by what else the game remembers. */
static int page_now(const struct screen *screen)
{
    int icon = screen != NULL ? screen->icon : 0;

    if (icon == 8) {
        return staff_kind >= 4 && staff_kind <= 7 ? staff_kind + 4 : 8;
    }
    return icon != 0 ? icon : opened;
}

/* Some pages tidy up when they are left: the insurance writes a letter, the sponsors move their offers. An icon of the
 * icon bar makes them do it, so one stands in for the place that the player goes to. */
#define NO_PLACE 43 /* a number that icon_bar_choice does nothing for */

static int leave_page(int icon)
{
    int i, kept;

    if (current_window != 0 || ui_mode != 11 || !page_has_icon_bar) {
        return 0;
    }
    for (i = (int)control_count - 1; i > 0 && page_controls[i].value <= 200; i--) {
    }
    if (i <= 0) {
        return 0;
    }
    kept = page_controls[i].value;
    page_controls[i].value = 100 + icon;
    active_control = i;
    ((void (*)(void))page_handler)();
    if (icon == NO_PLACE) {
        page_controls[i].value = kept;
        active_control = 9999;
    }
    return 1;
}

static void go_home(int unused)
{
    (void)unused;
    opened = -1;
    leave_page(NO_PLACE);
    show_main_page();
}

static void go_to(int icon)
{
    opened = icon;
    if (page_context == -1) {
        page_context = 0; /* the career history leaves it so, and the standings would start a race with it */
    }
    if (!leave_page(icon)) {
        icon_bar_choice(icon);
    }
}

static void go(int icon)
{
    stage_call(icon < 0 ? go_home : go_to, icon);
}

static const struct place *place_of(int icon)
{
    int i, k;

    for (i = 0; i < PLACES; i++) {
        for (k = 0; k < 7 && places[i].pages[k] != 0; k++) {
            if (places[i].pages[k] == icon) {
                return &places[i];
            }
        }
    }
    return NULL;
}

/* The menu --------------------------------------------------------------------------------------------------------- */

static void menu_choice(int choice)
{
    switch (choice) {
    case 0: ask_to_save_or_load(4); break;
    case 1: ask_to_save_or_load(1); break;
    case 2: load_saved_game(0); break;
    case 3: show_options_page((void *)main_window); break;
    case 4: ask_to_restart(); break;
    case 5: ask_to_leave_race(); break;
    }
}

void shell_game_menu(void)
{
    static const struct {
        const char *label;
        enum ui_icon icon;
        enum button_kind kind;
    } lines[] = {{"Save game", ICON_SAVE, BUTTON_MAIN}, {"Save as\x85", ICON_COPY, BUTTON_PLAIN},
                 {"Load game\x85", ICON_FOLDER_OPEN, BUTTON_PLAIN}, {"Options", ICON_SETTINGS, BUTTON_PLAIN},
                 {"Main menu", ICON_HOUSE, BUTTON_PLAIN}, {"Quit", ICON_LOG_OUT, BUTTON_DANGER}};
    struct area inside = ui_modal(380, 450, "Game menu");
    int i;

    for (i = 0; i < 6; i++) {
        if (ui_button(row_of(inside, i, 46, 8), lines[i].kind, lines[i].icon, lines[i].label)) {
            stage_show(NULL);
            stage_call(menu_choice, i);
        }
    }
    if (ui_button(cut_bottom(&inside, 38), BUTTON_QUIET, ICON_NONE, "Back")) {
        stage_show(NULL);
    }
}

/* Around a page ---------------------------------------------------------------------------------------------------- */

static void next_team(int unused)
{
    (void)unused;
    next_player_team();
    start_time_limit();
    show_main_page();
}

static void rail(struct area area, int now)
{
    const struct place *here = now == 0 ? NULL : place_of(now);
    struct area head, foot, line;
    int i, group = 0;

    fill(area, blend(theme.back, 0xFF000000, 0.25f));
    fill(area_of(area.x + area.w - 1, area.y, 1, area.h), fade(theme.line, 0.6f));
    head = cut_top(&area, 88);
    fill(area_of(head.x, head.y + 20, 4, 48), theme.accent);
    head = inset(head, 20, 20);
    draw_logo(player_team, cut_left(&head, 48));
    cut_left(&head, 12);
    head.w += 12;
    text_in(cut_top(&head, 26), FONT_NARROW_BOLD, 20, theme.text, ALIGN_LEFT, team_text(player_team));
    text_in(cut_top(&head, 18), FONT_BODY, 13, theme.soft, ALIGN_LEFT, manager_text(player_team));
    foot = inset(cut_bottom(&area, 64), 12, 12);
    area = inset(area, 12, 0);
    for (i = 0; i < PLACES; i++) {
        int is_here = here == &places[i];

        if (places[i].group != group) {
            group = places[i].group;
            line = cut_top(&area, 17);
            fill(area_of(line.x + 8, line.y + 8, line.w - 16, 1), fade(theme.line, 0.7f));
        }
        line = cut_top(&area, 40);
        if (ui_press(line) && (!is_here || now != places[i].pages[0])) {
            go(places[i].pages[0]);
        }
        if (is_here) {
            fill_round(line, 6, theme.raised);
            fill_round(area_of(line.x, line.y + 10, 3, 20), 1.5f, theme.accent);
        } else if (ui_is_hot() || ui_has_focus()) {
            fill_round(line, 6, fade(theme.raised, 0.6f));
        }
        draw_icon_in(places[i].icon, cut_left(&line, 44), 19, is_here ? theme.accent : theme.soft);
        text_in(line, FONT_BODY_MEDIUM, 15, is_here || ui_is_hot() ? theme.text : theme.soft, ALIGN_LEFT, places[i].name);
        if (places[i].pages[0] == 36 && mail_count[player_team] > 0) {
            struct area count = centred(cut_right(&line, 44), 26, 20);

            fill_round(count, 10, theme.accent);
            number_in(count, FONT_BODY_BOLD, 12, theme.on_accent, ALIGN_CENTRE, grouped(mail_count[player_team]));
        }
    }
    if (ui_button(foot, BUTTON_QUIET, ICON_MENU, "Game menu") || ui_key(0x1B)) {
        stage_show(shell_game_menu);
    }
}

/* The first page that is left before the race can start: ready_to_race asks for the same four. */
static int missing_supplier(void)
{
    const struct team *team = &teams[player_team];

    return team->engine_seasons == 4 ? 37 : team->tyre_supplier == 5 ? 38 : team->parts_supplier == 5 ? 39
           : team->fuel_supplier == 5 ? 40 : 0;
}

struct area shell_frame(const struct screen *screen)
{
    struct area area = area_of(0, 0, ui.width, ui.height), head, part;
    int now = page_now(screen), i, count;
    const struct place *here;

    if (screen != NULL && screen->icon == -1) {
        now = opened = -1;
    }
    here = place_of(now);
    rail(cut_left(&area, RAIL), now);
    head = inset(cut_top(&area, HEAD), 32, 0);

    part = centred(cut_right(&head, 168), 168, 44);
    if (missing_supplier() != 0) {
        if (ui_button(part, BUTTON_PLAIN, ICON_TRIANGLE_ALERT, "Sign suppliers")) {
            go(missing_supplier());
        }
        ui_tip(form("No contract for %s yet. The race cannot start without it.",
                    missing_supplier() == 37 ? "engines" : missing_supplier() == 38 ? "tyres"
                    : missing_supplier() == 39 ? "spare parts" : "fuel"));
    } else if (ui_button(part, BUTTON_MAIN, ICON_FLAG, "Go to race")) {
        go(32);
    }
    cut_right(&head, 28);
    part = centred(cut_right(&head, 132), 132, 40);
    ui_label(cut_top(&part, 17), "Balance");
    number_in(part, FONT_NARROW_BOLD, 20, (int)teams[player_team].cash < 0 ? theme.bad : theme.text, ALIGN_LEFT,
              money((int)teams[player_team].cash));
    cut_right(&head, 24);
    part = centred(cut_right(&head, 190), 190, 40);
    draw_flag_of(current_track.country, part.x, part.y + 7, 26);
    cut_left(&part, 50);
    ui_label(cut_top(&part, 17), form("Round %d of %d", race_index + 1, rules.races_in_season));
    text_in(part, FONT_NARROW_BOLD, 20, theme.text, ALIGN_LEFT, trimmed(current_track.name));
    cut_right(&head, 24);
    if (count_human_teams() > 1) {
        if (ui_icon_button(centred(cut_right(&head, 40), 40, 40), ICON_USERS, "Next player")) {
            stage_call(next_team, 0);
        }
        cut_right(&head, 16);
    }
    text_in(head, FONT_DISPLAY, 34, theme.text, ALIGN_LEFT,
            here != NULL ? here->name : screen != NULL && screen->title ? screen->title : "");

    for (count = 0; here != NULL && count < 7 && here->pages[count] != 0; count++) {
    }
    if (count > 1) {
        const char *labels[7];
        int chosen = -1, clicked;

        for (i = 0; i < count; i++) {
            labels[i] = page_name(here->pages[i]);
            chosen = here->pages[i] == now ? i : chosen;
        }
        clicked = ui_tabs(inset(cut_top(&area, 38), 32, 0), labels, count, chosen);
        if (clicked >= 0 && clicked != chosen) {
            go(here->pages[clicked]);
        }
        cut_top(&area, 20);
    }
    area = inset(area, 32, 0);
    cut_bottom(&area, 28);
    return area;
}

struct area shell_event_frame(const struct screen *screen)
{
    struct area area = area_of(0, 0, ui.width, ui.height), head;

    draw_image(art_mood("main10.pcx"), area, 0, 0.28f);
    head = inset(cut_top(&area, 84), 40, 0);
    fill(area_of(head.x, 30, 4, 32), theme.accent);
    cut_left(&head, 18);
    cut_top(&head, 8);
    text_in(head, FONT_DISPLAY, 36, theme.text, ALIGN_LEFT, screen->title ? screen->title : "");
    area = inset(area, 40, 0);
    cut_bottom(&area, 32);
    return area;
}

void shell_continue(struct area *area, int control)
{
    struct area foot = cut_bottom(area, 46);

    cut_bottom(area, 20);
    if (ui_button_if(stage_can(control), cut_right(&foot, 220), BUTTON_MAIN, ICON_CHEVRON_RIGHT, "Continue") || ui_key(0x0D)) {
        stage_press(control);
    }
}
