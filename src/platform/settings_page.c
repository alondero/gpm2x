/* The options as a page of the game: a switch for what is on or off, and arrows to go through the choices of the rest.
 * The table is in options.c. The page of Windows that it replaces is still in options_page.c, for modern_messages=0.
 */
#include <stdio.h>
#include <string.h>

#include "audio.h"
#include "card.h"
#include "options.h"
#include "options_page.h"
#include "view.h"

#define WIDTH 600 /* in the size of the original, like all measures here */
#define ROW 20
#define TOP 40
#define CONTROL 104
#define COLUMNS 2

struct place {
    int column;
    RECT row, control; /* in the window */
};

static struct place places[OPTION_COUNT];
static RECT close_button;
static struct picture picture;
static int focus, hover, is_open; /* an option; OPTION_COUNT is the button that closes; hover may be -1 */

static int is_switch(enum option which)
{
    const struct option_choice *choices = option_choices(which);

    return strcmp(choices[0].label, "Off") == 0 && choices[1].label != NULL && choices[2].label == NULL;
}

static const struct option_choice *current_choice(enum option which)
{
    const struct option_choice *choice;

    for (choice = option_choices(which); choice->label != NULL; choice++) {
        if (choice->value == chosen_option(which)) {
            return choice;
        }
    }
    return NULL; /* a number that the player wrote into gpm2x.ini */
}

/* The next value in this direction; a switch has only one other. */
int settings_next_value(enum option which, int step)
{
    const struct option_choice *choices = option_choices(which), *now = current_choice(which);
    int count, place;

    for (count = 0; choices[count].label != NULL; count++) {
    }
    if (now == NULL) {
        return choices[step > 0 ? 0 : count - 1].value;
    }
    place = (int)(now - choices) + step;
    if (is_switch(which)) {
        return choices[(place + count) % count].value;
    }
    return choices[place < 0 ? 0 : place >= count ? count - 1 : place].value;
}

static void draw_switch(const RECT *control, int is_on, int percent)
{
    RECT track = *control, knob;
    int height = card_scaled(12, percent);

    track.left = track.right - card_scaled(26, percent);
    track.top += (track.bottom - track.top - height) / 2;
    track.bottom = track.top + height;
    card_fill_framed(&picture, &track, height / 2.0, max(1, percent / 100), is_on ? GOLD : FIELD_COLOUR, is_on ? GOLD : GREY);
    knob = track;
    InflateRect(&knob, -card_scaled(2, percent), -card_scaled(2, percent));
    if (is_on) {
        knob.left = knob.right - (knob.bottom - knob.top);
    } else {
        knob.right = knob.left + knob.bottom - knob.top;
    }
    card_fill_round(&picture, &knob, (knob.bottom - knob.top) / 2.0, 0, is_on ? DARK : GREY, 256);
}

static void draw_option(enum option which, int percent)
{
    const struct option_choice *choices = option_choices(which), *choice = current_choice(which);
    const struct place *place = &places[which];
    RECT area = place->row;
    char text[80];

    if (focus == which || hover == which) {
        card_fill_framed(&picture, &area, card_scaled(3, percent), max(1, percent / 100), BUTTON_COLOUR,
                         focus == which ? GOLD : BUTTON_COLOUR);
    }
    area.left += card_scaled(6, percent);
    area.right = is_switch(which) ? place->control.right - card_scaled(30, percent) : place->control.left;
    snprintf(text, sizeof(text), "%s%s", option_label(which), option_needs_restart(which) ? " *" : "");
    card_draw_line(picture.dc, text, &area, card_scaled(12, percent), FW_NORMAL, WHITE, DT_LEFT);
    if (is_switch(which)) {
        draw_switch(&place->control, chosen_option(which), percent);
        return;
    }
    snprintf(text, sizeof(text), "%d", chosen_option(which));
    area = place->control;
    card_draw_line(picture.dc, "\x8B", &area, card_scaled(15, percent), FW_BOLD, choice == choices ? EDGE_COLOUR : GOLD, DT_LEFT);
    card_draw_line(picture.dc, "\x9B", &area, card_scaled(15, percent), FW_BOLD,
                   choice != NULL && choice[1].label == NULL ? EDGE_COLOUR : GOLD, DT_RIGHT);
    InflateRect(&area, -card_scaled(10, percent), 0);
    card_draw_line(picture.dc, choice != NULL ? choice->label : text, &area, card_scaled(12, percent), FW_NORMAL, WHITE, DT_CENTER);
}

