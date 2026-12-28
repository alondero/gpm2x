/* Notices and questions of the game. See messages.h.
 *
 * Both are windows of their own above the main window and not part of its picture, because the windows of the race lie
 * above the main window as well and would hide them.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hud.h"
#include "messages.h"
#include "options.h"
#include "view.h"

#define NOTICES 4 /* on the screen at once */
#define WAITING 16
#define LONGEST_TEXT 1024
#define LONGEST_TITLE 200
#define TICK 16 /* milliseconds */
#define FADE 180
#define BUTTONS 2

/* 0xRRGGBB, as in the memory of a picture */
#define CARD_COLOUR 0x141B27
#define EDGE_COLOUR 0x3A4A62
#define GOLD 0xFFDE3C
#define DARK 0x12161C
#define WHITE 0xF8FAFC
#define GREY 0xAEB9C8
#define BUTTON_COLOUR 0x2A374A

struct picture {
    HDC dc;
    HBITMAP bitmap;
    HGDIOBJ old;
    DWORD *pixels;
    int width, height;
};

struct notice {
    HWND window;
    char text[LONGEST_TEXT], title[LONGEST_TITLE];
    struct picture picture;
    int percent;    /* the scale it was drawn in */
    int age, left;  /* milliseconds since it came, and until it goes */
    double y;       /* below the first place; moves up when one above goes */
    int shown_x, shown_y, shown_alpha;
};

struct question {
    HWND window;
    const char *text, *title;
    int count, answers[BUTTONS], escape;
    const char *labels[BUTTONS];
    RECT places[BUTTONS];
    int focus, hover, pressed; /* a button, or -1 */
    int answer;
    struct picture page, picture; /* the darkened page, and that with the card */
};

static struct notice *notices[NOTICES];
static int notice_count;
static struct notice *waiting[WAITING];
static int waiting_count;
static UINT_PTR timer;
static DWORD last_tick;
static int questions_open;

/* Drawing --------------------------------------------------------------------------------------------------------- */

static void free_picture(struct picture *picture)
{
    if (picture->dc != NULL) {
        SelectObject(picture->dc, picture->old);
        DeleteDC(picture->dc);
    }
    if (picture->bitmap != NULL) {
        DeleteObject(picture->bitmap);
    }
    memset(picture, 0, sizeof(*picture));
}

static int make_picture(struct picture *picture, int width, int height)
{
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB}};

    memset(picture, 0, sizeof(*picture));
    picture->dc = CreateCompatibleDC(NULL);
    picture->bitmap = CreateDIBSection(NULL, &info, DIB_RGB_COLORS, (void **)&picture->pixels, NULL, 0);
    if (picture->dc == NULL || picture->bitmap == NULL) {
        free_picture(picture);
        return 0;
    }
    picture->old = SelectObject(picture->dc, picture->bitmap);
    picture->width = width;
    picture->height = height;
    SetBkMode(picture->dc, TRANSPARENT);
    return 1;
}

static COLORREF gdi_colour(DWORD colour)
{
    return RGB(colour >> 16 & 255, colour >> 8 & 255, colour & 255);
}

/* How far a pixel is outside of a rectangle with round corners; negative inside. */
static double distance(const RECT *area, double radius, int x, int y)
{
    double half_width = (area->right - area->left) / 2.0, half_height = (area->bottom - area->top) / 2.0;
    double dx = fabs(x + 0.5 - area->left - half_width) - half_width + radius;
    double dy = fabs(y + 0.5 - area->top - half_height) - half_height + radius;

    if (dx > 0 && dy > 0) {
        return sqrt(dx * dx + dy * dy) - radius;
    }
    return (dx > dy ? dx : dy) - radius;
}

static DWORD blend(DWORD under, DWORD over, int share) /* share of 256 */
{
    DWORD red_blue = ((under & 0xFF00FF) * (256 - share) + (over & 0xFF00FF) * share) >> 8;
    DWORD green = ((under & 0x00FF00) * (256 - share) + (over & 0x00FF00) * share) >> 8;

    return (red_blue & 0xFF00FF) | (green & 0x00FF00);
}

