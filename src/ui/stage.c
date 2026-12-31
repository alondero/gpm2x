/* See stage.h. The window itself belongs to src/platform/view.c, which calls the functions in the table at the end. */
#include <stdio.h>
#include <string.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "../platform/card.h"
#include "../platform/options.h"
#include "../platform/options_page.h"
#include "../platform/view.h"
#include "art.h"
#include "game.h"
#include "screens/settings_screen.h"
#include "stage.h"

#define FRAME_TIMER 0x7001 /* the timers of the game have small numbers */
#define FRAME_TIME 15
#define NONE 9999

#define EVENT_ARRIVE 1
#define EVENT_RELEASE 4
#define EVENT_PRESS 5

extern int active_control, page_event, page_flags, mouse_x, mouse_y;
extern int panel_control, panel_event, panel_flags, page_draw, page_handler, panel_draw, panel_handler;
extern int panel_x, panel_y, panel_width, panel_height;
extern int main_window, movie, movie_loops;
extern unsigned int panel_control_count;
extern unsigned char game_is_starting;
extern char page_text[], panel_text[];
int get_input_is_held(void);
int stop_page_key_timers(void);
void activate_window(int window);
void draw_developer_page(), draw_track_edit_page(), draw_grid_editor_page();

static const struct screen *const lists[] = {start_screens, home_screens, people_screens, driver_screens, talk_screens,
                                             money_screens, car_screens, factory_screens, testing_screens, race_screens, result_screens,
                                             history_screens, weekend_screens, office_screens, sponsor_screens, supplier_screens, mail_screens,
                                             livery_screens};

static struct request {
    enum { NOTHING, PRESS, CALL, TEXT } kind;
    int control;
    int x, y;
    int arrives;              /* the mouse comes to the control before it is pressed */
    void (*function)(int);
    int value;
    char text[50];
} wishes[80]; /* enough to go through the letters of the inbox */
static int wish_count; /* before the one that the next request is written to */
#define wish wishes[wish_count]

static int has_wish(void)
{
    return wish_count > 0 || wish.kind != NOTHING;
}

static ui_screen *own_window;
static int is_dirty = 1, is_painting, has_timer;
static unsigned int painted_at, seen_state;
static int seen_page, seen_panel;
static unsigned int pages_seen;

/* Where the picture of the game is, in pixels of the window; empty when it is not shown. */
static RECT game_place, game_part;
static void (*show_game)(const RECT *whole, const RECT *part);

int stage_is_on(void)
{
    return option(OPTION_MODERN_UI) != 0;
}

/* The page of the main window, which the game puts aside while one of the race windows is active. */
static int is_main_active(void)
{
    return current_window == 0;
}

static int shown_page(void)
{
    return is_main_active() ? page_draw : windows[0].page_draw;
}

static int has_panel(void)
{
    return is_main_active() ? ui_mode == 10 : windows[0].ui_mode == 10;
}

static const struct control *controls(int *count)
{
    if (has_panel()) {
        *count = (int)panel_control_count;
        return panel_controls;
    }
    *count = is_main_active() ? (int)control_count : windows[0].control_count;
    return is_main_active() ? page_controls : windows[0].controls;
}

static const struct screen *find_screen(int page, int is_panel)
{
    int list;
    const struct screen *screen;

    for (list = 0; list < (int)(sizeof(lists) / sizeof(lists[0])); list++) {
        for (screen = lists[list]; screen->game_page != NULL; screen++) {
            if ((int)screen->game_page == page && (screen->kind == SCREEN_PANEL) == is_panel) {
                return screen;
            }
        }
    }
    return NULL;
}

const struct screen *stage_screen(void)
{
    return find_screen(shown_page(), 0);
}

/* A movie that is not part of a page or of a panel with a screen, and the menu of the game, which the player cannot open here, need the picture. */
static int shows_only_game(void)
{
    return (movie != 0 && movie_loops == 0 && !(has_panel() && find_screen(panel_draw, 1) != NULL)) || ui_mode == 2;
}

/* What a screen asks for ------------------------------------------------------------------------------------------- */

int stage_control(int value)
{
    int count, i;
    const struct control *all = controls(&count);

    for (i = has_panel() ? 0 : 1; i < count; i++) {
        if (all[i].value == value) {
            return i;
        }
    }
    return -1;
}

int stage_can(int control)
{
    int count;
    const struct control *all = controls(&count);

    return control >= 0 && control < count && (all[control].flags & 1) == 0;
}

int stage_can_value(int value)
{
    return stage_can(stage_control(value));
}

