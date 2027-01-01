/* Shows the windows of the game in any size. See view.h.
 *
 * Every picture goes through view_blit. It keeps a copy of what the window shows in the size of the game and draws the
 * changed part of that copy, stretched. Stretching the whole copy each time, with only the changed part let through,
 * gives every pixel the same place no matter which part changes. Mouse places are translated the other way.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hud.h"
#include "options.h"
#include "paint.h"
#include "shortcuts.h"
#include "view.h"

#define VIEWS 8
#define MAIN 0
#define SNAP_DISTANCE 14
#define MOST_PARTS 512 /* of the HUD that wait to be shown; with more, the whole window is drawn */

struct view {
    HWND window;
    int kind;
    int width, height; /* what the game believes */
    DWORD opened;      /* when; the desktop still moves a new window a little */
    int scaled;        /* 0: the game sees the real size, as in the original */
    RECT shown;        /* where the picture is inside the window */
    HDC copy;
    HBITMAP copy_bitmap;
    HGDIOBJ old_bitmap;
    DWORD *copy_bits; /* the copy has 32 bits a pixel, so that paint can give marked pixels their colours */
    HDC present_dc;
    HBITMAP present_bitmap;
    HGDIOBJ present_old;
    DWORD *present_bits;
    int present_w, present_h;
    RECT presented; /* shown, when present_bitmap was drawn */
    RECT waiting[MOST_PARTS]; /* where the HUD has changed, but the game has not shown its page yet */
    int waiting_count;
    int tracking_leave;
};

int __stdcall main_window_message(int window, int message, int wparam, int lparam);
int __stdcall child_window_message(int window, int message, int wparam, int lparam);

static struct view views[VIEWS];
static const struct view_stage *stage;
static int is_full_screen, is_moving_all, is_dragging;
static long long composed_pixels;
static WINDOWPLACEMENT place_before_full_screen;
static LONG style_before_full_screen;

/* Arithmetic ------------------------------------------------------------------------------------------------------ */

/* The largest rectangle of the game's shape in the middle of the window. */
void view_fit(int width, int height, const RECT *client, RECT *shown)
{
    int room_x = client->right - client->left, room_y = client->bottom - client->top;
    int shown_width = room_x, shown_height = room_y;

    if ((long long)room_x * height > (long long)room_y * width) {
        shown_width = MulDiv(room_y, width, height);
    } else {
        shown_height = MulDiv(room_x, height, width);
    }
    shown->left = client->left + (room_x - shown_width) / 2;
    shown->top = client->top + (room_y - shown_height) / 2;
    shown->right = shown->left + shown_width;
    shown->bottom = shown->top + shown_height;
}

/* A place of the mouse, as the game knows it; the edges belong to the picture. */
int view_to_game(int place, int start, int length, int game_length)
{
    int result;

    if (length <= 0 || place < start) {
        return 0;
    }
    result = (int)((long long)(place - start) * game_length / length);
    return result < game_length ? result : game_length - 1;
}

/* While an edge is dragged (WMSZ_ number), the other direction follows. */
void view_keep_shape(RECT *window, int edge, int frame_width, int frame_height, int width, int height)
{
    int inner_width = window->right - window->left - frame_width;
    int inner_height = window->bottom - window->top - frame_height;

    if (edge == WMSZ_TOP || edge == WMSZ_BOTTOM) {
        window->right = window->left + frame_width + MulDiv(inner_height, width, height);
    } else {
        inner_height = MulDiv(inner_width, height, width);
        if (edge == WMSZ_TOPLEFT || edge == WMSZ_TOPRIGHT) {
            window->top = window->bottom - frame_height - inner_height;
        } else {
            window->bottom = window->top + frame_height + inner_height;
        }
    }
}

static int nearest(int distance, int best)
{
    return abs(distance) < abs(best) ? distance : best;
}

/* Pull a window to the edges of another one, from inside and from outside. */
void view_snap(RECT *moving, const RECT *to, int distance)
{
    int shift = distance + 1;

    if (moving->bottom >= to->top - distance && moving->top <= to->bottom + distance) {
        shift = nearest(to->left - moving->left, shift);
        shift = nearest(to->right - moving->right, shift);
        shift = nearest(to->right - moving->left, shift);
        shift = nearest(to->left - moving->right, shift);
        if (abs(shift) <= distance) {
            OffsetRect(moving, shift, 0);
        }
    }
    shift = distance + 1;
    if (moving->right >= to->left - distance && moving->left <= to->right + distance) {
        shift = nearest(to->top - moving->top, shift);
        shift = nearest(to->bottom - moving->bottom, shift);
        shift = nearest(to->bottom - moving->top, shift);
        shift = nearest(to->top - moving->bottom, shift);
        if (abs(shift) <= distance) {
            OffsetRect(moving, 0, shift);
        }
    }
}

/* The modern interface ---------------------------------------------------------------------------------------------- */

#define STAGE_WIDTH 1280 /* the window at 100 percent */
#define STAGE_HEIGHT 720

void view_set_stage(const struct view_stage *new_stage)
{
    stage = new_stage;
}

static int is_staged(const struct view *view)
{
    return view->kind == MAIN && stage != NULL && stage->is_on();
}

/* Views ----------------------------------------------------------------------------------------------------------- */

static struct view *find_view(HWND window)
{
    int i;

    for (i = 0; window != NULL && i < VIEWS; i++) {
        if (views[i].window == window) {
            return &views[i];
        }
    }
    return NULL;
}

static void frame_size(HWND window, int *width, int *height)
{
    RECT frame = {0, 0, 0, 0};

    AdjustWindowRectEx(&frame, GetWindowLongA(window, GWL_STYLE), FALSE, GetWindowLongA(window, GWL_EXSTYLE));
    *width = frame.right - frame.left;
    *height = frame.bottom - frame.top;
}