/* The options of the display on the left, the others on the right, each section below its name. */
static int lay_out(int percent, int is_drawn)
{
    static const struct { const char *section, *title; int column; } sections[] = {
        {"display", "Display", 0}, {"gpm2x", "1996", 1}, {"game", "Game", 1}, {"sound", "Sound", 1}, {"network", "Network", 1}};
    int y[COLUMNS] = {TOP, TOP}, i, s, inner = (WIDTH - 3 * 16) / COLUMNS;

    for (s = 0; s < (int)(sizeof(sections) / sizeof(sections[0])); s++) {
        int column = sections[s].column, x = 16 + column * (inner + 16);
        RECT title;

        SetRect(&title, card_scaled(x + 6, percent), card_scaled(y[column], percent), card_scaled(x + inner, percent),
                card_scaled(y[column] + ROW, percent));
        if (is_drawn) {
            card_draw_line(picture.dc, sections[s].title, &title, card_scaled(12, percent), FW_BOLD, TITLE_COLOUR, DT_LEFT);
        }
        y[column] += ROW;
        for (i = 0; i < OPTION_COUNT; i++) {
            if (strcmp(option_section(i), sections[s].section) != 0) {
                continue;
            }
            places[i].column = column;
            SetRect(&places[i].row, card_scaled(x, percent), card_scaled(y[column], percent), card_scaled(x + inner, percent),
                    card_scaled(y[column] + ROW - 1, percent));
            places[i].control = places[i].row;
            places[i].control.right -= card_scaled(6, percent);
            places[i].control.left = places[i].control.right - card_scaled(CONTROL, percent);
            y[column] += ROW;
            if (is_drawn) {
                draw_option(i, percent);
            }
        }
    }
    return max(y[0], y[1]) + 40;
}

/* Draws the page anew in the size that the game's window has now. */
static void refresh(HWND page)
{
    int percent = card_percent(), height, width;
    HWND game = view_main_window();
    RECT area, around;

    GetClientRect(game, &around);
    MapWindowPoints(game, NULL, (POINT *)&around, 2);
    height = lay_out(100, 0);
    while (percent > 60 && (card_scaled(WIDTH, percent) > around.right - around.left
                            || card_scaled(height, percent) > around.bottom - around.top)) {
        percent -= 5;
    }
    width = card_scaled(WIDTH, percent);
    height = card_scaled(height, percent);
    if (picture.width != width || picture.height != height) {
        card_free_picture(&picture);
        if (!card_make_picture(&picture, width, height)) {
            return;
        }
    }
    SetRect(&area, 0, 0, width, height);
    card_fill_framed(&picture, &area, 0, max(1, percent / 100), CARD_COLOUR, EDGE_COLOUR);
    SetRect(&area, card_scaled(22, percent), card_scaled(8, percent), width, card_scaled(TOP - 4, percent));
    card_draw_line(picture.dc, "Options", &area, card_scaled(18, percent), FW_BOLD, TITLE_COLOUR, DT_LEFT);
    lay_out(percent, 1);
    SetRect(&close_button, width - card_scaled(100, percent), height - card_scaled(33, percent), width - card_scaled(16, percent),
            height - card_scaled(10, percent));
    area = close_button;
    area.right = area.left;
    area.left = card_scaled(22, percent);
    card_draw_line(picture.dc, "* counts from the next start", &area, card_scaled(11, percent), FW_NORMAL, GREY, DT_LEFT);
    area = close_button;
    if (focus == OPTION_COUNT) {
        InflateRect(&area, card_scaled(3, percent), card_scaled(3, percent));
        card_fill_framed(&picture, &area, card_scaled(6, percent), max(1, percent / 100), CARD_COLOUR, WHITE);
    }
    card_fill_framed(&picture, &close_button, card_scaled(4, percent), 1, hover == OPTION_COUNT ? WHITE : GOLD, GOLD);
    card_draw_line(picture.dc, "Close", &close_button, card_scaled(13, percent), FW_SEMIBOLD, DARK, DT_CENTER);
    GdiFlush();
    SetWindowPos(page, HWND_TOP, (around.left + around.right - width) / 2, max(0, (around.top + around.bottom - height) / 2), width,
                 height, SWP_NOACTIVATE);
    InvalidateRect(page, NULL, FALSE);
}

static void change(HWND page, enum option which, int step)
{
    int value = settings_next_value(which, step);

    if (value == chosen_option(which)) {
        return;
    }
    set_option(which, value);
    if (!option_needs_restart(which)) {
        apply_option(which);
        SetForegroundWindow(page);
    }
    refresh(page);
}