const char *stage_field(int control)
{
    return (has_panel() ? panel_text : is_main_active() ? page_text : &windows[0].text[0][0]) + control * 50;
}

void stage_press_point(int control, int x, int y)
{
    if (wish_count > 0 || stage_can(control)) {
        wish.kind = PRESS;
        wish.arrives = 0;
        wish.control = control;
        wish.x = x;
        wish.y = y;
    }
}

void stage_press_at(int control, float part)
{
    int count;
    const struct control *all = controls(&count);

    if (wish_count > 0 || stage_can(control)) {
        stage_press_point(control, all[control].left + (int)((all[control].right - all[control].left) * part + 0.5f),
                          (all[control].top + all[control].bottom) / 2);
    }
}

void stage_press(int control)
{
    stage_press_at(control, 0.5f);
}

void stage_point_and_press(int control)
{
    if (stage_can(control)) {
        stage_press(control);
        wish.arrives = 1;
    }
}

void stage_then(void)
{
    if (wish.kind != NOTHING && wish_count + 1 < (int)(sizeof(wishes) / sizeof(wishes[0]))) {
        wish_count++;
        wish.kind = NOTHING;
    }
}

void stage_press_value(int value)
{
    stage_press(stage_control(value));
}

void stage_call(void (*function)(int), int value)
{
    wish.kind = CALL;
    wish.function = function;
    wish.value = value;
}

void stage_text(int control, const char *text)
{
    wish.kind = TEXT;
    wish.control = control;
    snprintf(wish.text, sizeof(wish.text), "%s", text);
}

/* A place before the request that is made in the ordinary way, which moves on by one. */
static struct request *next_in_queue(int kind, int control)
{
    struct request *next = &wishes[wish_count];

    if (wish_count + 1 < (int)(sizeof(wishes) / sizeof(wishes[0]))) {
        wishes[wish_count + 1] = *next;
        wish_count++;
    }
    memset(next, 0, sizeof(*next));
    next->kind = kind;
    next->control = control;
    return next;
}

void stage_queue_press(int control)
{
    next_in_queue(PRESS, control)->x = -1;
}

void stage_queue_text(int control, const char *text)
{
    struct request *next = next_in_queue(TEXT, control);

    snprintf(next->text, sizeof(next->text), "%s", text);
}

unsigned int stage_visit(void)
{
    return pages_seen;
}

void stage_show(ui_screen *screen)
{
    own_window = screen;
    is_dirty = 1;
}

/* What page_mouse_down and page_mouse_up do between them, without the place of the mouse. */
static void press_control(int control, int x, int y, int arrives)
{
    int is_panel, type;
    const struct control *pressed;
    void (*handler)(void);

    if (!is_main_active()) {
        activate_window(0);
    }
    is_panel = ui_mode == 10;
    if (!stage_can(control) || (!is_panel && ui_mode != 11) || get_input_is_held()) {
        return;
    }
    pressed = is_panel ? &panel_controls[control] : &page_controls[control];
    if (x < 0) { /* from the queue */
        x = (pressed->left + pressed->right) / 2;
        y = (pressed->top + pressed->bottom) / 2;
    }
    handler = (void (*)(void))(is_panel ? panel_handler : page_handler);
    type = pressed->type;
    if (type == 3) {
        return; /* a text field: stage_text */
    }
    mouse_x = x;
    mouse_y = y;
    *(is_panel ? &panel_control : &active_control) = control;
    if (arrives) {
        *(is_panel ? &panel_event : &page_event) = EVENT_ARRIVE;
        handler();
    }
    if (type == 9 || type == 10) {
        *(is_panel ? &panel_event : &page_event) = EVENT_PRESS;
        *(is_panel ? &panel_flags : &page_flags) |= 1;
        handler();
        *(is_panel ? &panel_flags : &page_flags) &= ~1;
    } else {
        if (type != 4 && type != 0xb && type != 8 && type != 0x10) {
            *(is_panel ? &panel_event : &page_event) = EVENT_RELEASE;
        }
        handler();
    }
    stop_page_key_timers();
    panel_control = active_control = NONE;
    page_flags &= ~2;
    panel_flags &= ~2;
}

/* What finish_text_field does. */
static void type_text(int control, const char *text)
{
    int is_panel = ui_mode == 10;

    if (!is_main_active() || !stage_can(control) || (!is_panel && ui_mode != 11) || text[0] == 0) {
        return;
    }
    snprintf((is_panel ? panel_text : page_text) + control * 50, 50, "%s", text);
    *(is_panel ? &panel_control : &active_control) = control;
    ((void (*)(void))(is_panel ? panel_handler : page_handler))();
    panel_control = active_control = NONE;
}