static void lay_out(struct view *view)
{
    RECT client;

    GetClientRect(view->window, &client);
    if (view->scaled && is_staged(view) && !IsRectEmpty(&view->shown)) {
        return; /* paint_stage says where it is */
    }
    if (view->scaled) {
        view_fit(view->width, view->height, &client, &view->shown);
    } else {
        view->shown = client;
    }
}

static void set_client_size(struct view *view, int width, int height)
{
    int frame_width, frame_height;

    frame_size(view->window, &frame_width, &frame_height);
    SetWindowPos(view->window, NULL, 0, 0, width + frame_width, height + frame_height,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

int view_scale(void)
{
    if (views[MAIN].window && is_staged(&views[MAIN])) {
        RECT client;

        GetClientRect(views[MAIN].window, &client);
        return max(50, min(MulDiv(client.right, 130, STAGE_WIDTH), MulDiv(client.bottom, 130, STAGE_HEIGHT)));
    }
    return views[MAIN].window && !IsRectEmpty(&views[MAIN].shown)
               ? MulDiv(views[MAIN].shown.right - views[MAIN].shown.left, 100, views[MAIN].width) : 100;
}

HWND view_main_window(void)
{
    return views[MAIN].window;
}

void view_main_area(RECT *area)
{
    POINT corner = {0, 0};

    if (is_staged(&views[MAIN])) {
        GetClientRect(views[MAIN].window, area);
    } else {
        *area = views[MAIN].shown;
    }
    ClientToScreen(views[MAIN].window, &corner);
    OffsetRect(area, corner.x, corner.y);
}

/* The modern interface fills most of the screen, and is wider than the game was. */
static void stage_size(HWND window, int percent, int *width, int *height)
{
    MONITORINFO monitor = {sizeof(monitor)};
    int room_x = STAGE_WIDTH, room_y = STAGE_HEIGHT, frame_width, frame_height;

    if (percent >= 50) {
        *width = MulDiv(STAGE_WIDTH, percent, 100);
        *height = MulDiv(STAGE_HEIGHT, percent, 100);
        return;
    }
    frame_size(window, &frame_width, &frame_height);
    if (GetMonitorInfoA(MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY), &monitor)) {
        room_x = (monitor.rcWork.right - monitor.rcWork.left) * 9 / 10 - frame_width;
        room_y = (monitor.rcWork.bottom - monitor.rcWork.top) * 9 / 10 - frame_height;
    }
    *width = min(room_x, MulDiv(room_y, 16, 9));
    *height = MulDiv(*width, 9, 16);
}

/* Half steps, as many as the screen has room for. */
static int scale_for_screen(HWND window)
{
    MONITORINFO monitor = {sizeof(monitor)};
    int frame_width, frame_height, percent = 100;

    frame_size(window, &frame_width, &frame_height);
    if (GetMonitorInfoA(MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY), &monitor)) {
        while (MulDiv(views[MAIN].width, percent + 50, 100) + frame_width <= monitor.rcWork.right - monitor.rcWork.left
               && MulDiv(views[MAIN].height, percent + 50, 100) + frame_height
                      <= monitor.rcWork.bottom - monitor.rcWork.top) {
            percent += 50;
        }
    }
    return percent;
}