static int option_at(LPARAM lparam)
{
    POINT mouse = {(short)LOWORD(lparam), (short)HIWORD(lparam)};
    int i;

    for (i = 0; i < OPTION_COUNT; i++) {
        if (PtInRect(&places[i].row, mouse)) {
            return i;
        }
    }
    return PtInRect(&close_button, mouse) ? OPTION_COUNT : -1;
}

/* The nearest place above, below or in the other column; below the last option is the button. */
static int neighbour(int key)
{
    const RECT *from = focus == OPTION_COUNT ? &close_button : &places[focus].row;
    int best = focus, best_distance = 1 << 30, i;

    for (i = 0; i <= OPTION_COUNT; i++) {
        const RECT *to = i == OPTION_COUNT ? &close_button : &places[i].row;
        int way = key == VK_UP ? from->top - to->top : to->top - from->top;
        int is_beside = focus < OPTION_COUNT && i < OPTION_COUNT && places[i].column != places[focus].column;

        if (key == VK_TAB) {
            if (i == OPTION_COUNT || (focus < OPTION_COUNT && !is_beside)) { /* from the button to the nearest option */
                continue;
            }
            way = way < 0 ? -way : way;
        } else if (way <= 0 || is_beside || (focus == OPTION_COUNT && places[i].column == 0)) {
            continue;
        }
        if (way < best_distance) {
            best_distance = way;
            best = i;
        }
    }
    return best;
}

static void press(HWND page, int key)
{
    switch (key) {
    case VK_ESCAPE:
    case VK_F10:
        DestroyWindow(page);
        return;
    case VK_UP:
    case VK_DOWN:
    case VK_TAB:
        focus = neighbour(key);
        refresh(page);
        return;
    case VK_LEFT:
    case VK_RIGHT:
    case VK_RETURN:
    case VK_SPACE:
        if (focus < OPTION_COUNT) {
            change(page, focus, key == VK_LEFT ? -1 : 1);
        } else if (key == VK_RETURN || key == VK_SPACE) {
            DestroyWindow(page);
        }
        return;
    }
}

static LRESULT CALLBACK page_message(HWND page, UINT message, WPARAM wparam, LPARAM lparam)
{
    PAINTSTRUCT paint;
    int which;

    switch (message) {
    case WM_PAINT:
        BeginPaint(page, &paint);
        BitBlt(paint.hdc, 0, 0, picture.width, picture.height, picture.dc, 0, 0, SRCCOPY);
        EndPaint(page, &paint);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEMOVE:
        which = option_at(lparam);
        if (which != hover) {
            hover = which;
            refresh(page);
        }
        return 0;
    case WM_LBUTTONUP:
        which = option_at(lparam);
        if (which == OPTION_COUNT) {
            DestroyWindow(page);
        } else if (which >= 0) {
            const RECT *control = &places[which].control;

            focus = which;
            if (is_switch(which)) {
                change(page, which, 1);
            } else if ((short)LOWORD(lparam) >= control->left) {
                change(page, which, (short)LOWORD(lparam) < (control->left + control->right) / 2 ? -1 : 1);
            }
            if (is_open) {
                refresh(page);
            }
        }
        return 0;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN: /* F10 */
        press(page, (int)wparam);
        return 0;
    case WM_CLOSE:
        DestroyWindow(page);
        return 0;
    case WM_DESTROY:
        is_open = 0;
        return 0;
    }
    return DefWindowProcA(page, message, wparam, lparam);
}

int show_settings_page(HWND owner)
{
    static const char kind[] = "gpm2x settings";
    MSG message = {0};
    HWND page;

    if (is_open) {
        return 1;
    }
    if (!option(OPTION_MODERN_MESSAGES) || owner != view_main_window() || !card_game_is_shown()) {
        return 0;
    }
    card_register_class(kind, page_message, (LPCSTR)IDC_ARROW);
    page = CreateWindowExA(0, kind, "Options", WS_POPUP, 0, 0, 1, 1, owner, NULL, GetModuleHandleA(NULL), NULL);
    if (page == NULL) {
        return 0;
    }
    is_open = 1;
    focus = OPTION_SCALE;
    hover = -1;
    refresh(page);
    EnableWindow(owner, FALSE);
    ShowWindow(page, SW_SHOW);
    SetForegroundWindow(page);
    SetFocus(page);
    while (is_open && GetMessageA(&message, NULL, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
        if (!is_open) {
            break;
        }
    }
    if (is_open) { /* the program ends */
        PostQuitMessage((int)message.wParam);
    }
    EnableWindow(owner, TRUE);
    SetForegroundWindow(owner);
    card_free_picture(&picture);
    return 1;
}