void stage_press_now(int control, int x, int y)
{
    press_control(control, x, y, 0);
}

void stage_type_now(int control, const char *text)
{
    type_text(control, text);
}

static void do_wish(void)
{
    struct request all[sizeof(wishes) / sizeof(wishes[0])];
    int i, count = wish_count + 1;

    if (!has_wish()) {
        return;
    }
    memcpy(all, wishes, sizeof(all)); /* a message box of the game can lead back to here */
    memset(wishes, 0, sizeof(wishes));
    wish_count = 0;
    for (i = 0; i < count; i++) {
        if (all[i].kind == PRESS) {
            press_control(all[i].control, all[i].x, all[i].y, all[i].arrives);
        } else if (all[i].kind == CALL) {
            all[i].function(all[i].value);
        } else if (all[i].kind == TEXT) {
            type_text(all[i].control, all[i].text);
        }
    }
    is_dirty = 1;
}

void stage_do_wishes(void)
{
    do_wish();
}

/* The picture ------------------------------------------------------------------------------------------------------ */

static RECT in_pixels(struct area area)
{
    float scale = canvas_scale();
    RECT rect;

    SetRect(&rect, (int)(area.x * scale + 0.5f), (int)(area.y * scale + 0.5f), (int)((area.x + area.w) * scale + 0.5f),
            (int)((area.y + area.h) * scale + 0.5f));
    return rect;
}

void stage_game_picture(struct area area, struct area part)
{
    float scale;
    struct area shown;

    if (area.w <= 0 || area.h <= 0 || part.w <= 0 || part.h <= 0) {
        return;
    }
    scale = min(area.w / part.w, area.h / part.h);
    shown = centred(area, part.w * scale, part.h * scale);
    game_part = in_pixels(shown);
    game_place = in_pixels(area_of(shown.x - part.x * scale, shown.y - part.y * scale, 640 * scale, 460 * scale));
    if (canvas_is_drawing() && show_game != NULL) {
        show_game(&game_place, &game_part);
    }
}

static void game_panel(void)
{
    struct area part = area_of((float)panel_x, (float)panel_y, (float)panel_width + 1, (float)panel_height + 1);
    float scale = min(1.7f, min((ui.width - 80) / part.w, (ui.height - 80) / part.h));
    struct area card = centred(area_of(0, 0, ui.width, ui.height), part.w * scale, part.h * scale);

    fill(area_of(0, 0, ui.width, ui.height), 0xB0060709);
    shadow(card, 6, 40, 0.6f);
    stage_game_picture(card, part);
}

/* Between two races the game shows one page after the other, and some of them are also places of the navigation. */
static int is_event(const struct screen *screen)
{
    return screen->kind == SCREEN_EVENT || (screen->kind == SCREEN_EITHER && !page_has_icon_bar) || page_context == 10 || page_context == 11;
}

static void page(const struct screen *screen)
{
    struct area area = area_of(0, 0, ui.width, ui.height);

    fill(area, theme.back);
    if (screen != NULL && screen->kind != SCREEN_WHOLE) {
        area = is_event(screen) ? shell_event_frame(screen) : shell_frame(screen);
        screen->draw(area);
    } else if (screen != NULL) {
        screen->draw(area);
    } else if (page_has_icon_bar) {
        area = shell_frame(NULL);
        stage_game_picture(area, area_of(0, 20, 640, 440));
    } else {
        stage_game_picture(area, area_of(0, 0, 640, 460));
    }
}

static void whole(void)
{
    const struct screen *panel = has_panel() ? find_screen(panel_draw, 1) : NULL;

    SetRectEmpty(&game_place);
    SetRectEmpty(&game_part);
    if (shows_only_game() || shown_page() == 0) {
        fill(area_of(0, 0, ui.width, ui.height), 0xFF000000);
        stage_game_picture(area_of(0, 0, ui.width, ui.height), area_of(0, 0, 640, 460));
        return;
    }
    if (!ui.is_input || (!has_panel() && own_window == NULL)) {
        page(stage_screen());
    }
    if (has_panel() && (!ui.is_input || own_window == NULL)) {
        if (panel != NULL) {
            panel->draw(area_of(0, 0, ui.width, ui.height));
        } else {
            game_panel();
        }
    }
    if (own_window != NULL) {
        if (ui_key(VK_ESCAPE)) {
            own_window = NULL;
        } else {
            own_window();
        }
    }
}

/* From view.c ----------------------------------------------------------------------------------------------------- */