/* Around the place (x, y), but with the title bar and as much as possible of the rest on the screen. */
static void centre_on(HWND window, int x, int y)
{
    MONITORINFO monitor = {sizeof(monitor)};
    RECT area;
    int width, height;

    GetWindowRect(window, &area);
    width = area.right - area.left;
    height = area.bottom - area.top;
    if (GetMonitorInfoA(MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY), &monitor)) {
        x = max(monitor.rcWork.left, min(x - width / 2, monitor.rcWork.right - width));
        y = max(monitor.rcWork.top, min(y - height / 2, monitor.rcWork.bottom - height));
        SetWindowPos(window, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

static void centre_on_screen(HWND window)
{
    MONITORINFO monitor = {sizeof(monitor)};

    if (GetMonitorInfoA(MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY), &monitor)) {
        centre_on(window, (monitor.rcWork.left + monitor.rcWork.right) / 2, (monitor.rcWork.top + monitor.rcWork.bottom) / 2);
    }
}

/* Places in gpm2x.ini: x, y and the size of the inside. A place that is on no screen any more is not used. */

static void place_key(const struct view *view, char *key, int size)
{
    snprintf(key, size, is_staged(view) ? "modern" : view->kind == 0 ? "main" : "window%d", view->kind);
}

static const char *place_section(void)
{
    return is_full_screen ? "places_full_screen" : "places";
}

static void remember_place(const struct view *view)
{
    char key[20], text[80];
    RECT area, client;

    if (!option(OPTION_REMEMBER_PLACES) || is_moving_all || (view->kind == 0 && is_full_screen) || IsIconic(view->window)
        || IsZoomed(view->window) || !IsWindowVisible(view->window)) {
        return;
    }
    GetWindowRect(view->window, &area);
    GetClientRect(view->window, &client);
    snprintf(text, sizeof(text), "%ld,%ld,%ld,%ld", area.left, area.top, client.right, client.bottom);
    place_key(view, key, sizeof(key));
    WritePrivateProfileStringA(place_section(), key, text, settings_file());
}

static int restore_place(struct view *view)
{
    char key[20], text[80];
    int x, y, width, height, frame_width, frame_height;
    RECT area;

    place_key(view, key, sizeof(key));
    GetPrivateProfileStringA(place_section(), key, "", text, sizeof(text), settings_file());
    if (!option(OPTION_REMEMBER_PLACES) || sscanf(text, "%d,%d,%d,%d", &x, &y, &width, &height) != 4 || width < 50
        || height < 30 || width > 20000 || height > 20000) {
        return 0;
    }
    frame_size(view->window, &frame_width, &frame_height);
    SetRect(&area, x, y, x + width + frame_width, y + height + frame_height);
    if (MonitorFromRect(&area, MONITOR_DEFAULTTONULL) == NULL) {
        return 0;
    }
    SetWindowPos(view->window, NULL, x, y, area.right - x, area.bottom - y, SWP_NOZORDER | SWP_NOACTIVATE);
    return 1;
}

static void set_style(HWND window, LONG add, LONG take)
{
    SetWindowLongA(window, GWL_STYLE, (GetWindowLongA(window, GWL_STYLE) | add) & ~take);
    SetWindowPos(window, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

static int wanted_scale(void)
{
    int percent = option(OPTION_SCALE);

    return percent >= 50 ? percent : scale_for_screen(views[MAIN].window);
}

static void size_child(struct view *view)
{
    int percent = view_scale();

    if (!view->scaled) {
        set_client_size(view, view->width, view->height);
    } else if (!restore_place(view)) {
        set_client_size(view, MulDiv(view->width, percent, 100), MulDiv(view->height, percent, 100));
    }
}

void view_open(HWND window, int kind, int width, int height)
{
    struct view *view = kind == 0 ? &views[MAIN] : NULL;
    int i;

    for (i = MAIN + 1; view == NULL && i < VIEWS; i++) {
        if (views[i].window == NULL) {
            view = &views[i];
        }
    }
    if (window == NULL || view == NULL) {
        return;
    }
    memset(view, 0, sizeof(*view));
    view->kind = kind;
    view->width = width;
    view->height = height;
    view->scaled = kind == 0 || option(OPTION_MINI_WINDOWS);
    view->window = window;
    view->opened = GetTickCount();
    if (kind != 0) {
        size_child(view);
        lay_out(view);
        return;
    }
    if (option(OPTION_RESIZE)) {
        set_style(window, WS_THICKFRAME | WS_MAXIMIZEBOX, 0);
    }
    if (!restore_place(view)) {
        if (is_staged(view)) {
            stage_size(window, option(OPTION_SCALE), &width, &height);
            set_client_size(view, width, height);
        } else {
            set_client_size(view, MulDiv(width, wanted_scale(), 100), MulDiv(height, wanted_scale(), 100));
        }
        centre_on_screen(window);
    }
    lay_out(view);
    if (option(OPTION_FULL_SCREEN)) {
        view_toggle_full_screen();
    }
}

static void free_present(struct view *view)
{
    if (view->present_dc) {
        SelectObject(view->present_dc, view->present_old);
        DeleteObject(view->present_bitmap);
        DeleteDC(view->present_dc);
        view->present_dc = NULL;
        view->present_bitmap = NULL;
        view->present_old = NULL;
        view->present_bits = NULL;
        view->present_w = 0;
        view->present_h = 0;
    }
}

static void close_view(struct view *view)
{
    if (view->window) {
        hud_close_window(view->window);
    }
    free_present(view);
    if (view->copy) {
        SelectObject(view->copy, view->old_bitmap);
        DeleteObject(view->copy_bitmap);
        DeleteDC(view->copy);
    }
    memset(view, 0, sizeof(*view));
}

/* The race windows have places of their own in the full screen. */
static void place_children(void)
{
    int i;

    for (i = MAIN + 1; i < VIEWS; i++) {
        if (views[i].window && views[i].scaled) {
            size_child(&views[i]);
        }
    }
}

void view_toggle_full_screen(void)
{
    HWND window = views[MAIN].window;
    MONITORINFO monitor = {sizeof(monitor)};

    if (window == NULL) {
        return;
    }
    is_moving_all = 1;
    if (!is_full_screen) {
        place_before_full_screen.length = sizeof(place_before_full_screen);
        if (GetWindowPlacement(window, &place_before_full_screen)
            && GetMonitorInfoA(MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY), &monitor)) {
            is_full_screen = 1;
            style_before_full_screen = GetWindowLongA(window, GWL_STYLE);
            SetWindowLongA(window, GWL_STYLE, (style_before_full_screen & ~WS_OVERLAPPEDWINDOW) | WS_POPUP);
            SetWindowPos(window, HWND_TOP, monitor.rcMonitor.left, monitor.rcMonitor.top,
                         monitor.rcMonitor.right - monitor.rcMonitor.left, monitor.rcMonitor.bottom - monitor.rcMonitor.top,
                         SWP_FRAMECHANGED);
        }
    } else {
        is_full_screen = 0;
        SetWindowLongA(window, GWL_STYLE, style_before_full_screen | (GetWindowLongA(window, GWL_STYLE) & WS_VISIBLE));
        SetWindowPlacement(window, &place_before_full_screen);
        SetWindowPos(window, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    }
    place_children();
    is_moving_all = 0;
    lay_out(&views[MAIN]);
    InvalidateRect(window, NULL, TRUE);
}

void view_set_scale(int percent)
{
    struct view *view = &views[MAIN];
    RECT area;

    if (view->window == NULL) {
        return;
    }
    if (is_full_screen) {
        view_toggle_full_screen();
        set_option(OPTION_FULL_SCREEN, 0);
    }
    if (IsZoomed(view->window)) {
        ShowWindow(view->window, SW_RESTORE);
    }
    GetWindowRect(view->window, &area);
    if (is_staged(view)) {
        int width, height;

        stage_size(view->window, percent, &width, &height);
        set_client_size(view, width, height);
    } else {
        if (percent == 0) {
            percent = wanted_scale();
        }
        set_client_size(view, MulDiv(view->width, percent, 100), MulDiv(view->height, percent, 100));
    }
    centre_on(view->window, (area.left + area.right) / 2, (area.top + area.bottom) / 2);
    remember_place(view);
}

void view_options_changed(void)
{
    struct view *view = &views[MAIN];
    int i;

    if (view->window == NULL) {
        return;
    }
    if (option(OPTION_FULL_SCREEN) != is_full_screen) {
        view_toggle_full_screen();
    }
    SetRectEmpty(&view->shown); /* the modern interface may have been switched on or off */
    is_moving_all = 1;
    if (!is_full_screen) {
        if (option(OPTION_RESIZE)) {
            set_style(view->window, WS_THICKFRAME | WS_MAXIMIZEBOX, 0);
        } else {
            set_style(view->window, 0, WS_THICKFRAME | WS_MAXIMIZEBOX);
        }
    }
    for (i = 0; i < VIEWS; i++) {
        if (views[i].window) {
            if (i != MAIN) {
                views[i].scaled = option(OPTION_MINI_WINDOWS);
                size_child(&views[i]);
            }
            lay_out(&views[i]);
            InvalidateRect(views[i].window, NULL, TRUE);
        }
    }
    is_moving_all = 0;
}

/* Drawing --------------------------------------------------------------------------------------------------------- */

static int is_wine(void)
{
    static int known = -1;

    if (known < 0) {
        known = GetProcAddress(GetModuleHandleA("ntdll.dll"), "wine_get_version") != NULL;
    }
    return known;
}

/* A picture of 32 bits a pixel, its first row at the top. */
static HBITMAP make_picture(HDC like, int width, int height, DWORD **bits)
{
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB}};

    return CreateDIBSection(like, &info, DIB_RGB_COLORS, (void **)bits, NULL, 0);
}

static int make_copy(struct view *view, HDC like)
{
    if (view->copy == NULL) {
        view->copy = CreateCompatibleDC(like);
        view->copy_bits = NULL;
        view->copy_bitmap = make_picture(like, view->width, view->height, &view->copy_bits);
        if (view->copy == NULL || view->copy_bitmap == NULL || view->copy_bits == NULL) {
            DeleteDC(view->copy);
            DeleteObject(view->copy_bitmap);
            view->copy = NULL;
            view->copy_bitmap = NULL;
            view->copy_bits = NULL;
            return 0;
        }
        view->old_bitmap = SelectObject(view->copy, view->copy_bitmap);
    }
    return 1;
}

/* The framebuffer behind a device, when a pixel of it is painted. */
static const unsigned char *painted_source(HDC source)
{
    HBITMAP bitmap = (HBITMAP)GetCurrentObject(source, OBJ_BITMAP);
    DIBSECTION section;

    if (bitmap == NULL || GetObjectA(bitmap, sizeof(section), &section) != (int)sizeof(section)
        || section.dsBm.bmBits == NULL) {
        return NULL;
    }
    return paint_has(section.dsBm.bmBits) ? section.dsBm.bmBits : NULL;
}

static BOOL draw(HDC target, int x, int y, int width, int height, HDC source, int source_x, int source_y,
                 int source_width, int source_height)
{
    int old_mode;
    BOOL result;

    if (width == source_width && height == source_height) {
        return BitBlt(target, x, y, width, height, source, source_x, source_y, SRCCOPY);
    }
    old_mode = SetStretchBltMode(target, COLORONCOLOR);
    result = StretchBlt(target, x, y, width, height, source, source_x, source_y, source_width, source_height, SRCCOPY);
    SetStretchBltMode(target, old_mode);
    return result;
}

/* Where the part (x, y, width, height) of the game's picture is in the window. A smooth picture mixes neighbours, so a
 * changed pixel reaches two further on each side. */
static void shown_part(const struct view *view, int x, int y, int width, int height, RECT *part)
{
    int shown_width = view->shown.right - view->shown.left, shown_height = view->shown.bottom - view->shown.top;
    int right = min(x + width + 2, view->width), bottom = min(y + height + 2, view->height);

    SetRect(part, view->shown.left + max(0, x - 2) * shown_width / view->width,
            view->shown.top + max(0, y - 2) * shown_height / view->height,
            view->shown.left + (right * shown_width + view->width - 1) / view->width,
            view->shown.top + (bottom * shown_height + view->height - 1) / view->height);
}

static DWORD mix(DWORD first, DWORD second, unsigned int share) /* share of the second, of 256 */
{
    DWORD red_blue = ((first & 0xFF00FF) * (256 - share) + (second & 0xFF00FF) * share + 0x800080) >> 8;
    DWORD green = ((first & 0x00FF00) * (256 - share) + (second & 0x00FF00) * share + 0x008000) >> 8;

    return (red_blue & 0xFF00FF) | (green & 0x00FF00);
}

/* StretchBlt with HALFTONE for Wine, of what lies inside part. Wine (9.0, and still at the end of 2026) rounds the
 * piece of the source that belongs to the clipping to whole pixels and stretches that instead, so a small part lands up
 * to two pixels of the game beside its place in the whole picture. Here a pixel depends only on its place, and it is the
 * one that Wine gives a whole picture. */
static int stretch_smooth(const struct view *view, HDC target, const RECT *part)
{
    int shown_width = view->shown.right - view->shown.left, shown_height = view->shown.bottom - view->shown.top;
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), 0, 0, 1, 32, BI_RGB}};
    int x, y, width, height, done;
    DWORD *pixels, *pixel;
    RECT area;

    if (!IntersectRect(&area, part, &view->shown)) {
        return 1;
    }
    width = area.right - area.left;
    height = area.bottom - area.top;
    pixel = pixels = malloc((size_t)width * height * sizeof(DWORD));
    if (pixels == NULL) {
        return 0;
    }
    GdiFlush();
    for (y = area.top - view->shown.top; y < area.bottom - view->shown.top; y++) {
        int place_y = (int)((long long)y * view->height * 256 / shown_height);
        const DWORD *row = view->copy_bits + (place_y >> 8) * view->width;
        const DWORD *below = (place_y >> 8) + 1 < view->height ? row + view->width : row;

        for (x = area.left - view->shown.left; x < area.right - view->shown.left; x++) {
            int place_x = (int)((long long)x * view->width * 256 / shown_width);
            int left = place_x >> 8, right = min(left + 1, view->width - 1);

            *pixel++ = mix(mix(row[left], row[right], place_x & 255), mix(below[left], below[right], place_x & 255),
                           place_y & 255);
        }
    }
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    done = SetDIBitsToDevice(target, area.left, area.top, width, height, 0, 0, 0, height, pixels, &info, DIB_RGB_COLORS);
    free(pixels);
    return done != 0;
}