/* A rectangle with round corners; soft is the width of the edge over which it fades out, for a shadow. */
static void fill_round(struct picture *picture, const RECT *area, double radius, double soft, DWORD colour, int share)
{
    int reach = (int)soft + 1, x, y;

    for (y = max(0, area->top - reach); y < min(picture->height, area->bottom + reach); y++) {
        DWORD *row = picture->pixels + y * picture->width;

        for (x = max(0, area->left - reach); x < min(picture->width, area->right + reach); x++) {
            double cover = soft > 0 ? 1 - distance(area, radius, x, y) / soft : 0.5 - distance(area, radius, x, y);

            if (cover > 0) {
                cover = min(cover, 1.0);
                row[x] = blend(row[x], colour, (int)((soft > 0 ? cover * cover : cover) * share));
            }
        }
    }
}

static void fill_framed(struct picture *picture, const RECT *area, double radius, int line, DWORD colour, DWORD edge)
{
    RECT inner = *area;

    GdiFlush();
    fill_round(picture, area, radius, 0, edge, 256);
    InflateRect(&inner, -line, -line);
    fill_round(picture, &inner, radius - line, 0, colour, 256);
}

static HFONT make_font(int height, int weight)
{
    return CreateFontA(-max(height, 8), 0, 0, 0, weight, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS,
                       CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, hud_font_face());
}

static int scaled(int measure, int percent)
{
    return MulDiv(measure, percent, 100);
}

/* Draws the text line by line, or only measures it, and returns its height. What follows an empty line is less
 * important and grey. A line with a tab is an entry of a list: its key, and what the key does. */
