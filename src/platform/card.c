/* See card.h. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "card.h"
#include "hud.h"
#include "options.h"
#include "view.h"

static const struct card_look classic = {0x141B27, 0x3A4A62, 0xFFDE3C, 0x12161C, 0xFFDE3C, 0xF8FAFC, 0xAEB9C8, 0x0C111A, 0x2A374A};
static struct card_look modern = {0x191D24, 0x2C323D, 0xE10600, 0xFFFFFF, 0xF3F4F6, 0xF3F4F6, 0xA4ACB9, 0x0D0F13, 0x272C36};
static const char *plain_font, *bold_font;

const struct card_look *card_look(void)
{
    return option(OPTION_MODERN_UI) ? &modern : &classic;
}

void card_set_accent(DWORD accent, DWORD text)
{
    modern.gold = accent & 0xFFFFFF;
    modern.dark = text & 0xFFFFFF;
}

void card_set_fonts(const char *plain, const char *bold)
{
    plain_font = plain;
    bold_font = bold;
}

/* Drawing --------------------------------------------------------------------------------------------------------- */

void card_free_picture(struct picture *picture)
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

int card_make_picture(struct picture *picture, int width, int height)
{
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB}};

    memset(picture, 0, sizeof(*picture));
    picture->dc = CreateCompatibleDC(NULL);
    picture->bitmap = CreateDIBSection(NULL, &info, DIB_RGB_COLORS, (void **)&picture->pixels, NULL, 0);
    if (picture->dc == NULL || picture->bitmap == NULL) {
        card_free_picture(picture);
        return 0;
    }
    picture->old = SelectObject(picture->dc, picture->bitmap);
    picture->width = width;
    picture->height = height;
    SetBkMode(picture->dc, TRANSPARENT);
    return 1;
}

COLORREF card_gdi_colour(DWORD colour)
{
    return RGB(colour >> 16 & 255, colour >> 8 & 255, colour & 255);
}

/* How far a pixel is outside of a rectangle with round corners; negative inside. */
double card_distance(const RECT *area, double radius, int x, int y)
{
    double half_width = (area->right - area->left) / 2.0, half_height = (area->bottom - area->top) / 2.0;
    double dx = fabs(x + 0.5 - area->left - half_width) - half_width + radius;
    double dy = fabs(y + 0.5 - area->top - half_height) - half_height + radius;

    if (dx > 0 && dy > 0) {
        return sqrt(dx * dx + dy * dy) - radius;
    }
    return (dx > dy ? dx : dy) - radius;
}

DWORD card_blend(DWORD under, DWORD over, int share) /* share of 256 */
{
    DWORD red_blue = ((under & 0xFF00FF) * (256 - share) + (over & 0xFF00FF) * share) >> 8;
    DWORD green = ((under & 0x00FF00) * (256 - share) + (over & 0x00FF00) * share) >> 8;

    return (red_blue & 0xFF00FF) | (green & 0x00FF00);
}

/* A rectangle with round corners; soft is the width of the edge over which it fades out, for a shadow. */
void card_fill_round(struct picture *picture, const RECT *area, double radius, double soft, DWORD colour, int share)
{
    int reach = (int)soft + 1, x, y;

    for (y = max(0, area->top - reach); y < min(picture->height, area->bottom + reach); y++) {
        DWORD *row = picture->pixels + y * picture->width;

        for (x = max(0, area->left - reach); x < min(picture->width, area->right + reach); x++) {
            double cover = soft > 0 ? 1 - card_distance(area, radius, x, y) / soft : 0.5 - card_distance(area, radius, x, y);

            if (cover > 0) {
                cover = min(cover, 1.0);
                row[x] = card_blend(row[x], colour, (int)((soft > 0 ? cover * cover : cover) * share));
            }
        }
    }
}

void card_fill_framed(struct picture *picture, const RECT *area, double radius, int line, DWORD colour, DWORD edge)
{
    RECT inner = *area;

    GdiFlush();
    card_fill_round(picture, area, radius, 0, edge, 256);
    InflateRect(&inner, -line, -line);
    card_fill_round(picture, &inner, radius - line, 0, colour, 256);
}