/* The game's picture in the size of the window. The caller has set the clipping of target to part. */
static void stretch_picture(const struct view *view, HDC target, const RECT *part)
{
    int shown_width = view->shown.right - view->shown.left, shown_height = view->shown.bottom - view->shown.top;
    int whole = shown_width % view->width == 0 && shown_height % view->height == 0;

    if (option(OPTION_SMOOTH) && !whole) {
        if (is_wine() && stretch_smooth(view, target, part)) {
            return;
        }
        SetStretchBltMode(target, HALFTONE);
        SetBrushOrgEx(target, 0, 0, NULL);
    } else {
        SetStretchBltMode(target, COLORONCOLOR);
    }
    StretchBlt(target, view->shown.left, view->shown.top, shown_width, shown_height, view->copy, 0, 0, view->width,
               view->height, SRCCOPY);
}

static void show_part(const struct view *view, HDC target, int x, int y, int width, int height)
{
    int shown_width = view->shown.right - view->shown.left, shown_height = view->shown.bottom - view->shown.top;
    int saved;
    RECT part;

    if (max(x, 0) >= min(x + width, view->width) || max(y, 0) >= min(y + height, view->height) || shown_width <= 0
        || shown_height <= 0) {
        return;
    }
    shown_part(view, x, y, width, height, &part);
    saved = SaveDC(target);
    IntersectClipRect(target, part.left, part.top, part.right, part.bottom);
    stretch_picture(view, target, &part);
    RestoreDC(target, saved);
}

