/* Notices and questions of the game. See messages.h.
 *
 * Both are windows of their own above the main window and not part of its picture, because the windows of the race lie
 * above the main window as well and would hide them.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "card.h"
#include "dialogs.h"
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

/* Notices --------------------------------------------------------------------------------------------------------- */

int message_reading_time(const char *text)
{
    return max(4000, min(2500 + 60 * (int)strlen(text), 20000));
}

static void draw_notice(struct notice *notice, int percent)
{
    RECT game, card, line;
    int width, height, inner, padding = card_scaled(10, percent), title_height = card_scaled(15, percent), i;
    struct picture *picture = &notice->picture;
    HDC dc = CreateCompatibleDC(NULL);

    view_main_area(&game);
    width = min(card_scaled(250, percent), (game.right - game.left) * 9 / 10);
    inner = width - 2 * padding - card_scaled(3, percent);
    height = 2 * padding + title_height + card_scaled(2, percent)
             + card_lay_out_text(dc, notice->text, 0, 0, inner, percent, 12, 0);
    DeleteDC(dc);
    card_free_picture(picture);
    notice->percent = percent;
    if (!card_make_picture(picture, width, height)) {
        return;
    }
    SetRect(&card, 0, 0, width, height);
    card_fill_framed(picture, &card, card_scaled(5, percent), max(1, percent / 100), CARD_COLOUR, EDGE_COLOUR);
    SetRect(&line, 0, 0, card_scaled(3, percent), height);
    card_fill_round(picture, &line, 0, 0, GOLD, 256);
    GdiFlush();
    line.left = padding + card_scaled(3, percent);
    line.top = padding - card_scaled(1, percent);
    line.right = line.left + inner - title_height;
    line.bottom = line.top + title_height;
    card_draw_line(picture->dc, notice->title, &line, card_scaled(11, percent), FW_BOLD, TITLE_COLOUR, DT_LEFT);
    line.right = line.left + inner;
    card_draw_line(picture->dc, "\xD7", &line, card_scaled(14, percent), FW_NORMAL, GREY, DT_RIGHT); /* the sign for times */
    card_lay_out_text(picture->dc, notice->text, line.left, line.bottom + card_scaled(2, percent), inner, percent, 12, 1);
    GdiFlush();
    /* GDI knows no transparency: the corners get theirs at the end. */
    for (i = 0; i < width * height; i++) {
        double cover = 0.5 - card_distance(&card, card_scaled(5, percent), i % width, i / width);
        int alpha = cover <= 0 ? 0 : cover >= 1 ? 255 : (int)(cover * 255);

        picture->pixels[i] = card_blend(0, picture->pixels[i], alpha + (alpha == 255)) | (DWORD)alpha << 24;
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
    card_free_picture(&notice->picture);
    free(notice);
}

static int open_notice_window(struct notice *notice)
{
    static const char kind[] = "gpm2x notice";

    card_register_class(kind, notice_message, (LPCSTR)IDC_HAND);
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
    int percent = card_percent(), i, may_go;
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
    if (questions_open > 0 || !card_game_is_shown()) {
        return;
    }
    may_go = is_test || card_belongs_to_us(GetForegroundWindow());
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
        target += notice->picture.height + card_scaled(6, percent);
        alpha = 255 * min(min(notice->age, notice->left), FADE) / FADE;
        x = game.right - card_scaled(8, percent) - notice->picture.width;
        x += card_scaled(24, percent) * (FADE - min(notice->age, FADE)) / FADE;
        show_notice(notice, x, game.top + card_scaled(28, percent) + (int)notice->y, alpha);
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
    text = text != NULL ? text : "";
    title = title != NULL ? title : "";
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
    int percent = card_percent(), width, height, inner, padding, text_height, button_width, button_height, i;
    int is_list = strchr(question->text, '\t') != NULL;
    int size = is_list ? 11 : 14;
    RECT card, line;

    /* Smaller where the window has no room, so that the buttons can always be reached. */
    for (;; percent = percent * 9 / 10) {
        width = card_scaled(is_list ? 420 : 340, percent);
        padding = card_scaled(18, percent);
        inner = width - 2 * padding;
        text_height = card_lay_out_text(picture->dc, question->text, 0, 0, inner, percent, size, 0);
        button_width = card_scaled(84, percent);
        button_height = card_scaled(25, percent);
        height = 2 * padding + card_scaled(24, percent) + text_height + card_scaled(18, percent) + button_height;
        if (percent <= 40 || (width <= picture->width * 95 / 100 && height <= picture->height * 95 / 100)) {
            break;
        }
    }
    BitBlt(picture->dc, 0, 0, picture->width, picture->height, question->page.dc, 0, 0, SRCCOPY);
    GdiFlush();
    SetRect(&card, 0, 0, width, height);
    OffsetRect(&card, (picture->width - width) / 2, (picture->height - height) / 2);
    line = card;
    OffsetRect(&line, 0, card_scaled(4, percent));
    card_fill_round(picture, &line, card_scaled(7, percent), card_scaled(16, percent), 0, 150);
    card_fill_framed(picture, &card, card_scaled(7, percent), max(1, percent / 100), CARD_COLOUR, EDGE_COLOUR);
    SetRect(&line, card.left + padding, card.top + padding - card_scaled(3, percent), card.right - padding,
            card.top + padding + card_scaled(17, percent));
    card_draw_line(picture->dc, question->title, &line, card_scaled(15, percent), FW_BOLD, TITLE_COLOUR, DT_LEFT);
    card_lay_out_text(picture->dc, question->text, line.left, card.top + padding + card_scaled(24, percent), inner, percent, size, 1);
    for (i = 0; i < question->count; i++) {
        RECT *place = &question->places[i];
        int is_first = i == 0, is_down = question->pressed == i && question->hover == i;
        DWORD colour = is_first ? GOLD : BUTTON_COLOUR;

        SetRect(place, 0, 0, button_width, button_height);
        OffsetRect(place, card.right - padding - button_width
                              - (question->count - 1 - i) * (button_width + card_scaled(10, percent)),
                   card.bottom - padding - button_height);
        if (is_down || question->hover == i) {
            colour = card_blend(colour, is_down ? 0 : 0xFFFFFF, 40);
        }
        if (question->focus == i && question->count > 1) {
            line = *place;
            InflateRect(&line, card_scaled(3, percent), card_scaled(3, percent));
            card_fill_framed(picture, &line, card_scaled(6, percent), max(1, card_scaled(1, percent)), CARD_COLOUR, WHITE);
        }
        card_fill_framed(picture, place, card_scaled(4, percent), max(1, percent / 100), colour, is_first ? colour : EDGE_COLOUR);
        card_draw_line(picture->dc, question->labels[i], place, card_scaled(13, percent), FW_SEMIBOLD, is_first ? DARK : WHITE,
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
            /* Without the cast, Visual C++ takes the const of the texts for one of the array (C4090). */
            memcpy((void *)question->labels, kinds[i].labels, sizeof(question->labels));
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

    return option(OPTION_MODERN_MESSAGES) && (owner == NULL || owner == view_main_window() || dialog_is_drawn(owner)) && card_game_is_shown()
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
    if (card_take_page(&question.page, &area) && card_make_picture(&question.picture, question.page.width, question.page.height)) {
        card_register_class(kind, question_message, (LPCSTR)IDC_ARROW);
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
    card_free_picture(&question.picture);
    card_free_picture(&question.page);
    questions_open--;
    for (i = 0; questions_open == 0 && i < notice_count; i++) {
        ShowWindow(notices[i]->window, SW_SHOWNOACTIVATE);
    }
    return question.answer;
}