HFONT card_make_font(int height, int weight)
{
    const char *own = weight >= FW_SEMIBOLD ? bold_font : plain_font;

    if (option(OPTION_MODERN_UI) && own != NULL) {
        return CreateFontA(-max(height, 8), 0, 0, 0, FW_DONTCARE, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS,
                           CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, own);
    }
    return CreateFontA(-max(height, 8), 0, 0, 0, weight, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS,
                       CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, hud_font_face());
}

int card_scaled(int measure, int percent)
{
    return MulDiv(measure, percent, 100);
}

/* Draws the text line by line, or only measures it, and returns its height. What follows an empty line is less
 * important and grey. A line with a tab is an entry of a list: its key, and what the key does. */
int card_lay_out_text(HDC dc, const char *text, int left, int top, int width, int percent, int size, int is_drawn)
{
    int is_list = strchr(text, '\t') != NULL, y = top, is_first_part = 1;
    HFONT font = card_make_font(card_scaled(size, percent), FW_NORMAL);
    HGDIOBJ old = SelectObject(dc, font);
    const UINT flags = DT_WORDBREAK | DT_NOPREFIX | (is_drawn ? 0 : DT_CALCRECT);

    while (*text != 0) {
        int length = (int)strcspn(text, "\n"), key = (int)strcspn(text, "\t"), x = left, height;
        const char *line = text;
        RECT area;

        text += length + (text[length] != 0);
        if (length == 0) {
            y += card_scaled(size, percent) * 2 / 3;
            is_first_part = 0;
            continue;
        }
        if (key < length) {
            SetRect(&area, left, y, left + width, y);
            SetTextColor(dc, card_gdi_colour(GOLD));
            if (is_drawn) {
                DrawTextA(dc, line, key, &area, DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
            }
            line += key + 1;
            length -= key + 1;
            x += width * 2 / 5;
        }
        SetRect(&area, x, y, left + width, y + 10000);
        SetTextColor(dc, card_gdi_colour(is_first_part || is_list ? WHITE : GREY));
        height = DrawTextA(dc, line, length, &area, flags);
        y += height;
    }
    SelectObject(dc, old);
    DeleteObject(font);
    return y - top;
}

void card_draw_line(HDC dc, const char *text, const RECT *place, int size, int weight, DWORD colour, UINT flags)
{
    HFONT font = card_make_font(size, weight);
    HGDIOBJ old = SelectObject(dc, font);
    RECT area = *place;

    SetTextColor(dc, card_gdi_colour(colour));
    DrawTextA(dc, text, -1, &area, flags | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
    SelectObject(dc, old);
    DeleteObject(font);
}

int card_percent(void)
{
    int percent = option(OPTION_MESSAGE_SCALE) != 0 ? option(OPTION_MESSAGE_SCALE) : view_scale();

    return max(percent, 100);
}

int card_belongs_to_us(HWND window)
{
    DWORD process = GetCurrentProcessId();

    if (window != NULL) {
        GetWindowThreadProcessId(window, &process);
    }
    return process == GetCurrentProcessId();
}

int card_game_is_shown(void)
{
    HWND game = view_main_window();

    return game != NULL && IsWindowVisible(game) && !IsIconic(game);
}

void card_register_class(const char *name, WNDPROC procedure, LPCSTR cursor)
{
    WNDCLASSA description = {0};

    description.lpfnWndProc = procedure;
    description.lpszClassName = name;
    description.hInstance = GetModuleHandleA(NULL);
    description.hCursor = LoadCursorA(NULL, cursor);
    RegisterClassA(&description); /* fails when it is there already */
}

/* The game as the player sees it now, with the windows of the race and the notices, but darker. */
int card_take_page(struct picture *page, const RECT *area)
{
    HRESULT(WINAPI * flush)(void) = NULL;
    HMODULE library;
    HWND game = view_main_window();
    HDC source;
    int is_in_front = card_belongs_to_us(GetForegroundWindow()), i;

    if (!card_make_picture(page, area->right - area->left, area->bottom - area->top)) {
        return 0;
    }
    library = LoadLibraryA("dwmapi.dll");
    if (library != NULL) {
        flush = (void *)GetProcAddress(library, "DwmFlush");
    }
    UpdateWindow(game); /* what the last dialog covered */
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
        page->pixels[i] = card_blend(page->pixels[i], 0x05080D, 150);
    }
    return 1;
}