static int ensure_present(struct view *view, HDC like, int width, int height)
{
    DWORD *bits = NULL;

    if (width <= 0 || height <= 0) {
        return 0;
    }
    if (view->present_dc != NULL && view->present_w == width && view->present_h == height) {
        return 1;
    }
    free_present(view);
    view->present_dc = CreateCompatibleDC(like);
    view->present_bitmap = make_picture(like, width, height, &bits);
    if (view->present_dc == NULL || view->present_bitmap == NULL || bits == NULL) {
        free_present(view);
        return 0;
    }
    view->present_old = SelectObject(view->present_dc, view->present_bitmap);
    view->present_bits = bits;
    view->present_w = width;
    view->present_h = height;
    return 1;
}

/* The picture of the game with the HUD on it, inside one rectangle of the window. */
static void compose(struct view *view, HDC target, const RECT *client, const RECT *wanted)
{
    int saved;
    HBRUSH background;
    RECT part;

    if (!IntersectRect(&part, wanted, client)) {
        return;
    }
    hud_widen_part(view->window, &view->shown, view->width, view->height, &part);
    IntersectRect(&part, &part, client);
    saved = SaveDC(view->present_dc);
    IntersectClipRect(view->present_dc, part.left, part.top, part.right, part.bottom);
    background = CreateSolidBrush(option(OPTION_MODERN_HUD) ? RGB(12, 14, 18) : RGB(0, 0, 0));
    FillRect(view->present_dc, &part, background);
    DeleteObject(background);
    stretch_picture(view, view->present_dc, &part);
    hud_render_part(view->window, view->present_dc, view->present_bits, client->right, client->bottom, &view->shown,
                    view->width, view->height, view->kind == MAIN, &part);
    RestoreDC(view->present_dc, saved);
    BitBlt(target, part.left, part.top, part.right - part.left, part.bottom - part.top, view->present_dc, part.left,
           part.top, SRCCOPY);
    composed_pixels += (long long)(part.right - part.left) * (part.bottom - part.top);
}

static long long area_of(const RECT *area)
{
    return (long long)(area->right - area->left) * (area->bottom - area->top);
}

/* Adds a rectangle to those that will be composed. Two become one where that is no more work, as for lines of text whose
 * rectangles overlap. */
static void add_part(RECT *parts, int *count, RECT part, const RECT *client)
{
    int i = 0;

    if (!IntersectRect(&part, &part, client)) {
        return;
    }
    while (i < *count) {
        RECT both;

        UnionRect(&both, &parts[i], &part);
        if (area_of(&both) <= area_of(&parts[i]) + area_of(&part)) {
            part = both;
            parts[i] = parts[--*count];
            i = 0; /* the larger one may now go with one that was passed over */
        } else {
            i++;
        }
    }
    parts[(*count)++] = part;
}

/* Notes where the HUD has changed since the last time. The answer is 0 when the whole window has to be drawn. */
static int note_changes(struct view *view)
{
    RECT changed[MOST_PARTS];
    int i, k, count = hud_changed_parts(view->window, &view->shown, view->width, view->height, changed, MOST_PARTS);

    if (count < 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        for (k = 0; k < view->waiting_count && !EqualRect(&view->waiting[k], &changed[i]); k++) {
        }
        if (k == MOST_PARTS) {
            return 0;
        }
        view->waiting[k] = changed[i];
        view->waiting_count = max(view->waiting_count, k + 1);
    }
    return 1;
}