static int lay_out_text(HDC dc, const char *text, int left, int top, int width, int percent, int size, int is_drawn)
{
    int is_list = strchr(text, '\t') != NULL, y = top, is_first_part = 1;
    HFONT font = make_font(scaled(size, percent), FW_NORMAL);
    HGDIOBJ old = SelectObject(dc, font);
    const UINT flags = DT_WORDBREAK | DT_NOPREFIX | (is_drawn ? 0 : DT_CALCRECT);

    while (*text != 0) {
        int length = (int)strcspn(text, "\n"), key = (int)strcspn(text, "\t"), x = left, height;
        const char *line = text;
        RECT area;

        text += length + (text[length] != 0);
        if (length == 0) {
            y += scaled(size, percent) * 2 / 3;
            is_first_part = 0;
            continue;
        }
        if (key < length) {
            SetRect(&area, left, y, left + width, y);
            SetTextColor(dc, gdi_colour(GOLD));
            DrawTextA(dc, line, key, &area, DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
            line += key + 1;
            length -= key + 1;
            x += width * 2 / 5;
        }
        SetRect(&area, x, y, left + width, y + 10000);
        SetTextColor(dc, gdi_colour(is_first_part || is_list ? WHITE : GREY));
        height = DrawTextA(dc, line, length, &area, flags);
        y += height;
    }
    SelectObject(dc, old);
    DeleteObject(font);
    return y - top;
}

static void draw_line(HDC dc, const char *text, const RECT *place, int size, int weight, DWORD colour, UINT flags)
{
    HFONT font = make_font(size, weight);
    HGDIOBJ old = SelectObject(dc, font);
    RECT area = *place;

    SetTextColor(dc, gdi_colour(colour));
    DrawTextA(dc, text, -1, &area, flags | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
    SelectObject(dc, old);
    DeleteObject(font);
}

static int message_percent(void)
{
    int percent = option(OPTION_MESSAGE_SCALE) != 0 ? option(OPTION_MESSAGE_SCALE) : view_scale();

    return max(percent, 100);
}

static int belongs_to_us(HWND window)
{
    DWORD process = GetCurrentProcessId();

    if (window != NULL) {
        GetWindowThreadProcessId(window, &process);
    }
    return process == GetCurrentProcessId();
}

static int game_is_shown(void)
{
    HWND game = view_main_window();

    return game != NULL && IsWindowVisible(game) && !IsIconic(game);
}

static void register_class(const char *name, WNDPROC procedure, LPCSTR cursor)
{
    WNDCLASSA description = {0};

    description.lpfnWndProc = procedure;
    description.lpszClassName = name;
    description.hInstance = GetModuleHandleA(NULL);
    description.hCursor = LoadCursorA(NULL, cursor);
    RegisterClassA(&description); /* fails when it is there already */
}

/* Notices --------------------------------------------------------------------------------------------------------- */

int message_reading_time(const char *text)
{
    return max(4000, min(2500 + 60 * (int)strlen(text), 20000));
}

static void draw_notice(struct notice *notice, int percent)
{
    RECT game, card, line;
    int width, height, inner, padding = scaled(10, percent), title_height = scaled(15, percent), i;
    struct picture *picture = &notice->picture;
    HDC dc = CreateCompatibleDC(NULL);

    view_main_area(&game);
    width = min(scaled(250, percent), (game.right - game.left) * 9 / 10);
    inner = width - 2 * padding - scaled(3, percent);
    height = 2 * padding + title_height + scaled(2, percent)
             + lay_out_text(dc, notice->text, 0, 0, inner, percent, 12, 0);
    DeleteDC(dc);
    free_picture(picture);
    notice->percent = percent;
    if (!make_picture(picture, width, height)) {
        return;
    }
    SetRect(&card, 0, 0, width, height);
    fill_framed(picture, &card, scaled(5, percent), max(1, percent / 100), CARD_COLOUR, EDGE_COLOUR);
    SetRect(&line, 0, 0, scaled(3, percent), height);
    fill_round(picture, &line, 0, 0, GOLD, 256);
    GdiFlush();
    line.left = padding + scaled(3, percent);
    line.top = padding - scaled(1, percent);
    line.right = line.left + inner - title_height;
    line.bottom = line.top + title_height;
    draw_line(picture->dc, notice->title, &line, scaled(11, percent), FW_BOLD, GOLD, DT_LEFT);
    line.right = line.left + inner;
    draw_line(picture->dc, "\xD7", &line, scaled(14, percent), FW_NORMAL, GREY, DT_RIGHT); /* the sign for times */
    lay_out_text(picture->dc, notice->text, line.left, line.bottom + scaled(2, percent), inner, percent, 12, 1);
    GdiFlush();
    /* GDI knows no transparency: the corners get theirs at the end. */
    for (i = 0; i < width * height; i++) {
        double cover = 0.5 - distance(&card, scaled(5, percent), i % width, i / width);
        int alpha = cover <= 0 ? 0 : cover >= 1 ? 255 : (int)(cover * 255);

        picture->pixels[i] = blend(0, picture->pixels[i], alpha + (alpha == 255)) | (DWORD)alpha << 24;
    }
    notice->shown_alpha = -1;
}

static void show_notice(struct notice *notice, int x, int y, int alpha)
{
    BLENDFUNCTION how = {AC_SRC_OVER, 0, (BYTE)alpha, AC_SRC_ALPHA};
    SIZE size = {notice->picture.width, notice->picture.height};
    POINT place = {x, y}, from = {0, 0};

    if (notice->picture.dc == NULL
        || (x == notice->shown_x && y == notice->shown_y && alpha == notice->shown_alpha)) {
        return;
    }
    UpdateLayeredWindow(notice->window, NULL, &place, &size, notice->picture.dc, &from, 0, &how, ULW_ALPHA);
    if (notice->shown_alpha < 0) {
        ShowWindow(notice->window, SW_SHOWNOACTIVATE);
    }
    notice->shown_x = x;
    notice->shown_y = y;
    notice->shown_alpha = alpha;
}

static LRESULT CALLBACK notice_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    int i;

    switch (message) {
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_LBUTTONUP:
        for (i = 0; i < notice_count; i++) {
            if (notices[i]->window == window) {
                notices[i]->left = min(notices[i]->left, FADE);
            }
        }
        return 0;
    }
    return DefWindowProcA(window, message, wparam, lparam);
}

static void remove_notice(int place)
{
    struct notice *notice = notices[place];

    memmove(&notices[place], &notices[place + 1], (--notice_count - place) * sizeof(notices[0]));
    if (IsWindow(notice->window)) {
        DestroyWindow(notice->window);
    }
    free_picture(&notice->picture);
    free(notice);
}

static int open_notice_window(struct notice *notice)
{
    static const char kind[] = "gpm2x notice";

    register_class(kind, notice_message, (LPCSTR)IDC_HAND);
    notice->window = CreateWindowExA(WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, kind, notice->title, WS_POPUP,
                                     0, 0, 1, 1, view_main_window(), NULL, GetModuleHandleA(NULL), NULL);
    return notice->window != NULL;
}

/* The race windows come above the notices when they are clicked. */
static void raise_notices(void)
{
    int i;

    for (i = 0; i < notice_count; i++) {
        SetWindowPos(notices[i]->window, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

static void pass_time(int elapsed, int is_test)
{
    int percent = message_percent(), i, may_go;
    static int since_raised;
    double target = 0;
    RECT game;
    POINT mouse;

    if (view_main_window() == NULL) { /* the game ends, and Windows has closed what belonged to its window */
        while (notice_count > 0) {
            remove_notice(notice_count - 1);
        }
        while (waiting_count > 0) {
            free(waiting[--waiting_count]);
        }
    }
    /* Nobody reads while a question is open or another program is in front. */
    if (questions_open > 0 || !game_is_shown()) {
        return;
    }
    may_go = is_test || belongs_to_us(GetForegroundWindow());
    since_raised += elapsed;
    if (may_go && since_raised > 500) {
        since_raised = 0;
        raise_notices();
    }
    while (notice_count < NOTICES && waiting_count > 0) {
        struct notice *next = waiting[0];

        memmove(&waiting[0], &waiting[1], --waiting_count * sizeof(waiting[0]));
        if (!open_notice_window(next)) {
            free(next);
            continue;
        }
        next->y = -1;
        notices[notice_count++] = next;
    }
    GetCursorPos(&mouse);
    view_main_area(&game);
    for (i = 0; i < notice_count; i++) {
        struct notice *notice = notices[i];
        int alpha, x;
        RECT place;

        if (notice->percent != percent || notice->picture.dc == NULL) {
            draw_notice(notice, percent);
        }
        SetRect(&place, notice->shown_x, notice->shown_y, notice->shown_x + notice->picture.width,
                notice->shown_y + notice->picture.height);
        notice->age += elapsed;
        if (may_go && (is_test || notice->left <= FADE || !PtInRect(&place, mouse))) {
            notice->left -= elapsed;
        }
        if (notice->left <= 0) {
            remove_notice(i--);
            continue;
        }
        if (notice->y < 0) {
            notice->y = target;
        }
        notice->y += (target - notice->y) * min(1.0, elapsed / 80.0);
        if (fabs(target - notice->y) < 1) {
            notice->y = target;
        }
        target += notice->picture.height + scaled(6, percent);
        alpha = 255 * min(min(notice->age, notice->left), FADE) / FADE;
        x = game.right - scaled(8, percent) - notice->picture.width;
        x += scaled(24, percent) * (FADE - min(notice->age, FADE)) / FADE;
        show_notice(notice, x, game.top + scaled(28, percent) + (int)notice->y, alpha);
    }
}

static void stop_timer_when_idle(void)
{
    if (notice_count == 0 && waiting_count == 0 && timer != 0) {
        KillTimer(NULL, timer);
        timer = 0;
    }
}

static void CALLBACK tick(HWND window, UINT message, UINT_PTR id, DWORD now)
{
    int elapsed = (int)(now - last_tick);

    (void)window;
    (void)message;
    (void)id;
    last_tick = now;
    pass_time(max(0, min(elapsed, 100)), 0); /* the game was busy: nobody has read in that time */
    stop_timer_when_idle();
}

int message_notice(const char *text, const char *title)
{
    struct notice *notice;
    int i;

    if (!option(OPTION_MODERN_MESSAGES) || view_main_window() == NULL || !IsWindowVisible(view_main_window())) {
        return 0;
    }
    /* The same message again, as after a second click on the same button, only stays longer. */
    for (i = 0; i < notice_count + waiting_count; i++) {
        notice = i < notice_count ? notices[i] : waiting[i - notice_count];
        if (strncmp(notice->text, text, LONGEST_TEXT - 1) == 0 && strncmp(notice->title, title, LONGEST_TITLE - 1) == 0
            && notice->left > FADE) {
            notice->left = message_reading_time(notice->text);
            return 1;
        }
    }
    if (waiting_count == WAITING || (notice = calloc(1, sizeof(*notice))) == NULL) {
        return 0;
    }
    snprintf(notice->text, sizeof(notice->text), "%s", text);
    snprintf(notice->title, sizeof(notice->title), "%s", title);
    notice->left = message_reading_time(notice->text);
    waiting[waiting_count++] = notice;
    if (timer == 0) {
        last_tick = GetTickCount();
        timer = SetTimer(NULL, 0, TICK, tick);
    }
    pass_time(0, 0);
    return 1;
}

int message_test_notices(int *count)
{
    *count = waiting_count;
    return notice_count;
}

void message_test_pass_time(int milliseconds)
{
    pass_time(milliseconds, 1);
    stop_timer_when_idle();
}

/* Questions ------------------------------------------------------------------------------------------------------- */

static void draw_question(struct question *question)
{
    struct picture *picture = &question->picture;
    int percent = message_percent(), width, height, inner, padding, text_height, button_width, button_height, i;
    int is_list = strchr(question->text, '\t') != NULL;
    int size = is_list ? 11 : 14;
    RECT card, line;

    /* Smaller where the window has no room, so that the buttons can always be reached. */
    for (;; percent = percent * 9 / 10) {
        width = scaled(is_list ? 420 : 340, percent);
        padding = scaled(18, percent);
        inner = width - 2 * padding;
        text_height = lay_out_text(picture->dc, question->text, 0, 0, inner, percent, size, 0);
        button_width = scaled(84, percent);
        button_height = scaled(25, percent);
        height = 2 * padding + scaled(24, percent) + text_height + scaled(18, percent) + button_height;
        if (percent <= 40 || (width <= picture->width * 95 / 100 && height <= picture->height * 95 / 100)) {
            break;
        }
    }
    BitBlt(picture->dc, 0, 0, picture->width, picture->height, question->page.dc, 0, 0, SRCCOPY);
    GdiFlush();
    SetRect(&card, 0, 0, width, height);
    OffsetRect(&card, (picture->width - width) / 2, (picture->height - height) / 2);
    line = card;
    OffsetRect(&line, 0, scaled(4, percent));
    fill_round(picture, &line, scaled(7, percent), scaled(16, percent), 0, 150);
    fill_framed(picture, &card, scaled(7, percent), max(1, percent / 100), CARD_COLOUR, EDGE_COLOUR);
    SetRect(&line, card.left + padding, card.top + padding - scaled(3, percent), card.right - padding,
            card.top + padding + scaled(17, percent));
    draw_line(picture->dc, question->title, &line, scaled(15, percent), FW_BOLD, GOLD, DT_LEFT);
    lay_out_text(picture->dc, question->text, line.left, card.top + padding + scaled(24, percent), inner, percent, size, 1);
    for (i = 0; i < question->count; i++) {
        RECT *place = &question->places[i];
        int is_first = i == 0, is_down = question->pressed == i && question->hover == i;
        DWORD colour = is_first ? GOLD : BUTTON_COLOUR;

        SetRect(place, 0, 0, button_width, button_height);
        OffsetRect(place, card.right - padding - button_width
                              - (question->count - 1 - i) * (button_width + scaled(10, percent)),
                   card.bottom - padding - button_height);
        if (is_down || question->hover == i) {
            colour = blend(colour, is_down ? 0 : 0xFFFFFF, 40);
        }
        if (question->focus == i && question->count > 1) {
            line = *place;
            InflateRect(&line, scaled(3, percent), scaled(3, percent));
            fill_framed(picture, &line, scaled(6, percent), max(1, scaled(1, percent)), CARD_COLOUR, WHITE);
        }
        fill_framed(picture, place, scaled(4, percent), max(1, percent / 100), colour, is_first ? colour : EDGE_COLOUR);
        draw_line(picture->dc, question->labels[i], place, scaled(13, percent), FW_SEMIBOLD, is_first ? DARK : WHITE,
                  DT_CENTER);
    }
    GdiFlush();
}

static void redraw_question(struct question *question)
{
    draw_question(question);
    InvalidateRect(question->window, NULL, FALSE);
}

static void answer_question(struct question *question, int answer)
{
    question->answer = answer;
}

static int button_at(const struct question *question, LPARAM lparam)
{
    POINT place = {(short)LOWORD(lparam), (short)HIWORD(lparam)};
    int i;

    for (i = 0; i < question->count; i++) {
        if (PtInRect(&question->places[i], place)) {
            return i;
        }
    }
    return -1;
}

static void press_key(struct question *question, int key)
{
    int i;

    switch (key) {
    case VK_RETURN:
    case VK_SPACE:
        answer_question(question, question->answers[question->focus]);
        return;
    case VK_ESCAPE:
        answer_question(question, question->escape);
        return;
    case VK_TAB:
    case VK_LEFT:
    case VK_RIGHT:
        question->focus = (question->focus + 1) % question->count;
        redraw_question(question);
        return;
    }
    for (i = 0; i < question->count; i++) {
        if (question->count > 1 && key == question->labels[i][0]) { /* Y, N, O, C, R: the code of a letter key */
            answer_question(question, question->answers[i]);
        }
    }
}

static LRESULT CALLBACK question_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    struct question *question = (struct question *)(LONG_PTR)GetWindowLongA(window, GWL_USERDATA);
    PAINTSTRUCT paint;
    int button;

    if (question == NULL) {
        return DefWindowProcA(window, message, wparam, lparam);
    }
    switch (message) {
    case WM_PAINT:
        BeginPaint(window, &paint);
        BitBlt(paint.hdc, 0, 0, question->picture.width, question->picture.height, question->picture.dc, 0, 0, SRCCOPY);
        EndPaint(window, &paint);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEMOVE:
        button = button_at(question, lparam);
        if (button != question->hover) {
            question->hover = button;
            redraw_question(question);
        }
        return 0;
    case WM_LBUTTONDOWN:
        question->hover = question->pressed = button_at(question, lparam);
        SetCapture(window);
        redraw_question(question);
        return 0;
    case WM_LBUTTONUP:
        button = question->pressed;
        question->pressed = -1;
        ReleaseCapture();
        if (button >= 0 && button == button_at(question, lparam)) {
            answer_question(question, question->answers[button]);
        } else {
            redraw_question(question);
        }
        return 0;
    case WM_KEYDOWN:
        if ((lparam & 0x40000000) == 0) { /* not the key that is still held from the page before */
            press_key(question, (int)wparam);
        }
        return 0;
    case WM_CLOSE:
        answer_question(question, question->escape);
        return 0;
    case WM_DESTROY:
        SetWindowLongA(window, GWL_USERDATA, 0);
        question->window = NULL;
        return 0;
    }
    return DefWindowProcA(window, message, wparam, lparam);
}

/* The game as the player sees it now, with the windows of the race and the notices, but darker. */
static int take_page(struct picture *page, const RECT *area)
{
    HRESULT(WINAPI * flush)(void) = NULL;
    HMODULE library = LoadLibraryA("dwmapi.dll");
    HWND game = view_main_window();
    HDC source;
    int is_in_front = belongs_to_us(GetForegroundWindow()), i;

    if (!make_picture(page, area->right - area->left, area->bottom - area->top)) {
        return 0;
    }
    if (library != NULL) {
        flush = (void *)GetProcAddress(library, "DwmFlush");
    }
    if (flush != NULL) {
        flush(); /* a window that was hidden just now is still on the screen until then */
    }
    if (is_in_front) {
        source = GetDC(NULL);
        BitBlt(page->dc, 0, 0, page->width, page->height, source, area->left, area->top, SRCCOPY);
        ReleaseDC(NULL, source);
    } else { /* the screen shows another program there */
        source = GetDC(game);
        BitBlt(page->dc, 0, 0, page->width, page->height, source, 0, 0, SRCCOPY);
        ReleaseDC(game, source);
    }
    if (library != NULL) {
        FreeLibrary(library);
    }
    GdiFlush();
    for (i = 0; i < page->width * page->height; i++) {
        page->pixels[i] = blend(page->pixels[i], 0x05080D, 150);
    }
    return 1;
}

struct window_list {
    HWND windows[32];
    int count;
};

static BOOL CALLBACK disable_window(HWND window, LPARAM parameter)
{
    struct window_list *list = (struct window_list *)parameter;

    if (list->count < 32 && IsWindowVisible(window) && IsWindowEnabled(window)) {
        list->windows[list->count++] = window;
        EnableWindow(window, FALSE);
    }
    return TRUE;
}

static int set_answers(struct question *question, UINT flags)
{
    static const struct { UINT kind; int count, answers[BUTTONS]; const char *labels[BUTTONS]; } kinds[] = {
        {MB_OK, 1, {IDOK, 0}, {"OK", NULL}},
        {MB_OKCANCEL, 2, {IDOK, IDCANCEL}, {"OK", "Cancel"}},
        {MB_YESNO, 2, {IDYES, IDNO}, {"Yes", "No"}},
        {MB_RETRYCANCEL, 2, {IDRETRY, IDCANCEL}, {"Retry", "Cancel"}},
    };
    int i;

    for (i = 0; i < (int)(sizeof(kinds) / sizeof(kinds[0])); i++) {
        if (kinds[i].kind == (flags & MB_TYPEMASK)) {
            question->count = kinds[i].count;
            memcpy(question->answers, kinds[i].answers, sizeof(question->answers));
            memcpy(question->labels, kinds[i].labels, sizeof(question->labels));
            question->escape = question->answers[question->count - 1];
            question->focus = (flags & MB_DEFMASK) == MB_DEFBUTTON2 && question->count > 1;
            return 1;
        }
    }
    return 0;
}

int message_is_drawn(HWND owner, UINT flags)
{
    struct question question;

    return option(OPTION_MODERN_MESSAGES) && (owner == NULL || owner == view_main_window()) && game_is_shown()
           && set_answers(&question, flags);
}

int WINAPI message_MessageBoxA(HWND owner, LPCSTR text, LPCSTR title, UINT flags)
{
    static const char kind[] = "gpm2x question";
    struct question question = {0};
    struct window_list disabled = {{0}, 0};
    HWND game = view_main_window(), before = GetActiveWindow();
    POINT corner = {0, 0};
    MSG message;
    RECT area;
    int i;

    if (!message_is_drawn(owner, flags)) {
        return MessageBoxA(owner, text, title, flags);
    }
    set_answers(&question, flags);
    question.text = text != NULL ? text : "";
    question.title = title != NULL ? title : "";
    question.hover = question.pressed = -1;
    GetClientRect(game, &area);
    ClientToScreen(game, &corner);
    OffsetRect(&area, corner.x, corner.y);
    questions_open++;
    if (take_page(&question.page, &area) && make_picture(&question.picture, question.page.width, question.page.height)) {
        register_class(kind, question_message, (LPCSTR)IDC_ARROW);
        question.window = CreateWindowExA(0, kind, question.title, WS_POPUP, area.left, area.top, question.page.width,
                                          question.page.height, game, NULL, GetModuleHandleA(NULL), NULL);
    }
    for (i = 0; i < notice_count; i++) { /* only now: they are in the picture of the page */
        ShowWindow(notices[i]->window, SW_HIDE);
    }
    if (question.window == NULL) {
        question.answer = MessageBoxA(owner, text, title, flags);
    } else {
        SetWindowLongA(question.window, GWL_USERDATA, (LONG)(LONG_PTR)&question);
        EnumThreadWindows(GetCurrentThreadId(), disable_window, (LPARAM)&disabled);
        draw_question(&question);
        ShowWindow(question.window, SW_SHOW);
        SetForegroundWindow(question.window);
        SetFocus(question.window);
        UpdateWindow(question.window);
        while (question.answer == 0 && question.window != NULL) {
            if (GetMessageA(&message, NULL, 0, 0) <= 0) { /* the program ends */
                PostQuitMessage((int)message.wParam);
                break;
            }
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
        if (question.answer == 0) {
            question.answer = question.escape;
        }
        for (i = 0; i < disabled.count; i++) { /* before the question goes, or Windows activates another program */
            EnableWindow(disabled.windows[i], TRUE);
        }
        if (question.window != NULL) {
            if (before != NULL && GetActiveWindow() == question.window) {
                SetActiveWindow(before);
            }
            DestroyWindow(question.window);
        }
    }
    free_picture(&question.picture);
    free_picture(&question.page);
    questions_open--;
    for (i = 0; questions_open == 0 && i < notice_count; i++) {
        ShowWindow(notices[i]->window, SW_SHOWNOACTIVATE);
    }
    return question.answer;
}