static void look_for_changes(void)
{
    if (shown_page() != seen_page || (has_panel() ? panel_draw : 0) != seen_panel) {
        if (shown_page() != seen_page) {
            own_window = NULL;
        }
        seen_page = shown_page();
        seen_panel = has_panel() ? panel_draw : 0;
        pages_seen++;
        ui_forget();
        is_dirty = 1;
    }
}

static void begin(void)
{
    RECT client;
    HWND window = view_main_window();

    GetClientRect(window, &client);
    ui.now = GetTickCount();
    ui_resize(client.right, client.bottom, (float)option(OPTION_UI_SCALE));
    if (player_team >= 0 && player_team < PLAYED_TEAMS && race_index >= 0) {
        theme_set_accent(team_colour(player_team));
        card_set_accent(theme.accent, theme.on_accent);
    }
    look_for_changes();
}

static void paint(unsigned int *pixels, int width, int height, void (*show)(const RECT *whole, const RECT *part))
{
    if (!has_timer) {
        has_timer = SetTimer(view_main_window(), FRAME_TIMER, FRAME_TIME, NULL) != 0;
    }
    is_painting = 1;
    begin();
    is_dirty = 0;
    show_game = show;
    ui_draw(pixels, width, height, whole);
    show_game = NULL;
    painted_at = GetTickCount();
    is_painting = 0;
}

/* The game has drawn. A page that is shown as it is can be in the middle of something that keeps the program busy. */
static void touched(void)
{
    is_dirty = 1;
    if (!is_painting && !IsRectEmpty(&game_part) && GetTickCount() - painted_at > 30) {
        InvalidateRect(view_main_window(), NULL, FALSE);
        UpdateWindow(view_main_window());
    }
}

static int message(UINT message, WPARAM wparam, LPARAM lparam)
{
    POINT mouse = {(short)LOWORD(lparam), (short)HIWORD(lparam)};
    int was_held = ui_is_held(), is_used;

    if (is_painting) {
        return 0;
    }
    switch (message) {
    case WM_TIMER:
        if (wparam != FRAME_TIMER) {
            return 0;
        }
        begin();
        ui_tick(whole);
        do_wish();
        if (ui_state() != seen_state) {
            seen_state = ui_state();
            is_dirty = 1;
        }
        if (is_dirty || ui.wants_frame || (session_type != 0 && (race_flags & 0x100) != 0)) {
            InvalidateRect(view_main_window(), NULL, FALSE);
        }
        return 1;
    case WM_MOUSEMOVE:
        begin();
        ui_mouse_move(mouse.x, mouse.y, whole);
        do_wish();
        return was_held || !PtInRect(&game_part, mouse);
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        begin();
        ui_mouse_move(mouse.x, mouse.y, whole);
        if (!ui_over_button() && PtInRect(&game_part, mouse)) {
            return 0;
        }
        SetCapture(view_main_window());
        ui_mouse_down(whole);
        is_dirty = 1;
        do_wish();
        return 1;
    case WM_LBUTTONUP:
        if (!was_held) {
            return IsRectEmpty(&game_part);
        }
        begin();
        ReleaseCapture();
        ui_mouse_up(whole);
        is_dirty = 1;
        do_wish();
        return 1;
    case WM_RBUTTONDOWN:
    case WM_RBUTTONUP:
        return !PtInRect(&game_part, mouse);
    case WM_MOUSEWHEEL:
        begin();
        ui_mouse_wheel((short)HIWORD(wparam) / 120.0f, whole);
        is_dirty = 1;
        return 1;
    case WM_KEYDOWN:
        if (ui_mode == 12) {
            return 0; /* the game's own text field */
        }
        begin();
        is_used = ui_key_down((int)wparam, GetKeyState(VK_SHIFT) < 0, whole) || own_window != NULL;
        is_used |= has_wish();
        is_dirty = 1;
        do_wish();
        return is_used;
    case WM_CHAR:
        begin();
        ui_letter((int)wparam, whole);
        is_dirty = 1;
        do_wish();
        return 1;
    case WM_SIZE:
        is_dirty = 1;
        InvalidateRect(view_main_window(), NULL, FALSE);
        return 0;
    }
    return 0;
}

static const struct view_stage view_stage = {stage_is_on, paint, message, touched};

void stage_start(void)
{
    DWORD count;
    int i;

    view_set_stage(&view_stage);
    options_window = show_settings_window;
    for (i = 0; i < UI_FONT_FILES; i++) { /* for messages and dialogs, which GDI draws */
        AddFontMemResourceEx((void *)ui_font_files[i].bytes, (DWORD)ui_font_files[i].size, NULL, &count);
    }
    card_set_fonts("Barlow", "Barlow SemiBold");
}