/* Shows a part of the game's picture, and the changes of the HUD that touch it. The race asks for two small parts for each
 * car at each step, so the work has to follow the size of the part and not that of the window.
 *
 * Changes elsewhere wait until the game shows their place, as its own pixels do: it may still be drawing there. The lists
 * that roll, such as the grid, clear the page, draw a button, which shows itself, and write the heading after that. */
static int present_hd(struct view *view, HDC target, int x, int y, int width, int height)
{
    RECT client, blitted, common, parts[MOST_PARTS + 1];
    int i, count = 0, left = 0, whole = 1;
    long long work = 0;

    GetClientRect(view->window, &client);
    if (IsRectEmpty(&client) || IsRectEmpty(&view->shown) || view->copy == NULL) {
        return 0;
    }
    if (view->present_dc == NULL || view->present_w != client.right || view->present_h != client.bottom
        || !EqualRect(&view->shown, &view->presented)) {
        if (!ensure_present(view, target, client.right, client.bottom)) {
            return 0;
        }
    } else if (x > 0 || y > 0 || x + width < view->width || y + height < view->height) {
        whole = !note_changes(view);
    }
    if (!whole) {
        shown_part(view, x, y, width, height, &blitted);
        add_part(parts, &count, blitted, &client);
        for (i = 0; i < view->waiting_count; i++) {
            if (IntersectRect(&common, &view->waiting[i], &blitted)) {
                add_part(parts, &count, view->waiting[i], &client);
            } else {
                view->waiting[left++] = view->waiting[i];
            }
        }
        view->waiting_count = left;
        for (i = 0; i < count; i++) {
            work += area_of(&parts[i]);
        }
    }
    if (whole || work >= area_of(&client)) {
        parts[0] = client;
        count = 1;
        view->waiting_count = 0;
    }
    for (i = 0; i < count; i++) {
        compose(view, target, &client, &parts[i]);
    }
    view->presented = view->shown;
    hud_mark_shown(view->window);
    return 1;
}

/* The page of the game inside the modern interface, while that paints. */
static void show_in_stage(const RECT *whole, const RECT *wanted)
{
    struct view *view = &views[MAIN];
    RECT all, part;
    int saved;

    SetRect(&all, 0, 0, view->present_w, view->present_h);
    if (view->copy == NULL || !IntersectRect(&part, wanted, &all)) {
        return;
    }
    view->shown = *whole;
    saved = SaveDC(view->present_dc);
    IntersectClipRect(view->present_dc, part.left, part.top, part.right, part.bottom);
    stretch_picture(view, view->present_dc, &part);
    if (hud_any_modern_option()) {
        hud_render_part(view->window, view->present_dc, view->present_bits, view->present_w, view->present_h,
                        &view->shown, view->width, view->height, 0, &part);
        hud_mark_shown(view->window);
    }
    RestoreDC(view->present_dc, saved);
    GdiFlush();
}

static void paint_stage(struct view *view, HDC target)
{
    RECT client;

    GetClientRect(view->window, &client);
    if (client.right > 0 && client.bottom > 0 && ensure_present(view, target, client.right, client.bottom)) {
        GdiFlush();
        stage->paint((unsigned int *)view->present_bits, client.right, client.bottom, show_in_stage);
        BitBlt(target, 0, 0, client.right, client.bottom, view->present_dc, 0, 0, SRCCOPY);
    }
}

void view_repaint(HWND window)
{
    struct view *view = find_view(window);
    HDC dc;

    if (view != NULL && is_staged(view)) {
        InvalidateRect(view->window, NULL, FALSE);
        return;
    }
    if (view == NULL || view->copy == NULL) {
        return;
    }
    dc = GetDC(view->window);
    if (dc != NULL) {
        if (hud_any_modern_option() && present_hd(view, dc, 0, 0, view->width, view->height)) {
            ReleaseDC(view->window, dc);
            return;
        }
        InvalidateRect(view->window, NULL, FALSE);
        ReleaseDC(view->window, dc);
    }
}

/* Brings a part of the copy to the window. */
static void show_copy(struct view *view, HDC target, int x, int y, int width, int height)
{
    if (is_staged(view)) {
        stage->touched();
        return;
    }
    if (hud_any_modern_option() && present_hd(view, target, x, y, width, height)) {
        return;
    }
    if (view->scaled) {
        show_part(view, target, x, y, width, height);
    } else {
        draw(target, x, y, width, height, view->copy, x, y, width, height);
    }
}

BOOL view_blit(HDC target, int x, int y, int width, int height, HDC source, int source_x, int source_y, int source_width,
               int source_height)
{
    struct view *view = find_view(WindowFromDC(target));
    /* A livery of the player's own has colours that the palette does not: they go into the copy. */
    const unsigned char *painted = paint_any() > 0 ? painted_source(source) : NULL;

    if (view == NULL || (!view->scaled && !hud_any_modern_option() && painted == NULL) || !make_copy(view, target)) {
        return draw(target, x, y, width, height, source, source_x, source_y, source_width, source_height);
    }
    draw(view->copy, x, y, width, height, source, source_x, source_y, source_width, source_height);
    if (painted != NULL) {
        paint_present(painted, view->copy_bits, view->width, view->height, x, y, width, height, source_x, source_y,
                      source_width, source_height);
    }
    show_copy(view, target, x, y, width, height);
    return TRUE;
}

void view_clear_beside_page(HDC target)
{
    struct view *view = find_view(WindowFromDC(target));

    if (view != NULL && view->copy != NULL && view->width > VIEW_PAGE_WIDTH) {
        PatBlt(view->copy, VIEW_PAGE_WIDTH, 0, view->width - VIEW_PAGE_WIDTH, view->height, BLACKNESS);
        show_copy(view, target, VIEW_PAGE_WIDTH, 0, view->width - VIEW_PAGE_WIDTH, view->height);
    }
}

DWORD view_test_present_pixel(HWND window, int x, int y)
{
    const struct view *view = find_view(window);

    if (view == NULL || view->present_bits == NULL || x < 0 || y < 0 || x >= view->present_w || y >= view->present_h) {
        return 0xFFFFFFFFu;
    }
    return view->present_bits[y * view->present_w + x];
}

const DWORD *view_test_present_bits(HWND window, int *width, int *height)
{
    const struct view *view = find_view(window);

    if (view == NULL || view->present_bits == NULL) {
        return NULL;
    }
    *width = view->present_w;
    *height = view->present_h;
    return view->present_bits;
}

void view_test_show_part(HWND window, HDC target, int x, int y, int width, int height)
{
    const struct view *view = find_view(window);

    if (view != NULL && view->copy != NULL) {
        show_part(view, target, x, y, width, height);
    }
}

long long view_test_composed_pixels(void)
{
    return composed_pixels;
}

BOOL WINAPI view_GetClientRect(HWND window, RECT *area)
{
    const struct view *view = find_view(window);

    if (view != NULL && view->scaled) {
        SetRect(area, 0, 0, view->width, view->height);
        return TRUE;
    }
    return GetClientRect(window, area);
}

static void fill_bars(const struct view *view, HDC target)
{
    RECT client;
    int saved = SaveDC(target);

    GetClientRect(view->window, &client);
    ExcludeClipRect(target, view->shown.left, view->shown.top, view->shown.right, view->shown.bottom);
    FillRect(target, &client, GetStockObject(BLACK_BRUSH));
    RestoreDC(target, saved);
}

/* Messages -------------------------------------------------------------------------------------------------------- */

/* Windows draws a frame around most windows that nobody sees; edges should meet where the window looks like it ends. */
static void visible_frame(HWND window, RECT *hidden)
{
    typedef HRESULT(WINAPI * get_attribute)(HWND, DWORD, void *, DWORD);
    static get_attribute get;
    static int looked;
    RECT whole, seen;

    if (!looked) {
        HMODULE library = LoadLibraryA("dwmapi.dll");
        get = library ? (get_attribute)(void *)GetProcAddress(library, "DwmGetWindowAttribute") : NULL;
        looked = 1;
    }
    SetRectEmpty(hidden);
    if (get && GetWindowRect(window, &whole) && get(window, 9 /* DWMWA_EXTENDED_FRAME_BOUNDS */, &seen, sizeof(seen)) == S_OK
        && !IsRectEmpty(&seen)) {
        SetRect(hidden, seen.left - whole.left, seen.top - whole.top, whole.right - seen.right, whole.bottom - seen.bottom);
    }
}

static void shrink(RECT *area, const RECT *by, int sign)
{
    area->left += sign * by->left;
    area->top += sign * by->top;
    area->right -= sign * by->right;
    area->bottom -= sign * by->bottom;
}

static void snap_window(struct view *view, RECT *moving)
{
    MONITORINFO monitor = {sizeof(monitor)};
    RECT hidden, main_area, main_hidden;

    visible_frame(view->window, &hidden);
    shrink(moving, &hidden, 1);
    if (GetMonitorInfoA(MonitorFromRect(moving, MONITOR_DEFAULTTONEAREST), &monitor)) {
        view_snap(moving, is_full_screen ? &monitor.rcMonitor : &monitor.rcWork, SNAP_DISTANCE);
    }
    if (!is_full_screen && GetWindowRect(views[MAIN].window, &main_area)) {
        visible_frame(views[MAIN].window, &main_hidden);
        shrink(&main_area, &main_hidden, 1);
        view_snap(moving, &main_area, SNAP_DISTANCE);
    }
    shrink(moving, &hidden, -1);
}

/* Returns 1 when the message is dealt with; else the game gets it, perhaps with another *lparam. */
static int view_message(struct view *view, UINT message, WPARAM wparam, LPARAM *lparam, LRESULT *result)
{
    int x, y, frame_width, frame_height;
    MINMAXINFO *limits;

    *result = 0;
    if (is_staged(view)) {
        PAINTSTRUCT paint;

        switch (message) {
        case WM_PAINT:
            BeginPaint(view->window, &paint);
            paint_stage(view, paint.hdc);
            EndPaint(view->window, &paint);
            return 1;
        case WM_ERASEBKGND:
            *result = 1;
            return 1;
        case WM_SIZING: /* any shape will do */
            return 0;
        case WM_GETMINMAXINFO:
            limits = (MINMAXINFO *)*lparam;
            frame_size(view->window, &frame_width, &frame_height);
            limits->ptMinTrackSize.x = STAGE_WIDTH * 3 / 5 + frame_width;
            limits->ptMinTrackSize.y = STAGE_HEIGHT * 3 / 5 + frame_height;
            return 1;
        }
        if ((message == WM_KEYDOWN || message == WM_SYSKEYDOWN || message == WM_SYSCHAR)
            && shortcut_pressed(message, (int)wparam, (*lparam & 0x40000000) != 0)) {
            return 1;
        }
        if (stage->message(message, wparam, *lparam)) {
            return 1;
        }
        if (message == WM_KEYDOWN || message == WM_SYSKEYDOWN || message == WM_SYSCHAR) {
            return 0;
        }
    }
    if ((message >= WM_MOUSEMOVE && message <= WM_MBUTTONDBLCLK) && view->scaled) {
        RECT client;
        struct hud_hit_result hit;
        GetClientRect(view->window, &client);
        x = (short)LOWORD(*lparam);
        y = (short)HIWORD(*lparam);
        if (message == WM_MOUSEMOVE && hud_any_modern_option()) {
            if (!view->tracking_leave) {
                TRACKMOUSEEVENT tme;
                tme.cbSize = sizeof(tme);
                tme.dwFlags = TME_LEAVE;
                tme.hwndTrack = view->window;
                tme.dwHoverTime = 0;
                TrackMouseEvent(&tme);
                view->tracking_leave = 1;
            }
            if (hud_set_hover_pos(view->window, x, y, &client, &view->shown, view->width, view->height)) {
                view_repaint(view->window);
            }
        }
        if (view->kind == MAIN && option(OPTION_MODERN_HUD)
            && hud_hit_test(view->window, x, y, &client, &view->shown, &hit)) {
            if (hit.kind == HUD_HIT_MENU_TITLE || hit.kind == HUD_HIT_MENU_ROW || hit.kind == HUD_HIT_MENU_OUTSIDE) {
                *lparam = MAKELPARAM(hit.game_x, hit.game_y);
                return 0;
            }
            if (hit.kind == HUD_HIT_BAR_EMPTY) {
                if (message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN) {
                    if (hud_dropdown_is_open(view->window)) {
                        *lparam = MAKELPARAM(639, 459);
                        return 0;
                    }
                    return 1;
                }
                *lparam = MAKELPARAM(hit.game_x, hit.game_y);
                return 0;
            }
        }
        if ((message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN)
            && !(x >= view->shown.left && x < view->shown.right && y >= view->shown.top && y < view->shown.bottom)) {
            return 1; /* beside the picture */
        }
        *lparam = MAKELPARAM(view_to_game(x, view->shown.left, view->shown.right - view->shown.left, view->width),
                             view_to_game(y, view->shown.top, view->shown.bottom - view->shown.top, view->height));
        return 0;
    }
    if (message == WM_MOUSELEAVE) {
        view->tracking_leave = 0;
        if (hud_clear_hover(view->window)) {
            view_repaint(view->window);
        }
        return 1;
    }
    switch (message) {
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
    case WM_SYSCHAR:
        return shortcut_pressed(message, (int)wparam, (*lparam & 0x40000000) != 0);
    case WM_GETMINMAXINFO:
        if (!view->scaled) {
            return 0;
        }
        limits = (MINMAXINFO *)*lparam;
        frame_size(view->window, &frame_width, &frame_height);
        limits->ptMinTrackSize.x = view->width / 2 + frame_width;
        limits->ptMinTrackSize.y = view->height / 2 + frame_height;
        limits->ptMaxTrackSize.x = limits->ptMaxTrackSize.y = 32000;
        return 1;
    case WM_SIZING:
        if (!view->scaled) {
            return 0;
        }
        frame_size(view->window, &frame_width, &frame_height);
        view_keep_shape((RECT *)*lparam, (int)wparam, frame_width, frame_height, view->width, view->height);
        *result = TRUE;
        return 1;
    case WM_MOVING:
        if (view->kind == 0 || !option(OPTION_SNAP) || GetKeyState(VK_SHIFT) < 0) {
            return 0;
        }
        snap_window(view, (RECT *)*lparam);
        *result = TRUE;
        return 1;
    case WM_SIZE:
        if (wparam != SIZE_MINIMIZED) {
            lay_out(view);
            InvalidateRect(view->window, NULL, TRUE);
        }
        return 0;
    case WM_ENTERSIZEMOVE:
        is_dragging = 1;
        return 0;
    case WM_EXITSIZEMOVE:
        is_dragging = 0;
        remember_place(view);
        return 0;
    case WM_WINDOWPOSCHANGED: /* moved by keys (Windows+Left) or by a desktop that sends no WM_EXITSIZEMOVE */
        if (!is_dragging && GetTickCount() - view->opened > 1000
            && (((WINDOWPOS *)*lparam)->flags & (SWP_NOMOVE | SWP_NOSIZE)) != (SWP_NOMOVE | SWP_NOSIZE)) {
            remember_place(view);
        }
        return 0;
    case WM_PAINT:
        if (hud_any_modern_option()) {
            InvalidateRect(view->window, NULL, FALSE); /* present_hd takes what it draws for shown, so all of it must get there */
        }
        return 0;
    case WM_ERASEBKGND:
        if (!view->scaled && !hud_any_modern_option()) {
            return 0;
        }
        if (!hud_any_modern_option()) {
            fill_bars(view, (HDC)wparam);
        }
        *result = 1;
        return 1;
    }
    return 0;
}

LRESULT CALLBACK view_main_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    struct view *view = find_view(window);
    LRESULT result;

    if (view != NULL) {
        if (view_message(view, message, wparam, &lparam, &result)) {
            return result;
        }
        if (message == WM_NCDESTROY) {
            close_view(view);
            return DefWindowProcA(window, message, wparam, lparam);
        }
    }
    return main_window_message((int)window, (int)message, (int)wparam, (int)lparam);
}

LRESULT CALLBACK view_child_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    struct view *view = find_view(window);
    LRESULT result;

    if (view != NULL) {
        if (view_message(view, message, wparam, &lparam, &result)) {
            return result;
        }
        if (message == WM_NCDESTROY) {
            close_view(view);
            return DefWindowProcA(window, message, wparam, lparam);
        }
    }
    return child_window_message((int)window, (int)message, (int)wparam, (int)lparam);
}
